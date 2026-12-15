#ifndef _WIN32

#include "win32_compat.h"
#include "platform_ini.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <dirent.h>
#include <dlfcn.h>
#include <fnmatch.h>
#include <limits.h>
#include <mutex>
#include <string>
#include <sys/mman.h>
#include <thread>
#include <vector>

#if defined(__APPLE__)
#include <crt_externs.h>
#include <mach-o/dyld.h>
#include <malloc/malloc.h>
#include <sys/sysctl.h>
#elif defined(__linux__)
#include <malloc.h>
#endif

namespace {

thread_local DWORD g_last_error = ERROR_SUCCESS;
thread_local int   g_wsa_last_error = 0;

constexpr std::uint32_t kHandleMagic = 0x4E524831u; // 'NRH1'

enum class HandleKind : std::uint32_t {
    File = 1,
    Event = 2,
    Thread = 3,
    Find = 4,
};

struct Win32Handle {
    std::uint32_t magic = kHandleMagic;
    HandleKind    kind = HandleKind::File;
};

struct FileHandle : Win32Handle {
    int fd = -1;
};

struct EventHandle : Win32Handle {
    std::mutex              mutex;
    std::condition_variable cv;
    bool                    manual_reset = false;
    bool                    signaled = false;
};

struct ThreadHandle : Win32Handle {
    pthread_t               thread{};
    std::mutex              mutex;
    std::condition_variable cv;
    bool                    finished = false;
    bool                    joined = false;
    DWORD                   exit_code = 0;
    LPTHREAD_START_ROUTINE  entry = nullptr;
    LPVOID                  param = nullptr;
};

struct FindHandle : Win32Handle {
    std::string              directory;
    std::string              pattern;
    std::vector<std::string> entries;
    std::size_t              index = 0;
};

std::string normalize_path(const char* win_path) {
    if (!win_path) {
        return {};
    }
    std::string out(win_path);
    for (char& ch : out) {
        if (ch == '\\') {
            ch = '/';
        }
    }
    return out;
}

DWORD errno_to_win32(int err) {
    switch (err) {
    case 0:       return ERROR_SUCCESS;
    case ENOENT:  return ERROR_FILE_NOT_FOUND;
    case ENOTDIR: return ERROR_PATH_NOT_FOUND;
    case EACCES:
    case EPERM:   return ERROR_ACCESS_DENIED;
    case EBADF:   return ERROR_INVALID_HANDLE;
    case ENOMEM:  return ERROR_NOT_ENOUGH_MEMORY;
    case EEXIST:  return ERROR_ALREADY_EXISTS;
    case EINVAL:  return ERROR_INVALID_PARAMETER;
    default:      return static_cast<DWORD>(err);
    }
}

void unix_time_to_filetime(time_t sec, FILETIME* ft) {
    if (!ft) {
        return;
    }
    // 100-ns intervals between 1601-01-01 and 1970-01-01
    constexpr std::uint64_t kEpochDiff = 116444736000000000ULL;
    const std::uint64_t t = static_cast<std::uint64_t>(sec) * 10000000ULL + kEpochDiff;
    ft->dwLowDateTime = static_cast<DWORD>(t & 0xFFFFFFFFu);
    ft->dwHighDateTime = static_cast<DWORD>(t >> 32);
}

void fill_find_data(const std::string& dir, const std::string& name, WIN32_FIND_DATAA* out) {
    std::memset(out, 0, sizeof(*out));
    std::strncpy(out->cFileName, name.c_str(), MAX_PATH - 1);
    out->cFileName[MAX_PATH - 1] = '\0';

    std::string full = dir.empty() ? name : (dir + "/" + name);
    struct stat st {};
    if (::stat(full.c_str(), &st) == 0) {
        if (S_ISDIR(st.st_mode)) {
            out->dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;
        } else {
            out->dwFileAttributes = FILE_ATTRIBUTE_NORMAL;
        }
        if ((st.st_mode & S_IWUSR) == 0) {
            out->dwFileAttributes |= FILE_ATTRIBUTE_READONLY;
        }
        const auto sz = static_cast<std::uint64_t>(st.st_size);
        out->nFileSizeLow = static_cast<DWORD>(sz & 0xFFFFFFFFu);
        out->nFileSizeHigh = static_cast<DWORD>(sz >> 32);
        unix_time_to_filetime(st.st_mtime, &out->ftLastWriteTime);
        unix_time_to_filetime(st.st_atime, &out->ftLastAccessTime);
        unix_time_to_filetime(st.st_ctime, &out->ftCreationTime);
    }
}

void* thread_trampoline(void* raw) {
    auto* th = static_cast<ThreadHandle*>(raw);
    DWORD code = 0;
    if (th && th->entry) {
        code = th->entry(th->param);
    }
    if (th) {
        std::lock_guard<std::mutex> lock(th->mutex);
        th->exit_code = code;
        th->finished = true;
        th->cv.notify_all();
    }
    return nullptr;
}

std::uint64_t monotonic_ns_now() {
    struct timespec ts {};
    if (::clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return static_cast<std::uint64_t>(ts.tv_sec) * 1000000000ULL +
               static_cast<std::uint64_t>(ts.tv_nsec);
    }
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(now).count());
}

void tm_to_systemtime(const struct tm& t, WORD ms, SYSTEMTIME* st) {
    st->wYear = static_cast<WORD>(t.tm_year + 1900);
    st->wMonth = static_cast<WORD>(t.tm_mon + 1);
    st->wDayOfWeek = static_cast<WORD>(t.tm_wday);
    st->wDay = static_cast<WORD>(t.tm_mday);
    st->wHour = static_cast<WORD>(t.tm_hour);
    st->wMinute = static_cast<WORD>(t.tm_min);
    st->wSecond = static_cast<WORD>(t.tm_sec);
    st->wMilliseconds = ms;
}

// Track mmap allocations for VirtualAlloc/VirtualFree
std::mutex g_valloc_mutex;
struct VAllocRecord {
    void*  addr;
    SIZE_T size;
};
std::vector<VAllocRecord> g_valloc_records;

// Dummy process heap token
int g_process_heap_sentinel = 0;

} // namespace

// -----------------------------------------------------------------------------
// Standard COM / DirectSound IIDs
// -----------------------------------------------------------------------------

const IID IID_IUnknown = {
    0x00000000u, 0x0000u, 0x0000u, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};
const IID IID_IDirectSound = {
    0x279AFA83u, 0x4981u, 0x11CEu, {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}
};
const IID IID_IDirectSoundBuffer = {
    0x279AFA85u, 0x4981u, 0x11CEu, {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}
};
const IID IID_IDirectSound3DListener = {
    0x279AFA84u, 0x4981u, 0x11CEu, {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}
};
const IID IID_IDirectSound3DBuffer = {
    0x279AFA86u, 0x4981u, 0x11CEu, {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}
};

// -----------------------------------------------------------------------------
// Timers
// -----------------------------------------------------------------------------

ULONGLONG WINAPI GetTickCount64() {
    static const std::uint64_t kStartNs = monotonic_ns_now();
    return static_cast<ULONGLONG>((monotonic_ns_now() - kStartNs) / 1000000ULL);
}

DWORD WINAPI GetTickCount() {
    return static_cast<DWORD>(GetTickCount64() & 0xFFFFFFFFULL);
}

DWORD WINAPI timeGetTime() {
    return GetTickCount();
}

BOOL WINAPI QueryPerformanceCounter(LARGE_INTEGER* lpPerformanceCount) {
    if (!lpPerformanceCount) {
        return FALSE;
    }
    lpPerformanceCount->QuadPart = static_cast<LONGLONG>(monotonic_ns_now());
    return TRUE;
}

BOOL WINAPI QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency) {
    if (!lpFrequency) {
        return FALSE;
    }
    lpFrequency->QuadPart = 1000000000LL;
    return TRUE;
}

void WINAPI Sleep(DWORD dwMilliseconds) {
    if (dwMilliseconds == 0) {
        std::this_thread::yield();
        return;
    }
    struct timespec req {};
    req.tv_sec = static_cast<time_t>(dwMilliseconds / 1000u);
    req.tv_nsec = static_cast<long>((dwMilliseconds % 1000u) * 1000000ul);
    while (::nanosleep(&req, &req) == -1 && errno == EINTR) {
    }
}

void WINAPI GetLocalTime(LPSYSTEMTIME lpSystemTime) {
    if (!lpSystemTime) {
        return;
    }
    struct timeval tv {};
    ::gettimeofday(&tv, nullptr);
    struct tm local_tm {};
    ::localtime_r(&tv.tv_sec, &local_tm);
    tm_to_systemtime(local_tm, static_cast<WORD>(tv.tv_usec / 1000), lpSystemTime);
}

void WINAPI GetSystemTime(LPSYSTEMTIME lpSystemTime) {
    if (!lpSystemTime) {
        return;
    }
    struct timeval tv {};
    ::gettimeofday(&tv, nullptr);
    struct tm utc_tm {};
    ::gmtime_r(&tv.tv_sec, &utc_tm);
    tm_to_systemtime(utc_tm, static_cast<WORD>(tv.tv_usec / 1000), lpSystemTime);
}

BOOL WINAPI SystemTimeToFileTime(const SYSTEMTIME* lpSystemTime, LPFILETIME lpFileTime) {
    if (!lpSystemTime || !lpFileTime) {
        return FALSE;
    }
    struct tm t {};
    t.tm_year = static_cast<int>(lpSystemTime->wYear) - 1900;
    t.tm_mon = static_cast<int>(lpSystemTime->wMonth) - 1;
    t.tm_mday = static_cast<int>(lpSystemTime->wDay);
    t.tm_hour = static_cast<int>(lpSystemTime->wHour);
    t.tm_min = static_cast<int>(lpSystemTime->wMinute);
    t.tm_sec = static_cast<int>(lpSystemTime->wSecond);
    const time_t epoch = ::timegm(&t);
    unix_time_to_filetime(epoch, lpFileTime);
    const std::uint64_t add_ms = static_cast<std::uint64_t>(lpSystemTime->wMilliseconds) * 10000ULL;
    const std::uint64_t combined =
        (static_cast<std::uint64_t>(lpFileTime->dwHighDateTime) << 32) |
        static_cast<std::uint64_t>(lpFileTime->dwLowDateTime);
    const std::uint64_t total = combined + add_ms;
    lpFileTime->dwLowDateTime = static_cast<DWORD>(total & 0xFFFFFFFFu);
    lpFileTime->dwHighDateTime = static_cast<DWORD>(total >> 32);
    return TRUE;
}

// -----------------------------------------------------------------------------
// Synchronization & Threads
// -----------------------------------------------------------------------------

namespace {
constexpr std::uint32_t kCriticalSectionMagic = 0x43534D58u;
pthread_mutex_t g_cs_init_mutex = PTHREAD_MUTEX_INITIALIZER;

pthread_mutex_t* cs_load_mutex(const CRITICAL_SECTION* cs) noexcept {
    pthread_mutex_t* ptr = nullptr;
    std::memcpy(&ptr, &cs->opaque[0], sizeof(ptr));
    return ptr;
}

void cs_store_mutex(CRITICAL_SECTION* cs, pthread_mutex_t* ptr) noexcept {
    std::memcpy(&cs->opaque[0], &ptr, sizeof(ptr));
}

pthread_mutex_t* cs_create_recursive_mutex() {
    auto* m = new pthread_mutex_t;
    pthread_mutexattr_t attr;
    ::pthread_mutexattr_init(&attr);
    ::pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    ::pthread_mutex_init(m, &attr);
    ::pthread_mutexattr_destroy(&attr);
    return m;
}

pthread_mutex_t* cs_ensure_initialized(CRITICAL_SECTION* cs) {
    if (__atomic_load_n(&cs->opaque[2], __ATOMIC_ACQUIRE) == kCriticalSectionMagic) {
        if (auto* m = cs_load_mutex(cs)) {
            return m;
        }
    }
    ::pthread_mutex_lock(&g_cs_init_mutex);
    pthread_mutex_t* m = nullptr;
    if (__atomic_load_n(&cs->opaque[2], __ATOMIC_ACQUIRE) == kCriticalSectionMagic) {
        m = cs_load_mutex(cs);
    }
    if (!m) {
        m = cs_create_recursive_mutex();
        cs_store_mutex(cs, m);
        cs->opaque[3] = 0;
        cs->opaque[4] = 0;
        cs->opaque[5] = 0;
        __atomic_store_n(&cs->opaque[2], kCriticalSectionMagic, __ATOMIC_RELEASE);
    }
    ::pthread_mutex_unlock(&g_cs_init_mutex);
    return m;
}
} // namespace

void WINAPI InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return;
    }
    auto* m = cs_create_recursive_mutex();
    cs_store_mutex(lpCriticalSection, m);
    lpCriticalSection->opaque[3] = 0;
    lpCriticalSection->opaque[4] = 0;
    lpCriticalSection->opaque[5] = 0;
    __atomic_store_n(&lpCriticalSection->opaque[2], kCriticalSectionMagic, __ATOMIC_RELEASE);
}

BOOL WINAPI InitializeCriticalSectionAndSpinCount(LPCRITICAL_SECTION lpCriticalSection, DWORD /*dwSpinCount*/) {
    InitializeCriticalSection(lpCriticalSection);
    return lpCriticalSection != nullptr ? TRUE : FALSE;
}

void WINAPI DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return;
    }
    ::pthread_mutex_lock(&g_cs_init_mutex);
    pthread_mutex_t* m = nullptr;
    if (__atomic_load_n(&lpCriticalSection->opaque[2], __ATOMIC_ACQUIRE) == kCriticalSectionMagic) {
        m = cs_load_mutex(lpCriticalSection);
        __atomic_store_n(&lpCriticalSection->opaque[2], 0u, __ATOMIC_RELEASE);
        cs_store_mutex(lpCriticalSection, nullptr);
    }
    ::pthread_mutex_unlock(&g_cs_init_mutex);
    if (m) {
        ::pthread_mutex_destroy(m);
        delete m;
    }
}

void WINAPI EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return;
    }
    auto* m = cs_ensure_initialized(lpCriticalSection);
    ::pthread_mutex_lock(m);
}

BOOL WINAPI TryEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return FALSE;
    }
    auto* m = cs_ensure_initialized(lpCriticalSection);
    return ::pthread_mutex_trylock(m) == 0 ? TRUE : FALSE;
}

void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return;
    }
    if (__atomic_load_n(&lpCriticalSection->opaque[2], __ATOMIC_ACQUIRE) != kCriticalSectionMagic) {
        return;
    }
    if (auto* m = cs_load_mutex(lpCriticalSection)) {
        ::pthread_mutex_unlock(m);
    }
}

HANDLE WINAPI CreateEventA(LPSECURITY_ATTRIBUTES /*lpEventAttributes*/,
                           BOOL bManualReset,
                           BOOL bInitialState,
                           LPCSTR /*lpName*/) {
    auto* ev = new EventHandle();
    ev->magic = kHandleMagic;
    ev->kind = HandleKind::Event;
    ev->manual_reset = (bManualReset != FALSE);
    ev->signaled = (bInitialState != FALSE);
    return static_cast<HANDLE>(ev);
}

BOOL WINAPI SetEvent(HANDLE hEvent) {
    auto* base = static_cast<Win32Handle*>(hEvent);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::Event) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* ev = static_cast<EventHandle*>(base);
    std::lock_guard<std::mutex> lock(ev->mutex);
    ev->signaled = true;
    if (ev->manual_reset) {
        ev->cv.notify_all();
    } else {
        ev->cv.notify_one();
    }
    return TRUE;
}

BOOL WINAPI ResetEvent(HANDLE hEvent) {
    auto* base = static_cast<Win32Handle*>(hEvent);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::Event) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* ev = static_cast<EventHandle*>(base);
    std::lock_guard<std::mutex> lock(ev->mutex);
    ev->signaled = false;
    return TRUE;
}

BOOL WINAPI PulseEvent(HANDLE hEvent) {
    auto* base = static_cast<Win32Handle*>(hEvent);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::Event) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* ev = static_cast<EventHandle*>(base);
    std::lock_guard<std::mutex> lock(ev->mutex);
    ev->signaled = true;
    ev->cv.notify_all();
    ev->signaled = false;
    return TRUE;
}

DWORD WINAPI WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds) {
    auto* base = static_cast<Win32Handle*>(hHandle);
    if (!base || base->magic != kHandleMagic) {
        g_last_error = ERROR_INVALID_HANDLE;
        return WAIT_FAILED;
    }

    if (base->kind == HandleKind::Event) {
        auto* ev = static_cast<EventHandle*>(base);
        std::unique_lock<std::mutex> lock(ev->mutex);
        if (!ev->signaled) {
            if (dwMilliseconds == 0) {
                return WAIT_TIMEOUT;
            }
            if (dwMilliseconds == INFINITE) {
                ev->cv.wait(lock, [ev]() { return ev->signaled; });
            } else {
                const bool ok = ev->cv.wait_for(
                    lock, std::chrono::milliseconds(dwMilliseconds), [ev]() { return ev->signaled; });
                if (!ok) {
                    return WAIT_TIMEOUT;
                }
            }
        }
        if (!ev->manual_reset) {
            ev->signaled = false;
        }
        return WAIT_OBJECT_0;
    }

    if (base->kind == HandleKind::Thread) {
        auto* th = static_cast<ThreadHandle*>(base);
        std::unique_lock<std::mutex> lock(th->mutex);
        if (!th->finished) {
            if (dwMilliseconds == 0) {
                return WAIT_TIMEOUT;
            }
            if (dwMilliseconds == INFINITE) {
                th->cv.wait(lock, [th]() { return th->finished; });
            } else {
                const bool ok = th->cv.wait_for(
                    lock, std::chrono::milliseconds(dwMilliseconds), [th]() { return th->finished; });
                if (!ok) {
                    return WAIT_TIMEOUT;
                }
            }
        }
        return WAIT_OBJECT_0;
    }

    return WAIT_OBJECT_0;
}

DWORD WINAPI WaitForMultipleObjects(DWORD nCount, const HANDLE* lpHandles, BOOL bWaitAll, DWORD dwMilliseconds) {
    if (nCount == 0 || !lpHandles) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return WAIT_FAILED;
    }
    if (nCount == 1) {
        return WaitForSingleObject(lpHandles[0], dwMilliseconds);
    }

    const std::uint64_t start_ms = GetTickCount64();
    if (bWaitAll) {
        for (DWORD i = 0; i < nCount; ++i) {
            DWORD remaining = INFINITE;
            if (dwMilliseconds != INFINITE) {
                const std::uint64_t elapsed = GetTickCount64() - start_ms;
                if (elapsed >= dwMilliseconds) {
                    return WAIT_TIMEOUT;
                }
                remaining = static_cast<DWORD>(dwMilliseconds - elapsed);
            }
            const DWORD res = WaitForSingleObject(lpHandles[i], remaining);
            if (res != WAIT_OBJECT_0) {
                return res;
            }
        }
        return WAIT_OBJECT_0;
    }

    // WaitAny: poll with short backoff.
    for (;;) {
        for (DWORD i = 0; i < nCount; ++i) {
            if (WaitForSingleObject(lpHandles[i], 0) == WAIT_OBJECT_0) {
                return WAIT_OBJECT_0 + i;
            }
        }
        if (dwMilliseconds == 0) {
            return WAIT_TIMEOUT;
        }
        if (dwMilliseconds != INFINITE && (GetTickCount64() - start_ms) >= dwMilliseconds) {
            return WAIT_TIMEOUT;
        }
        Sleep(1);
    }
}

HANDLE WINAPI CreateThread(LPSECURITY_ATTRIBUTES /*lpThreadAttributes*/,
                           SIZE_T dwStackSize,
                           LPTHREAD_START_ROUTINE lpStartAddress,
                           LPVOID lpParameter,
                           DWORD /*dwCreationFlags*/,
                           LPDWORD lpThreadId) {
    if (!lpStartAddress) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    auto* th = new ThreadHandle();
    th->magic = kHandleMagic;
    th->kind = HandleKind::Thread;
    th->entry = lpStartAddress;
    th->param = lpParameter;

    pthread_attr_t attr;
    ::pthread_attr_init(&attr);
    if (dwStackSize >= 65536u) {
        ::pthread_attr_setstacksize(&attr, dwStackSize);
    }
    const int rc = ::pthread_create(&th->thread, &attr, &thread_trampoline, th);
    ::pthread_attr_destroy(&attr);
    if (rc != 0) {
        g_last_error = errno_to_win32(rc);
        delete th;
        return nullptr;
    }
    if (lpThreadId) {
        *lpThreadId = static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(th->thread) & 0xFFFFFFFFu);
    }
    return static_cast<HANDLE>(th);
}

BOOL WINAPI CloseHandle(HANDLE hObject) {
    if (!hObject || hObject == INVALID_HANDLE_VALUE) {
        return FALSE;
    }
    auto* base = static_cast<Win32Handle*>(hObject);
    if (base->magic != kHandleMagic) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    base->magic = 0;

    switch (base->kind) {
    case HandleKind::File: {
        auto* fh = static_cast<FileHandle*>(base);
        if (fh->fd >= 0) {
            ::close(fh->fd);
            fh->fd = -1;
        }
        delete fh;
        return TRUE;
    }
    case HandleKind::Event: {
        delete static_cast<EventHandle*>(base);
        return TRUE;
    }
    case HandleKind::Thread: {
        auto* th = static_cast<ThreadHandle*>(base);
        bool should_join = false;
        {
            std::lock_guard<std::mutex> lock(th->mutex);
            if (!th->joined) {
                should_join = th->finished;
                th->joined = true;
            }
        }
        if (should_join) {
            ::pthread_join(th->thread, nullptr);
            delete th;
        } else {
            // Detach if still running; avoid use-after-free by letting it live only if detached.
            ::pthread_detach(th->thread);
            delete th;
        }
        return TRUE;
    }
    case HandleKind::Find: {
        delete static_cast<FindHandle*>(base);
        return TRUE;
    }
    }
    return FALSE;
}

DWORD WINAPI GetCurrentThreadId() {
#if defined(__APPLE__)
    std::uint64_t tid = 0;
    ::pthread_threadid_np(nullptr, &tid);
    return static_cast<DWORD>(tid & 0xFFFFFFFFu);
#else
    return static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(::pthread_self()) & 0xFFFFFFFFu);
#endif
}

DWORD WINAPI GetCurrentProcessId() {
    return static_cast<DWORD>(::getpid());
}

BOOL WINAPI GetExitCodeThread(HANDLE hThread, LPDWORD lpExitCode) {
    auto* base = static_cast<Win32Handle*>(hThread);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::Thread || !lpExitCode) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* th = static_cast<ThreadHandle*>(base);
    std::lock_guard<std::mutex> lock(th->mutex);
    *lpExitCode = th->finished ? th->exit_code : 259u /* STILL_ACTIVE */;
    return TRUE;
}

// -----------------------------------------------------------------------------
// Memory
// -----------------------------------------------------------------------------

HANDLE WINAPI GetProcessHeap() {
    return static_cast<HANDLE>(&g_process_heap_sentinel);
}

LPVOID WINAPI HeapAlloc(HANDLE /*hHeap*/, DWORD dwFlags, SIZE_T dwBytes) {
    const SIZE_T sz = dwBytes == 0 ? 1u : dwBytes;
    if ((dwFlags & HEAP_ZERO_MEMORY) != 0) {
        return std::calloc(1u, sz);
    }
    return std::malloc(sz);
}

SIZE_T WINAPI HeapSize(HANDLE /*hHeap*/, DWORD /*dwFlags*/, LPCVOID lpMem) {
    if (!lpMem) {
        return 0;
    }
#if defined(__APPLE__)
    return static_cast<SIZE_T>(::malloc_size(lpMem));
#elif defined(__linux__)
    return static_cast<SIZE_T>(::malloc_usable_size(const_cast<void*>(lpMem)));
#else
    return 0;
#endif
}

LPVOID WINAPI HeapReAlloc(HANDLE hHeap, DWORD dwFlags, LPVOID lpMem, SIZE_T dwBytes) {
    if (!lpMem) {
        return HeapAlloc(hHeap, dwFlags, dwBytes);
    }
    const SIZE_T old_sz = (dwFlags & HEAP_ZERO_MEMORY) != 0 ? HeapSize(hHeap, 0, lpMem) : 0u;
    const SIZE_T sz = dwBytes == 0 ? 1u : dwBytes;
    void* out = std::realloc(lpMem, sz);
    if (out && (dwFlags & HEAP_ZERO_MEMORY) != 0 && sz > old_sz) {
        std::memset(static_cast<std::uint8_t*>(out) + old_sz, 0, sz - old_sz);
    }
    return out;
}

BOOL WINAPI HeapFree(HANDLE /*hHeap*/, DWORD /*dwFlags*/, LPVOID lpMem) {
    std::free(lpMem);
    return TRUE;
}

static int win32_prot_to_mmap(DWORD flProtect) {
    switch (flProtect & 0xFFu) {
    case PAGE_NOACCESS:          return PROT_NONE;
    case PAGE_READONLY:          return PROT_READ;
    case PAGE_READWRITE:         return PROT_READ | PROT_WRITE;
    case PAGE_EXECUTE_READ:      return PROT_READ | PROT_EXEC;
    case PAGE_EXECUTE_READWRITE: return PROT_READ | PROT_WRITE | PROT_EXEC;
    default:                     return PROT_READ | PROT_WRITE;
    }
}

LPVOID WINAPI VirtualAlloc(LPVOID lpAddress, SIZE_T dwSize, DWORD /*flAllocationType*/, DWORD flProtect) {
    if (dwSize == 0) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    const long page_size = ::sysconf(_SC_PAGESIZE);
    const SIZE_T pg = page_size > 0 ? static_cast<SIZE_T>(page_size) : 4096u;
    const SIZE_T aligned = (dwSize + pg - 1u) & ~(pg - 1u);
    void* ptr = ::mmap(lpAddress, aligned, win32_prot_to_mmap(flProtect), MAP_PRIVATE | MAP_ANON, -1, 0);
    if (ptr == MAP_FAILED) {
        g_last_error = errno_to_win32(errno);
        return nullptr;
    }
    {
        std::lock_guard<std::mutex> lock(g_valloc_mutex);
        g_valloc_records.push_back(VAllocRecord{ptr, aligned});
    }
    return ptr;
}

BOOL WINAPI VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType) {
    if (!lpAddress) {
        return FALSE;
    }
    SIZE_T unmap_size = dwSize;
    if ((dwFreeType & MEM_RELEASE) != 0 || unmap_size == 0) {
        std::lock_guard<std::mutex> lock(g_valloc_mutex);
        for (auto it = g_valloc_records.begin(); it != g_valloc_records.end(); ++it) {
            if (it->addr == lpAddress) {
                unmap_size = it->size;
                g_valloc_records.erase(it);
                break;
            }
        }
    }
    if (unmap_size == 0) {
        return FALSE;
    }
    return ::munmap(lpAddress, unmap_size) == 0 ? TRUE : FALSE;
}

BOOL WINAPI VirtualProtect(LPVOID lpAddress, SIZE_T dwSize, DWORD flNewProtect, PDWORD lpflOldProtect) {
    if (lpflOldProtect) {
        *lpflOldProtect = PAGE_READWRITE;
    }
    const long page_size = ::sysconf(_SC_PAGESIZE);
    const std::uintptr_t pg = page_size > 0 ? static_cast<std::uintptr_t>(page_size) : 4096u;
    const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(lpAddress) & ~(pg - 1u);
    const SIZE_T len = (reinterpret_cast<std::uintptr_t>(lpAddress) - base) + dwSize;
    return ::mprotect(reinterpret_cast<void*>(base), len, win32_prot_to_mmap(flNewProtect)) == 0 ? TRUE : FALSE;
}

HGLOBAL WINAPI GlobalAlloc(UINT uFlags, SIZE_T dwBytes) {
    return HeapAlloc(nullptr, (uFlags & GMEM_ZEROINIT) ? HEAP_ZERO_MEMORY : 0u, dwBytes);
}

HGLOBAL WINAPI GlobalFree(HGLOBAL hMem) {
    std::free(hMem);
    return nullptr;
}

LPVOID WINAPI GlobalLock(HGLOBAL hMem) {
    return hMem;
}

BOOL WINAPI GlobalUnlock(HGLOBAL /*hMem*/) {
    return TRUE;
}

void WINAPI GlobalMemoryStatus(LPMEMORYSTATUS lpBuffer) {
    if (!lpBuffer) {
        return;
    }
    std::memset(lpBuffer, 0, sizeof(*lpBuffer));
    lpBuffer->dwLength = sizeof(*lpBuffer);
    std::uint64_t total_ram = 2ULL * 1024ULL * 1024ULL * 1024ULL;
#if defined(__APPLE__)
    std::uint64_t memsize = 0;
    std::size_t len = sizeof(memsize);
    if (::sysctlbyname("hw.memsize", &memsize, &len, nullptr, 0) == 0 && memsize > 0) {
        total_ram = memsize;
    }
#elif defined(_SC_PHYS_PAGES) && defined(_SC_PAGESIZE)
    const long pages = ::sysconf(_SC_PHYS_PAGES);
    const long pg = ::sysconf(_SC_PAGESIZE);
    if (pages > 0 && pg > 0) {
        total_ram = static_cast<std::uint64_t>(pages) * static_cast<std::uint64_t>(pg);
    }
#endif
    lpBuffer->dwTotalPhys = static_cast<SIZE_T>(total_ram);
    lpBuffer->dwAvailPhys = static_cast<SIZE_T>(total_ram / 2);
    lpBuffer->dwTotalPageFile = static_cast<SIZE_T>(total_ram);
    lpBuffer->dwAvailPageFile = static_cast<SIZE_T>(total_ram / 2);
    lpBuffer->dwTotalVirtual = static_cast<SIZE_T>(2ULL * 1024ULL * 1024ULL * 1024ULL);
    lpBuffer->dwAvailVirtual = static_cast<SIZE_T>(1536ULL * 1024ULL * 1024ULL);
    lpBuffer->dwMemoryLoad = 25;
}

// -----------------------------------------------------------------------------
// Files & Directories
// -----------------------------------------------------------------------------

HANDLE WINAPI CreateFileA(LPCSTR lpFileName,
                          DWORD dwDesiredAccess,
                          DWORD /*dwShareMode*/,
                          LPSECURITY_ATTRIBUTES /*lpSecurityAttributes*/,
                          DWORD dwCreationDisposition,
                          DWORD /*dwFlagsAndAttributes*/,
                          HANDLE /*hTemplateFile*/) {
    if (!lpFileName || lpFileName[0] == '\0') {
        g_last_error = ERROR_INVALID_PARAMETER;
        return INVALID_HANDLE_VALUE;
    }
    const std::string path = normalize_path(lpFileName);

    int flags = 0;
    const bool want_read = (dwDesiredAccess & GENERIC_READ) != 0;
    const bool want_write = (dwDesiredAccess & GENERIC_WRITE) != 0;
    if (want_read && want_write) {
        flags = O_RDWR;
    } else if (want_write) {
        flags = O_WRONLY;
    } else {
        flags = O_RDONLY;
    }

    switch (dwCreationDisposition) {
    case CREATE_NEW:        flags |= O_CREAT | O_EXCL; break;
    case CREATE_ALWAYS:     flags |= O_CREAT | O_TRUNC; break;
    case OPEN_EXISTING:     break;
    case OPEN_ALWAYS:       flags |= O_CREAT; break;
    case TRUNCATE_EXISTING: flags |= O_TRUNC; break;
    default:                break;
    }

    const int fd = ::open(path.c_str(), flags, 0666);
    if (fd < 0) {
        g_last_error = errno_to_win32(errno);
        return INVALID_HANDLE_VALUE;
    }
    auto* fh = new FileHandle();
    fh->magic = kHandleMagic;
    fh->kind = HandleKind::File;
    fh->fd = fd;
    g_last_error = ERROR_SUCCESS;
    return static_cast<HANDLE>(fh);
}

BOOL WINAPI ReadFile(HANDLE hFile,
                     LPVOID lpBuffer,
                     DWORD nNumberOfBytesToRead,
                     LPDWORD lpNumberOfBytesRead,
                     LPOVERLAPPED /*lpOverlapped*/) {
    if (lpNumberOfBytesRead) {
        *lpNumberOfBytesRead = 0;
    }
    auto* base = static_cast<Win32Handle*>(hFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::File) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* fh = static_cast<FileHandle*>(base);
    const ssize_t n = ::read(fh->fd, lpBuffer, nNumberOfBytesToRead);
    if (n < 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    if (lpNumberOfBytesRead) {
        *lpNumberOfBytesRead = static_cast<DWORD>(n);
    }
    return TRUE;
}

BOOL WINAPI WriteFile(HANDLE hFile,
                      LPCVOID lpBuffer,
                      DWORD nNumberOfBytesToWrite,
                      LPDWORD lpNumberOfBytesWritten,
                      LPOVERLAPPED /*lpOverlapped*/) {
    if (lpNumberOfBytesWritten) {
        *lpNumberOfBytesWritten = 0;
    }
    auto* base = static_cast<Win32Handle*>(hFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::File) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* fh = static_cast<FileHandle*>(base);
    const ssize_t n = ::write(fh->fd, lpBuffer, nNumberOfBytesToWrite);
    if (n < 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    if (lpNumberOfBytesWritten) {
        *lpNumberOfBytesWritten = static_cast<DWORD>(n);
    }
    return TRUE;
}

DWORD WINAPI SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod) {
    auto* base = static_cast<Win32Handle*>(hFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::File) {
        g_last_error = ERROR_INVALID_HANDLE;
        return INVALID_SET_FILE_POINTER;
    }
    auto* fh = static_cast<FileHandle*>(base);

    off_t offset = static_cast<off_t>(lDistanceToMove);
    if (lpDistanceToMoveHigh) {
        const std::int64_t combined =
            (static_cast<std::int64_t>(*lpDistanceToMoveHigh) << 32) |
            static_cast<std::uint32_t>(lDistanceToMove);
        offset = static_cast<off_t>(combined);
    }

    int whence = SEEK_SET;
    if (dwMoveMethod == FILE_CURRENT) {
        whence = SEEK_CUR;
    } else if (dwMoveMethod == FILE_END) {
        whence = SEEK_END;
    }

    const off_t pos = ::lseek(fh->fd, offset, whence);
    if (pos == static_cast<off_t>(-1)) {
        g_last_error = errno_to_win32(errno);
        return INVALID_SET_FILE_POINTER;
    }
    if (lpDistanceToMoveHigh) {
        *lpDistanceToMoveHigh = static_cast<LONG>(static_cast<std::uint64_t>(pos) >> 32);
    }
    g_last_error = ERROR_SUCCESS;
    return static_cast<DWORD>(static_cast<std::uint64_t>(pos) & 0xFFFFFFFFu);
}

DWORD WINAPI GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh) {
    auto* base = static_cast<Win32Handle*>(hFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::File) {
        g_last_error = ERROR_INVALID_HANDLE;
        return INVALID_FILE_SIZE;
    }
    auto* fh = static_cast<FileHandle*>(base);
    struct stat st {};
    if (::fstat(fh->fd, &st) != 0) {
        g_last_error = errno_to_win32(errno);
        return INVALID_FILE_SIZE;
    }
    const auto sz = static_cast<std::uint64_t>(st.st_size);
    if (lpFileSizeHigh) {
        *lpFileSizeHigh = static_cast<DWORD>(sz >> 32);
    }
    g_last_error = ERROR_SUCCESS;
    return static_cast<DWORD>(sz & 0xFFFFFFFFu);
}

BOOL WINAPI FlushFileBuffers(HANDLE hFile) {
    auto* base = static_cast<Win32Handle*>(hFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::File) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* fh = static_cast<FileHandle*>(base);
    return ::fsync(fh->fd) == 0 ? TRUE : FALSE;
}

HANDLE WINAPI FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData) {
    if (!lpFileName || !lpFindFileData) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return INVALID_HANDLE_VALUE;
    }
    const std::string normalized = normalize_path(lpFileName);
    const std::size_t slash = normalized.find_last_of('/');
    std::string dir = (slash == std::string::npos) ? "." : normalized.substr(0, slash);
    std::string pat = (slash == std::string::npos) ? normalized : normalized.substr(slash + 1);
    if (dir.empty()) {
        dir = "/";
    }
    if (pat == "*.*") {
        pat = "*";
    }

    DIR* d = ::opendir(dir.c_str());
    if (!d) {
        g_last_error = errno_to_win32(errno);
        return INVALID_HANDLE_VALUE;
    }

    auto* fh = new FindHandle();
    fh->magic = kHandleMagic;
    fh->kind = HandleKind::Find;
    fh->directory = dir;
    fh->pattern = pat;

    while (struct dirent* ent = ::readdir(d)) {
        const std::string name(ent->d_name);
        if (::fnmatch(pat.c_str(), name.c_str(), FNM_CASEFOLD) == 0) {
            fh->entries.push_back(name);
        }
    }
    ::closedir(d);

    if (fh->entries.empty()) {
        delete fh;
        g_last_error = ERROR_FILE_NOT_FOUND;
        return INVALID_HANDLE_VALUE;
    }

    std::sort(fh->entries.begin(), fh->entries.end());
    fill_find_data(fh->directory, fh->entries[0], lpFindFileData);
    fh->index = 1;
    g_last_error = ERROR_SUCCESS;
    return static_cast<HANDLE>(fh);
}

BOOL WINAPI FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData) {
    auto* base = static_cast<Win32Handle*>(hFindFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::Find || !lpFindFileData) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* fh = static_cast<FindHandle*>(base);
    if (fh->index >= fh->entries.size()) {
        g_last_error = ERROR_NO_MORE_FILES;
        return FALSE;
    }
    fill_find_data(fh->directory, fh->entries[fh->index++], lpFindFileData);
    return TRUE;
}

BOOL WINAPI FindClose(HANDLE hFindFile) {
    return CloseHandle(hFindFile);
}

DWORD WINAPI GetFileAttributesA(LPCSTR lpFileName) {
    if (!lpFileName) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return INVALID_FILE_ATTRIBUTES;
    }
    const std::string path = normalize_path(lpFileName);
    struct stat st {};
    if (::stat(path.c_str(), &st) != 0) {
        g_last_error = errno_to_win32(errno);
        return INVALID_FILE_ATTRIBUTES;
    }
    DWORD attrs = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
    if ((st.st_mode & S_IWUSR) == 0) {
        attrs |= FILE_ATTRIBUTE_READONLY;
    }
    return attrs;
}

BOOL WINAPI SetFileAttributesA(LPCSTR lpFileName, DWORD dwFileAttributes) {
    if (!lpFileName) {
        return FALSE;
    }
    const std::string path = normalize_path(lpFileName);
    struct stat st {};
    if (::stat(path.c_str(), &st) != 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    mode_t mode = st.st_mode;
    if ((dwFileAttributes & FILE_ATTRIBUTE_READONLY) != 0) {
        mode &= ~static_cast<mode_t>(S_IWUSR | S_IWGRP | S_IWOTH);
    } else {
        mode |= S_IWUSR;
    }
    return ::chmod(path.c_str(), mode) == 0 ? TRUE : FALSE;
}

DWORD WINAPI GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer) {
    char cwd[PATH_MAX] = {};
    if (!::getcwd(cwd, sizeof(cwd))) {
        g_last_error = errno_to_win32(errno);
        return 0;
    }
    const std::size_t len = std::strlen(cwd);
    if (!lpBuffer || nBufferLength == 0) {
        return static_cast<DWORD>(len + 1u);
    }
    if (nBufferLength <= len) {
        return static_cast<DWORD>(len + 1u);
    }
    std::memcpy(lpBuffer, cwd, len + 1u);
    return static_cast<DWORD>(len);
}

BOOL WINAPI SetCurrentDirectoryA(LPCSTR lpPathName) {
    if (!lpPathName) {
        return FALSE;
    }
    const std::string path = normalize_path(lpPathName);
    if (::chdir(path.c_str()) != 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    return TRUE;
}

BOOL WINAPI CreateDirectoryA(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES /*lpSecurityAttributes*/) {
    if (!lpPathName) {
        return FALSE;
    }
    const std::string path = normalize_path(lpPathName);
    if (::mkdir(path.c_str(), 0755) != 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    return TRUE;
}

BOOL WINAPI RemoveDirectoryA(LPCSTR lpPathName) {
    if (!lpPathName) {
        return FALSE;
    }
    const std::string path = normalize_path(lpPathName);
    if (::rmdir(path.c_str()) != 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    return TRUE;
}

BOOL WINAPI DeleteFileA(LPCSTR lpFileName) {
    if (!lpFileName) {
        return FALSE;
    }
    const std::string path = normalize_path(lpFileName);
    if (::unlink(path.c_str()) != 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    return TRUE;
}

BOOL WINAPI MoveFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName) {
    if (!lpExistingFileName || !lpNewFileName) {
        return FALSE;
    }
    const std::string src = normalize_path(lpExistingFileName);
    const std::string dst = normalize_path(lpNewFileName);
    if (::rename(src.c_str(), dst.c_str()) != 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    return TRUE;
}

BOOL WINAPI CopyFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists) {
    if (!lpExistingFileName || !lpNewFileName) {
        return FALSE;
    }
    const std::string src = normalize_path(lpExistingFileName);
    const std::string dst = normalize_path(lpNewFileName);
    if (bFailIfExists) {
        struct stat st {};
        if (::stat(dst.c_str(), &st) == 0) {
            g_last_error = ERROR_FILE_EXISTS;
            return FALSE;
        }
    }
    const int in_fd = ::open(src.c_str(), O_RDONLY);
    if (in_fd < 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    const int out_fd = ::open(dst.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (out_fd < 0) {
        ::close(in_fd);
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    char buf[16384];
    ssize_t n = 0;
    bool ok = true;
    while ((n = ::read(in_fd, buf, sizeof(buf))) > 0) {
        ssize_t written = 0;
        while (written < n) {
            const ssize_t w = ::write(out_fd, buf + written, static_cast<std::size_t>(n - written));
            if (w < 0) {
                ok = false;
                break;
            }
            written += w;
        }
        if (!ok) {
            break;
        }
    }
    ::close(in_fd);
    ::close(out_fd);
    return ok && n >= 0 ? TRUE : FALSE;
}

DWORD WINAPI GetFullPathNameA(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR* lpFilePart) {
    if (!lpFileName) {
        return 0;
    }
    const std::string norm = normalize_path(lpFileName);
    char resolved[PATH_MAX] = {};
    std::string result;
    if (::realpath(norm.c_str(), resolved) != nullptr) {
        result = resolved;
    } else if (!norm.empty() && norm[0] == '/') {
        result = norm;
    } else {
        char cwd[PATH_MAX] = {};
        if (::getcwd(cwd, sizeof(cwd))) {
            result = std::string(cwd) + "/" + norm;
        } else {
            result = norm;
        }
    }
    if (!lpBuffer || nBufferLength <= result.size()) {
        return static_cast<DWORD>(result.size() + 1u);
    }
    std::memcpy(lpBuffer, result.c_str(), result.size() + 1u);
    if (lpFilePart) {
        char* last = std::strrchr(lpBuffer, '/');
        *lpFilePart = last ? (last + 1) : lpBuffer;
    }
    return static_cast<DWORD>(result.size());
}

DWORD WINAPI GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer) {
    const char* tmp = std::getenv("TMPDIR");
    if (!tmp || tmp[0] == '\0') {
        tmp = "/tmp/";
    }
    std::string out(tmp);
    if (!out.empty() && out.back() != '/') {
        out.push_back('/');
    }
    if (!lpBuffer || nBufferLength <= out.size()) {
        return static_cast<DWORD>(out.size() + 1u);
    }
    std::memcpy(lpBuffer, out.c_str(), out.size() + 1u);
    return static_cast<DWORD>(out.size());
}

DWORD WINAPI GetLastError() {
    return g_last_error;
}

void WINAPI SetLastError(DWORD dwErrCode) {
    g_last_error = dwErrCode;
}

// -----------------------------------------------------------------------------
// Dynamic Libraries
// -----------------------------------------------------------------------------

HMODULE WINAPI LoadLibraryA(LPCSTR lpLibFileName) {
    if (!lpLibFileName || lpLibFileName[0] == '\0') {
        g_last_error = ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    const std::string norm = normalize_path(lpLibFileName);
    void* handle = ::dlopen(norm.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        g_last_error = ERROR_MOD_NOT_FOUND;
    }
    return handle;
}

FARPROC WINAPI GetProcAddress(HMODULE hModule, LPCSTR lpProcName) {
    if (!lpProcName) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    void* target = hModule ? hModule : RTLD_DEFAULT;
    void* sym = ::dlsym(target, lpProcName);
    if (!sym) {
        g_last_error = ERROR_PROC_NOT_FOUND;
    }
    return reinterpret_cast<FARPROC>(sym);
}

BOOL WINAPI FreeLibrary(HMODULE hLibModule) {
    if (!hLibModule) {
        return FALSE;
    }
    return ::dlclose(hLibModule) == 0 ? TRUE : FALSE;
}

HMODULE WINAPI GetModuleHandleA(LPCSTR lpModuleName) {
    if (!lpModuleName || lpModuleName[0] == '\0') {
        return ::dlopen(nullptr, RTLD_NOW | RTLD_NOLOAD);
    }
    const std::string norm = normalize_path(lpModuleName);
    return ::dlopen(norm.c_str(), RTLD_NOW | RTLD_NOLOAD);
}

DWORD WINAPI GetModuleFileNameA(HMODULE /*hModule*/, LPSTR lpFilename, DWORD nSize) {
    if (!lpFilename || nSize == 0) {
        return 0;
    }
    std::string path;
#if defined(__APPLE__)
    uint32_t size = 0;
    ::_NSGetExecutablePath(nullptr, &size);
    if (size > 0) {
        std::vector<char> buf(size + 1, '\0');
        if (::_NSGetExecutablePath(buf.data(), &size) == 0) {
            char resolved[PATH_MAX] = {};
            path = (::realpath(buf.data(), resolved) != nullptr) ? resolved : buf.data();
        }
    }
#else
    char buf[PATH_MAX] = {};
    const ssize_t len = ::readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (len > 0) {
        buf[len] = '\0';
        path.assign(buf, static_cast<std::size_t>(len));
    }
#endif
    if (path.empty()) {
        lpFilename[0] = '\0';
        return 0;
    }
    const std::size_t copy_len = std::min(path.size(), static_cast<std::size_t>(nSize - 1u));
    std::memcpy(lpFilename, path.data(), copy_len);
    lpFilename[copy_len] = '\0';
    return static_cast<DWORD>(copy_len);
}

// -----------------------------------------------------------------------------
// INI Files (delegates to nr::platform::IniFile)
// -----------------------------------------------------------------------------

UINT WINAPI GetPrivateProfileIntA(LPCSTR lpAppName, LPCSTR lpKeyName, INT nDefault, LPCSTR lpFileName) {
    const std::string path = normalize_path(lpFileName);
    return static_cast<UINT>(nr::platform::ini_get_int(lpAppName, lpKeyName, nDefault, path.c_str()));
}

DWORD WINAPI GetPrivateProfileStringA(LPCSTR lpAppName,
                                      LPCSTR lpKeyName,
                                      LPCSTR lpDefault,
                                      LPSTR lpReturnedString,
                                      DWORD nSize,
                                      LPCSTR lpFileName) {
    const std::string path = normalize_path(lpFileName);
    return static_cast<DWORD>(nr::platform::ini_get_string(
        lpAppName, lpKeyName, lpDefault, lpReturnedString, static_cast<std::size_t>(nSize), path.c_str()));
}

BOOL WINAPI WritePrivateProfileStringA(LPCSTR lpAppName, LPCSTR lpKeyName, LPCSTR lpString, LPCSTR lpFileName) {
    const std::string path = normalize_path(lpFileName);
    return nr::platform::ini_write_string(lpAppName, lpKeyName, lpString, path.c_str()) ? TRUE : FALSE;
}

// -----------------------------------------------------------------------------
// Sockets
// -----------------------------------------------------------------------------

int WINAPI WSAStartup(WORD wVersionRequired, LPWSADATA lpWSAData) {
    if (lpWSAData) {
        std::memset(lpWSAData, 0, sizeof(*lpWSAData));
        lpWSAData->wVersion = wVersionRequired;
        lpWSAData->wHighVersion = MAKEWORD(2, 2);
        std::strncpy(lpWSAData->szDescription, "POSIX WinSock2 Compat", sizeof(lpWSAData->szDescription) - 1);
        std::strncpy(lpWSAData->szSystemStatus, "Running", sizeof(lpWSAData->szSystemStatus) - 1);
    }
    g_wsa_last_error = 0;
    return 0;
}

int WINAPI WSACleanup() {
    return 0;
}

int WINAPI closesocket(SOCKET s) {
    if (s < 0) {
        return SOCKET_ERROR;
    }
    const int rc = ::close(s);
    if (rc != 0) {
        g_wsa_last_error = errno;
        return SOCKET_ERROR;
    }
    return 0;
}

int WINAPI ioctlsocket(SOCKET s, long cmd, unsigned long* argp) {
    if (!argp) {
        g_wsa_last_error = EINVAL;
        return SOCKET_ERROR;
    }
    int val = static_cast<int>(*argp);
    const int rc = ::ioctl(s, static_cast<unsigned long>(cmd), &val);
    if (rc != 0) {
        g_wsa_last_error = errno;
        return SOCKET_ERROR;
    }
    *argp = static_cast<unsigned long>(val);
    return 0;
}

int WINAPI WSAGetLastError() {
    return g_wsa_last_error != 0 ? g_wsa_last_error : errno;
}

void WINAPI WSASetLastError(int iError) {
    g_wsa_last_error = iError;
}

// -----------------------------------------------------------------------------
// CRT Helpers
// -----------------------------------------------------------------------------

int _stricmp(const char* a, const char* b) {
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    while (*a && *b) {
        const int ca = std::tolower(static_cast<unsigned char>(*a));
        const int cb = std::tolower(static_cast<unsigned char>(*b));
        if (ca != cb) {
            return ca - cb;
        }
        ++a;
        ++b;
    }
    return std::tolower(static_cast<unsigned char>(*a)) -
           std::tolower(static_cast<unsigned char>(*b));
}

int _strnicmp(const char* a, const char* b, std::size_t count) {
    if (count == 0) return 0;
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    for (std::size_t i = 0; i < count; ++i) {
        const int ca = std::tolower(static_cast<unsigned char>(a[i]));
        const int cb = std::tolower(static_cast<unsigned char>(b[i]));
        if (ca != cb || a[i] == '\0' || b[i] == '\0') {
            return ca - cb;
        }
    }
    return 0;
}

char* _strdup(const char* s) {
    if (!s) {
        return nullptr;
    }
    const std::size_t len = std::strlen(s) + 1u;
    char* copy = static_cast<char*>(std::malloc(len));
    if (copy) {
        std::memcpy(copy, s, len);
    }
    return copy;
}

int _vsnprintf(char* buffer, std::size_t count, const char* format, std::va_list args) {
    if (!format) {
        return -1;
    }
    return std::vsnprintf(buffer, count, format, args);
}

int _snprintf(char* buffer, std::size_t count, const char* format, ...) {
    std::va_list args;
    va_start(args, format);
    const int rc = _vsnprintf(buffer, count, format, args);
    va_end(args);
    return rc;
}

int _finite(double x) {
    return std::isfinite(x) ? 1 : 0;
}

int _isnan(double x) {
    return std::isnan(x) ? 1 : 0;
}

unsigned int _control87(unsigned int new_cw, unsigned int mask) {
    static thread_local unsigned int current_cw = _CW_DEFAULT;
    current_cw = (current_cw & ~mask) | (new_cw & mask);
    return current_cw;
}

unsigned int _clear87() {
    return 0u;
}

unsigned int _status87() {
    return 0u;
}

unsigned int _clearfp() {
    return 0u;
}

char* _strupr(char* s) {
    if (!s) return nullptr;
    for (char* p = s; *p != '\0'; ++p) {
        *p = static_cast<char>(std::toupper(static_cast<unsigned char>(*p)));
    }
    return s;
}

char* _strlwr(char* s) {
    if (!s) return nullptr;
    for (char* p = s; *p != '\0'; ++p) {
        *p = static_cast<char>(std::tolower(static_cast<unsigned char>(*p)));
    }
    return s;
}

// -----------------------------------------------------------------------------
// Debug / UI / Process / COM
// -----------------------------------------------------------------------------

void WINAPI OutputDebugStringA(LPCSTR lpOutputString) {
    if (lpOutputString) {
        std::fputs(lpOutputString, stderr);
    }
}

int WINAPI MessageBoxA(HWND /*hWnd*/, LPCSTR lpText, LPCSTR lpCaption, UINT /*uType*/) {
    std::fprintf(stderr, "[MessageBox] %s: %s\n",
                 lpCaption ? lpCaption : "",
                 lpText ? lpText : "");
    return IDOK;
}

static std::string g_unix_command_line;

extern "C" void nr_win32_set_command_line(int argc, char** argv) {
    g_unix_command_line.clear();
    for (int i = 0; i < argc; ++i) {
        if (i > 0) g_unix_command_line.push_back(' ');
        if (argv[i]) g_unix_command_line.append(argv[i]);
    }
}

LPSTR WINAPI GetCommandLineA() {
    if (g_unix_command_line.empty()) {
        static char empty_cmd[] = "";
        return empty_cmd;
    }
    return &g_unix_command_line[0];
}

BOOL WINAPI CreateProcessA(LPCSTR /*lpApplicationName*/,
                           LPSTR /*lpCommandLine*/,
                           LPSECURITY_ATTRIBUTES /*lpProcessAttributes*/,
                           LPSECURITY_ATTRIBUTES /*lpThreadAttributes*/,
                           BOOL /*bInheritHandles*/,
                           DWORD /*dwCreationFlags*/,
                           LPVOID /*lpEnvironment*/,
                           LPCSTR /*lpCurrentDirectory*/,
                           LPSTARTUPINFOA /*lpStartupInfo*/,
                           LPPROCESS_INFORMATION /*lpProcessInformation*/) {
    g_last_error = ERROR_ACCESS_DENIED;
    return FALSE;
}

HINSTANCE WINAPI ShellExecuteA(HWND /*hwnd*/,
                               LPCSTR /*lpOperation*/,
                               LPCSTR /*lpFile*/,
                               LPCSTR /*lpParameters*/,
                               LPCSTR /*lpDirectory*/,
                               INT /*nShowCmd*/) {
    return reinterpret_cast<HINSTANCE>(static_cast<std::uintptr_t>(0));
}

BOOL WINAPI SystemParametersInfoA(UINT /*uiAction*/, UINT /*uiParam*/, PVOID pvParam, UINT /*fWinIni*/) {
    if (pvParam) {
        *static_cast<int*>(pvParam) = 0;
    }
    return TRUE;
}

void WINAPI GetSystemInfo(LPSYSTEM_INFO lpSystemInfo) {
    if (!lpSystemInfo) {
        return;
    }
    std::memset(lpSystemInfo, 0, sizeof(*lpSystemInfo));
    const long pg = ::sysconf(_SC_PAGESIZE);
    const long cpus = ::sysconf(_SC_NPROCESSORS_ONLN);
    lpSystemInfo->dwPageSize = pg > 0 ? static_cast<DWORD>(pg) : 4096u;
    lpSystemInfo->dwAllocationGranularity = 65536u;
    lpSystemInfo->dwNumberOfProcessors = cpus > 0 ? static_cast<DWORD>(cpus) : 1u;
}

HRESULT WINAPI CoInitialize(LPVOID /*pvReserved*/) {
    return S_OK;
}

void WINAPI CoUninitialize() {
}

HRESULT WINAPI CoCreateInstance(REFCLSID /*rclsid*/,
                                IUnknown* /*pUnkOuter*/,
                                DWORD /*dwClsContext*/,
                                REFIID /*riid*/,
                                LPVOID* ppv) {
    if (ppv) {
        *ppv = nullptr;
    }
    return CLASS_E_CLASSNOTAVAILABLE;
}

// -----------------------------------------------------------------------------
// Extended Win32 APIs (TLS / Std / File / Process / Env / Codepage / GDI)
// -----------------------------------------------------------------------------

#if !defined(__APPLE__)
extern "C" char** environ;
#endif

static inline char** nr_get_environ() noexcept {
#if defined(__APPLE__)
    char*** envp = ::_NSGetEnviron();
    return envp ? *envp : nullptr;
#else
    return environ;
#endif
}

namespace {

std::mutex g_tls_mutex;
struct TlsSlot {
    bool          in_use = false;
    pthread_key_t key{};
};
std::vector<TlsSlot> g_tls_slots;

FileHandle g_std_in_handle  = {{kHandleMagic, HandleKind::File}, STDIN_FILENO};
FileHandle g_std_out_handle = {{kHandleMagic, HandleKind::File}, STDOUT_FILENO};
FileHandle g_std_err_handle = {{kHandleMagic, HandleKind::File}, STDERR_FILENO};
HANDLE g_cur_std_in  = &g_std_in_handle;
HANDLE g_cur_std_out = &g_std_out_handle;
HANDLE g_cur_std_err = &g_std_err_handle;

int g_current_process_sentinel = 0;

} // namespace

DWORD WINAPI TlsAlloc() {
    std::lock_guard<std::mutex> lock(g_tls_mutex);
    for (std::size_t i = 0; i < g_tls_slots.size(); ++i) {
        if (!g_tls_slots[i].in_use) {
            if (::pthread_key_create(&g_tls_slots[i].key, nullptr) != 0) {
                g_last_error = ERROR_NOT_ENOUGH_MEMORY;
                return TLS_OUT_OF_INDEXES;
            }
            g_tls_slots[i].in_use = true;
            return static_cast<DWORD>(i);
        }
    }
    TlsSlot slot{};
    if (::pthread_key_create(&slot.key, nullptr) != 0) {
        g_last_error = ERROR_NOT_ENOUGH_MEMORY;
        return TLS_OUT_OF_INDEXES;
    }
    slot.in_use = true;
    g_tls_slots.push_back(slot);
    return static_cast<DWORD>(g_tls_slots.size() - 1u);
}

BOOL WINAPI TlsFree(DWORD dwTlsIndex) {
    std::lock_guard<std::mutex> lock(g_tls_mutex);
    if (dwTlsIndex >= g_tls_slots.size() || !g_tls_slots[dwTlsIndex].in_use) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return FALSE;
    }
    ::pthread_key_delete(g_tls_slots[dwTlsIndex].key);
    g_tls_slots[dwTlsIndex].in_use = false;
    return TRUE;
}

LPVOID WINAPI TlsGetValue(DWORD dwTlsIndex) {
    pthread_key_t key{};
    {
        std::lock_guard<std::mutex> lock(g_tls_mutex);
        if (dwTlsIndex >= g_tls_slots.size() || !g_tls_slots[dwTlsIndex].in_use) {
            g_last_error = ERROR_INVALID_PARAMETER;
            return nullptr;
        }
        key = g_tls_slots[dwTlsIndex].key;
    }
    g_last_error = ERROR_SUCCESS;
    return ::pthread_getspecific(key);
}

BOOL WINAPI TlsSetValue(DWORD dwTlsIndex, LPVOID lpTlsValue) {
    pthread_key_t key{};
    {
        std::lock_guard<std::mutex> lock(g_tls_mutex);
        if (dwTlsIndex >= g_tls_slots.size() || !g_tls_slots[dwTlsIndex].in_use) {
            g_last_error = ERROR_INVALID_PARAMETER;
            return FALSE;
        }
        key = g_tls_slots[dwTlsIndex].key;
    }
    return ::pthread_setspecific(key, lpTlsValue) == 0 ? TRUE : FALSE;
}

HANDLE WINAPI GetStdHandle(DWORD nStdHandle) {
    switch (nStdHandle) {
    case STD_INPUT_HANDLE:  return g_cur_std_in;
    case STD_OUTPUT_HANDLE: return g_cur_std_out;
    case STD_ERROR_HANDLE:  return g_cur_std_err;
    default:                return INVALID_HANDLE_VALUE;
    }
}

BOOL WINAPI SetStdHandle(DWORD nStdHandle, HANDLE hHandle) {
    switch (nStdHandle) {
    case STD_INPUT_HANDLE:  g_cur_std_in = hHandle; return TRUE;
    case STD_OUTPUT_HANDLE: g_cur_std_out = hHandle; return TRUE;
    case STD_ERROR_HANDLE:  g_cur_std_err = hHandle; return TRUE;
    default:                return FALSE;
    }
}

DWORD WINAPI GetFileType(HANDLE hFile) {
    auto* base = static_cast<Win32Handle*>(hFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::File) {
        return FILE_TYPE_UNKNOWN;
    }
    auto* fh = static_cast<FileHandle*>(base);
    struct stat st {};
    if (::fstat(fh->fd, &st) != 0) {
        return FILE_TYPE_UNKNOWN;
    }
    if (S_ISREG(st.st_mode))  return FILE_TYPE_DISK;
    if (S_ISCHR(st.st_mode))  return FILE_TYPE_CHAR;
    if (S_ISFIFO(st.st_mode) || S_ISSOCK(st.st_mode)) return FILE_TYPE_PIPE;
    return FILE_TYPE_UNKNOWN;
}

BOOL WINAPI SetEndOfFile(HANDLE hFile) {
    auto* base = static_cast<Win32Handle*>(hFile);
    if (!base || base->magic != kHandleMagic || base->kind != HandleKind::File) {
        g_last_error = ERROR_INVALID_HANDLE;
        return FALSE;
    }
    auto* fh = static_cast<FileHandle*>(base);
    const off_t pos = ::lseek(fh->fd, 0, SEEK_CUR);
    if (pos == static_cast<off_t>(-1)) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    if (::ftruncate(fh->fd, pos) != 0) {
        g_last_error = errno_to_win32(errno);
        return FALSE;
    }
    return TRUE;
}

UINT WINAPI SetHandleCount(UINT uNumber) {
    return uNumber;
}

HANDLE WINAPI HeapCreate(DWORD /*flOptions*/, SIZE_T /*dwInitialSize*/, SIZE_T /*dwMaximumSize*/) {
    return GetProcessHeap();
}

BOOL WINAPI HeapDestroy(HANDLE /*hHeap*/) {
    return TRUE;
}

BOOL WINAPI DuplicateHandle(HANDLE /*hSourceProcessHandle*/,
                            HANDLE hSourceHandle,
                            HANDLE /*hTargetProcessHandle*/,
                            LPHANDLE lpTargetHandle,
                            DWORD /*dwDesiredAccess*/,
                            BOOL /*bInheritHandle*/,
                            DWORD /*dwOptions*/) {
    if (!lpTargetHandle) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return FALSE;
    }
    auto* base = static_cast<Win32Handle*>(hSourceHandle);
    if (base && base->magic == kHandleMagic && base->kind == HandleKind::File) {
        auto* src = static_cast<FileHandle*>(base);
        const int dup_fd = ::dup(src->fd);
        if (dup_fd < 0) {
            g_last_error = errno_to_win32(errno);
            return FALSE;
        }
        auto* fh = new FileHandle();
        fh->magic = kHandleMagic;
        fh->kind = HandleKind::File;
        fh->fd = dup_fd;
        *lpTargetHandle = static_cast<HANDLE>(fh);
        return TRUE;
    }
    *lpTargetHandle = hSourceHandle;
    return TRUE;
}

UINT WINAPI GetDriveTypeA(LPCSTR /*lpRootPathName*/) {
    return DRIVE_FIXED;
}

HANDLE WINAPI CreateMutexA(LPSECURITY_ATTRIBUTES /*lpMutexAttributes*/, BOOL bInitialOwner, LPCSTR /*lpName*/) {
    return CreateEventA(nullptr, FALSE, bInitialOwner ? FALSE : TRUE, nullptr);
}

BOOL WINAPI ReleaseMutex(HANDLE hMutex) {
    return SetEvent(hMutex);
}

BOOL WINAPI DeviceIoControl(HANDLE /*hDevice*/, DWORD /*dwIoControlCode*/,
                            LPVOID /*lpInBuffer*/, DWORD /*nInBufferSize*/,
                            LPVOID /*lpOutBuffer*/, DWORD /*nOutBufferSize*/,
                            LPDWORD lpBytesReturned, LPOVERLAPPED /*lpOverlapped*/) {
    if (lpBytesReturned) {
        *lpBytesReturned = 0;
    }
    return FALSE;
}

HANDLE WINAPI GetCurrentProcess() {
    return static_cast<HANDLE>(&g_current_process_sentinel);
}

BOOL WINAPI TerminateProcess(HANDLE /*hProcess*/, UINT uExitCode) {
    std::_Exit(static_cast<int>(uExitCode));
}

void WINAPI ExitProcess(UINT uExitCode) {
    std::exit(static_cast<int>(uExitCode));
}

void WINAPI GetStartupInfoA(LPSTARTUPINFOA lpStartupInfo) {
    if (!lpStartupInfo) {
        return;
    }
    std::memset(lpStartupInfo, 0, sizeof(*lpStartupInfo));
    lpStartupInfo->cb = sizeof(*lpStartupInfo);
    lpStartupInfo->wShowWindow = SW_SHOWNORMAL;
    lpStartupInfo->hStdInput = g_cur_std_in;
    lpStartupInfo->hStdOutput = g_cur_std_out;
    lpStartupInfo->hStdError = g_cur_std_err;
}

DWORD WINAPI GetVersion() {
    // Windows XP SP3 style version word: major=5, minor=1, build=2600
    return (2600u << 16) | (1u << 8) | 5u;
}

BOOL WINAPI GetVersionExA(LPOSVERSIONINFOA lpVersionInformation) {
    if (!lpVersionInformation) {
        return FALSE;
    }
    lpVersionInformation->dwMajorVersion = 5;
    lpVersionInformation->dwMinorVersion = 1;
    lpVersionInformation->dwBuildNumber = 2600;
    lpVersionInformation->dwPlatformId = VER_PLATFORM_WIN32_NT;
    lpVersionInformation->szCSDVersion[0] = '\0';
    return TRUE;
}

DWORD WINAPI GetEnvironmentVariableA(LPCSTR lpName, LPSTR lpBuffer, DWORD nSize) {
    if (!lpName) {
        g_last_error = ERROR_INVALID_PARAMETER;
        return 0;
    }
    const char* val = std::getenv(lpName);
    if (!val) {
        g_last_error = ERROR_FILE_NOT_FOUND;
        return 0;
    }
    const std::size_t len = std::strlen(val);
    if (!lpBuffer || nSize <= len) {
        return static_cast<DWORD>(len + 1u);
    }
    std::memcpy(lpBuffer, val, len + 1u);
    return static_cast<DWORD>(len);
}

BOOL WINAPI SetEnvironmentVariableA(LPCSTR lpName, LPCSTR lpValue) {
    if (!lpName) {
        return FALSE;
    }
    if (!lpValue) {
        return ::unsetenv(lpName) == 0 ? TRUE : FALSE;
    }
    return ::setenv(lpName, lpValue, 1) == 0 ? TRUE : FALSE;
}

LPSTR WINAPI GetEnvironmentStringsA() {
    char** env = nr_get_environ();
    std::size_t total = 1u;
    if (env) {
        for (char** p = env; *p; ++p) {
            total += std::strlen(*p) + 1u;
        }
    }
    char* block = static_cast<char*>(std::malloc(total + 1u));
    if (!block) {
        return nullptr;
    }
    char* dst = block;
    if (env) {
        for (char** p = env; *p; ++p) {
            const std::size_t len = std::strlen(*p) + 1u;
            std::memcpy(dst, *p, len);
            dst += len;
        }
    }
    *dst = '\0';
    return block;
}

LPWSTR WINAPI GetEnvironmentStringsW() {
    LPSTR narrow = GetEnvironmentStringsA();
    if (!narrow) {
        return nullptr;
    }
    std::size_t count = 0;
    const char* p = narrow;
    while (*p != '\0') {
        const std::size_t len = std::strlen(p) + 1u;
        count += len;
        p += len;
    }
    count += 1u;
    WCHAR* wide = static_cast<WCHAR*>(std::malloc(count * sizeof(WCHAR)));
    if (wide) {
        for (std::size_t i = 0; i < count; ++i) {
            wide[i] = static_cast<WCHAR>(static_cast<unsigned char>(narrow[i]));
        }
    }
    std::free(narrow);
    return wide;
}

BOOL WINAPI FreeEnvironmentStringsA(LPSTR lpszEnvironmentBlock) {
    std::free(lpszEnvironmentBlock);
    return TRUE;
}

BOOL WINAPI FreeEnvironmentStringsW(LPWSTR lpszEnvironmentBlock) {
    std::free(lpszEnvironmentBlock);
    return TRUE;
}

SIZE_T WINAPI VirtualQuery(LPCVOID lpAddress, PMEMORY_BASIC_INFORMATION lpBuffer, SIZE_T dwLength) {
    if (!lpBuffer || dwLength < sizeof(MEMORY_BASIC_INFORMATION)) {
        return 0;
    }
    std::memset(lpBuffer, 0, sizeof(*lpBuffer));
    const long pg = ::sysconf(_SC_PAGESIZE);
    const std::uintptr_t page = pg > 0 ? static_cast<std::uintptr_t>(pg) : 4096u;
    const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(lpAddress) & ~(page - 1u);
    lpBuffer->BaseAddress = reinterpret_cast<PVOID>(base);
    lpBuffer->AllocationBase = lpBuffer->BaseAddress;
    lpBuffer->AllocationProtect = PAGE_READWRITE;
    lpBuffer->RegionSize = page;
    lpBuffer->State = MEM_COMMIT;
    lpBuffer->Protect = PAGE_READWRITE;
    return sizeof(MEMORY_BASIC_INFORMATION);
}

UINT WINAPI GetACP() {
    return 1252u;
}

UINT WINAPI GetOEMCP() {
    return 437u;
}

BOOL WINAPI GetCPInfo(UINT /*CodePage*/, LPCPINFO lpCPInfo) {
    if (!lpCPInfo) {
        return FALSE;
    }
    std::memset(lpCPInfo, 0, sizeof(*lpCPInfo));
    lpCPInfo->MaxCharSize = 1;
    lpCPInfo->DefaultChar[0] = '?';
    return TRUE;
}

int WINAPI MultiByteToWideChar(UINT /*CodePage*/, DWORD /*dwFlags*/, LPCSTR lpMultiByteStr,
                               int cbMultiByte, LPWSTR lpWideCharStr, int cchWideChar) {
    if (!lpMultiByteStr) {
        return 0;
    }
    const int src_len = (cbMultiByte < 0) ? static_cast<int>(std::strlen(lpMultiByteStr) + 1u) : cbMultiByte;
    if (cchWideChar == 0 || !lpWideCharStr) {
        return src_len;
    }
    const int n = std::min(src_len, cchWideChar);
    for (int i = 0; i < n; ++i) {
        lpWideCharStr[i] = static_cast<WCHAR>(static_cast<unsigned char>(lpMultiByteStr[i]));
    }
    return n;
}

int WINAPI WideCharToMultiByte(UINT /*CodePage*/, DWORD /*dwFlags*/, LPCWSTR lpWideCharStr,
                               int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte,
                               LPCSTR /*lpDefaultChar*/, LPBOOL lpUsedDefaultChar) {
    if (lpUsedDefaultChar) {
        *lpUsedDefaultChar = FALSE;
    }
    if (!lpWideCharStr) {
        return 0;
    }
    int src_len = cchWideChar;
    if (src_len < 0) {
        src_len = 0;
        while (lpWideCharStr[src_len] != 0) {
            ++src_len;
        }
        ++src_len;
    }
    if (cbMultiByte == 0 || !lpMultiByteStr) {
        return src_len;
    }
    const int n = std::min(src_len, cbMultiByte);
    for (int i = 0; i < n; ++i) {
        const WCHAR ch = lpWideCharStr[i];
        lpMultiByteStr[i] = (ch < 0x100u) ? static_cast<char>(ch) : '?';
    }
    return n;
}

static WORD classify_ctype1(unsigned int ch) {
    WORD bits = 0;
    if (ch < 128u) {
        const int c = static_cast<int>(ch);
        if (std::isupper(c))  bits |= C1_UPPER | C1_ALPHA;
        if (std::islower(c))  bits |= C1_LOWER | C1_ALPHA;
        if (std::isdigit(c))  bits |= C1_DIGIT;
        if (std::isspace(c))  bits |= C1_SPACE;
        if (std::ispunct(c))  bits |= C1_PUNCT;
        if (std::iscntrl(c))  bits |= C1_CNTRL;
        if (ch == ' ' || ch == '\t') bits |= C1_BLANK;
        if (std::isxdigit(c)) bits |= C1_XDIGIT;
    }
    return bits;
}

BOOL WINAPI GetStringTypeA(LCID /*Locale*/, DWORD dwInfoType, LPCSTR lpSrcStr, int cchSrc, LPWORD lpCharType) {
    if (!lpSrcStr || !lpCharType) {
        return FALSE;
    }
    const int n = (cchSrc < 0) ? static_cast<int>(std::strlen(lpSrcStr) + 1u) : cchSrc;
    for (int i = 0; i < n; ++i) {
        lpCharType[i] = (dwInfoType == CT_CTYPE1) ? classify_ctype1(static_cast<unsigned char>(lpSrcStr[i])) : 0u;
    }
    return TRUE;
}

BOOL WINAPI GetStringTypeW(DWORD dwInfoType, LPCWSTR lpSrcStr, int cchSrc, LPWORD lpCharType) {
    if (!lpSrcStr || !lpCharType) {
        return FALSE;
    }
    int n = cchSrc;
    if (n < 0) {
        n = 0;
        while (lpSrcStr[n] != 0) ++n;
        ++n;
    }
    for (int i = 0; i < n; ++i) {
        lpCharType[i] = (dwInfoType == CT_CTYPE1) ? classify_ctype1(lpSrcStr[i]) : 0u;
    }
    return TRUE;
}

int WINAPI CompareStringA(LCID /*Locale*/, DWORD dwCmpFlags, LPCSTR lpString1, int cchCount1,
                          LPCSTR lpString2, int cchCount2) {
    if (!lpString1 || !lpString2) return 0;
    const int n1 = (cchCount1 < 0) ? static_cast<int>(std::strlen(lpString1)) : cchCount1;
    const int n2 = (cchCount2 < 0) ? static_cast<int>(std::strlen(lpString2)) : cchCount2;
    const int n = std::min(n1, n2);
    const bool nocase = (dwCmpFlags & NORM_IGNORECASE) != 0;
    for (int i = 0; i < n; ++i) {
        unsigned char a = static_cast<unsigned char>(lpString1[i]);
        unsigned char b = static_cast<unsigned char>(lpString2[i]);
        if (nocase) {
            a = static_cast<unsigned char>(std::tolower(a));
            b = static_cast<unsigned char>(std::tolower(b));
        }
        if (a != b) return a < b ? CSTR_LESS_THAN : CSTR_GREATER_THAN;
    }
    if (n1 != n2) return n1 < n2 ? CSTR_LESS_THAN : CSTR_GREATER_THAN;
    return CSTR_EQUAL;
}

int WINAPI CompareStringW(LCID /*Locale*/, DWORD dwCmpFlags, LPCWSTR lpString1, int cchCount1,
                          LPCWSTR lpString2, int cchCount2) {
    if (!lpString1 || !lpString2) return 0;
    int n1 = cchCount1;
    if (n1 < 0) { n1 = 0; while (lpString1[n1] != 0) ++n1; }
    int n2 = cchCount2;
    if (n2 < 0) { n2 = 0; while (lpString2[n2] != 0) ++n2; }
    const int n = std::min(n1, n2);
    const bool nocase = (dwCmpFlags & NORM_IGNORECASE) != 0;
    for (int i = 0; i < n; ++i) {
        WCHAR a = lpString1[i];
        WCHAR b = lpString2[i];
        if (nocase) {
            if (a < 128u) a = static_cast<WCHAR>(std::tolower(static_cast<int>(a)));
            if (b < 128u) b = static_cast<WCHAR>(std::tolower(static_cast<int>(b)));
        }
        if (a != b) return a < b ? CSTR_LESS_THAN : CSTR_GREATER_THAN;
    }
    if (n1 != n2) return n1 < n2 ? CSTR_LESS_THAN : CSTR_GREATER_THAN;
    return CSTR_EQUAL;
}

HWND WINAPI GetDesktopWindow() {
    return nullptr;
}

HDC WINAPI GetDC(HWND /*hWnd*/) {
    return reinterpret_cast<HDC>(static_cast<std::uintptr_t>(1));
}

int WINAPI ReleaseDC(HWND /*hWnd*/, HDC /*hDC*/) {
    return 1;
}

HDC WINAPI CreateCompatibleDC(HDC /*hdc*/) {
    return reinterpret_cast<HDC>(static_cast<std::uintptr_t>(1));
}

BOOL WINAPI DeleteDC(HDC /*hdc*/) {
    return TRUE;
}

HGDIOBJ WINAPI SelectObject(HDC /*hdc*/, HGDIOBJ h) {
    return h;
}

BOOL WINAPI DeleteObject(HGDIOBJ /*ho*/) {
    return TRUE;
}

BOOL WINAPI BitBlt(HDC /*hdc*/, int /*x*/, int /*y*/, int /*cx*/, int /*cy*/,
                   HDC /*hdcSrc*/, int /*x1*/, int /*y1*/, DWORD /*rop*/) {
    return TRUE;
}

BOOL WINAPI StretchBlt(HDC /*hdcDest*/, int /*xDest*/, int /*yDest*/, int /*wDest*/, int /*hDest*/,
                       HDC /*hdcSrc*/, int /*xSrc*/, int /*ySrc*/, int /*wSrc*/, int /*hSrc*/, DWORD /*rop*/) {
    return TRUE;
}

int WINAPI GetDeviceCaps(HDC /*hdc*/, int index) {
    if (index == BITSPIXEL) return 32;
    if (index == HORZRES)   return 1920;
    if (index == VERTRES)   return 1080;
    return 0;
}

HBITMAP WINAPI CreateDIBSection(HDC /*hdc*/, const BITMAPINFO* pbmi, UINT /*usage*/,
                                VOID** ppvBits, HANDLE /*hSection*/, DWORD /*offset*/) {
    if (ppvBits) {
        *ppvBits = nullptr;
    }
    if (!pbmi) {
        return nullptr;
    }
    const std::size_t w = pbmi->bmiHeader.biWidth > 0 ? static_cast<std::size_t>(pbmi->bmiHeader.biWidth) : 1u;
    const std::size_t h = pbmi->bmiHeader.biHeight != 0
        ? static_cast<std::size_t>(pbmi->bmiHeader.biHeight < 0 ? -pbmi->bmiHeader.biHeight : pbmi->bmiHeader.biHeight)
        : 1u;
    const std::size_t bpp = pbmi->bmiHeader.biBitCount > 0 ? static_cast<std::size_t>(pbmi->bmiHeader.biBitCount) : 32u;
    const std::size_t stride = ((w * bpp + 31u) / 32u) * 4u;
    void* bits = std::calloc(1u, stride * h);
    if (ppvBits) {
        *ppvBits = bits;
    }
    return static_cast<HBITMAP>(bits);
}

int WINAPI LCMapStringA(LCID /*Locale*/, DWORD dwMapFlags, LPCSTR lpSrcStr, int cchSrc,
                        LPSTR lpDestStr, int cchDest) {
    if (!lpSrcStr) return 0;
    const int n = (cchSrc < 0) ? static_cast<int>(std::strlen(lpSrcStr) + 1u) : cchSrc;
    if (cchDest == 0 || !lpDestStr) return n;
    const int count = std::min(n, cchDest);
    for (int i = 0; i < count; ++i) {
        unsigned char c = static_cast<unsigned char>(lpSrcStr[i]);
        if ((dwMapFlags & LCMAP_LOWERCASE) != 0) c = static_cast<unsigned char>(std::tolower(c));
        else if ((dwMapFlags & LCMAP_UPPERCASE) != 0) c = static_cast<unsigned char>(std::toupper(c));
        lpDestStr[i] = static_cast<char>(c);
    }
    return count;
}

int WINAPI LCMapStringW(LCID /*Locale*/, DWORD dwMapFlags, LPCWSTR lpSrcStr, int cchSrc,
                        LPWSTR lpDestStr, int cchDest) {
    if (!lpSrcStr) return 0;
    int n = cchSrc;
    if (n < 0) { n = 0; while (lpSrcStr[n] != 0) ++n; ++n; }
    if (cchDest == 0 || !lpDestStr) return n;
    const int count = std::min(n, cchDest);
    for (int i = 0; i < count; ++i) {
        WCHAR c = lpSrcStr[i];
        if (c < 128u) {
            if ((dwMapFlags & LCMAP_LOWERCASE) != 0) c = static_cast<WCHAR>(std::tolower(static_cast<int>(c)));
            else if ((dwMapFlags & LCMAP_UPPERCASE) != 0) c = static_cast<WCHAR>(std::toupper(static_cast<int>(c)));
        }
        lpDestStr[i] = c;
    }
    return count;
}

int WINAPI GetLocaleInfoA(LCID /*Locale*/, LCTYPE /*LCType*/, LPSTR lpLCData, int cchData) {
    static constexpr char kDefault[] = "C";
    if (cchData == 0 || !lpLCData) return static_cast<int>(sizeof(kDefault));
    const int n = std::min(static_cast<int>(sizeof(kDefault)), cchData);
    std::memcpy(lpLCData, kDefault, static_cast<std::size_t>(n));
    return n;
}

int WINAPI GetLocaleInfoW(LCID /*Locale*/, LCTYPE /*LCType*/, LPWSTR lpLCData, int cchData) {
    if (cchData == 0 || !lpLCData) return 2;
    if (cchData >= 2) {
        lpLCData[0] = static_cast<WCHAR>('C');
        lpLCData[1] = 0;
        return 2;
    }
    lpLCData[0] = 0;
    return 1;
}

UINT WINAPI GetSystemDirectoryA(LPSTR lpBuffer, UINT uSize) {
    static constexpr char kSysDir[] = "/usr/lib";
    const UINT len = static_cast<UINT>(sizeof(kSysDir) - 1u);
    if (!lpBuffer || uSize <= len) return len + 1u;
    std::memcpy(lpBuffer, kSysDir, len + 1u);
    return len;
}

namespace {
LPTOP_LEVEL_EXCEPTION_FILTER g_unhandled_filter = nullptr;
int g_current_thread_sentinel = 0;
} // namespace

HANDLE WINAPI CreateFileMappingA(HANDLE /*hFile*/, LPSECURITY_ATTRIBUTES /*lpAttr*/, DWORD /*flProtect*/,
                                 DWORD /*dwMaxHigh*/, DWORD /*dwMaxLow*/, LPCSTR /*lpName*/) {
    return nullptr;
}
HANDLE WINAPI OpenFileMappingA(DWORD /*dwDesiredAccess*/, BOOL /*bInheritHandle*/, LPCSTR /*lpName*/) {
    return nullptr;
}
LPVOID WINAPI MapViewOfFile(HANDLE /*hFileMappingObject*/, DWORD /*dwDesiredAccess*/,
                            DWORD /*dwFileOffsetHigh*/, DWORD /*dwFileOffsetLow*/, SIZE_T /*dwNumberOfBytesToMap*/) {
    return nullptr;
}
BOOL WINAPI UnmapViewOfFile(LPCVOID /*lpBaseAddress*/) {
    return TRUE;
}
HANDLE WINAPI OpenEventA(DWORD /*dwDesiredAccess*/, BOOL /*bInheritHandle*/, LPCSTR /*lpName*/) {
    return nullptr;
}

LPTOP_LEVEL_EXCEPTION_FILTER WINAPI SetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER lpFilter) {
    LPTOP_LEVEL_EXCEPTION_FILTER prev = g_unhandled_filter;
    g_unhandled_filter = lpFilter;
    return prev;
}
LONG WINAPI UnhandledExceptionFilter(EXCEPTION_POINTERS* /*ExceptionInfo*/) {
    return EXCEPTION_CONTINUE_SEARCH;
}
void WINAPI RaiseException(DWORD /*dwExceptionCode*/, DWORD /*dwExceptionFlags*/,
                           DWORD /*nNumberOfArguments*/, const ULONG_PTR* /*lpArguments*/) {
}

DWORD WINAPI GetPriorityClass(HANDLE /*hProcess*/) { return NORMAL_PRIORITY_CLASS; }
BOOL WINAPI SetPriorityClass(HANDLE /*hProcess*/, DWORD /*dwPriorityClass*/) { return TRUE; }
HANDLE WINAPI GetCurrentThread() { return static_cast<HANDLE>(&g_current_thread_sentinel); }
BOOL WINAPI SetThreadPriority(HANDLE /*hThread*/, int /*nPriority*/) { return TRUE; }
DWORD WINAPI ResumeThread(HANDLE /*hThread*/) { return 0; }
DWORD WINAPI SuspendThread(HANDLE /*hThread*/) { return 0; }

BOOL WINAPI GetCommState(HANDLE /*hFile*/, LPDCB /*lpDCB*/) { return FALSE; }
BOOL WINAPI SetCommState(HANDLE /*hFile*/, LPDCB /*lpDCB*/) { return FALSE; }
BOOL WINAPI GetCommTimeouts(HANDLE /*hFile*/, LPCOMMTIMEOUTS /*lpCommTimeouts*/) { return FALSE; }
BOOL WINAPI SetCommTimeouts(HANDLE /*hFile*/, LPCOMMTIMEOUTS /*lpCommTimeouts*/) { return FALSE; }
BOOL WINAPI PurgeComm(HANDLE /*hFile*/, DWORD /*dwFlags*/) { return FALSE; }
BOOL WINAPI ClearCommError(HANDLE /*hFile*/, LPDWORD /*lpErrors*/, LPCOMSTAT /*lpStat*/) { return FALSE; }
BOOL WINAPI EscapeCommFunction(HANDLE /*hFile*/, DWORD /*dwFunc*/) { return FALSE; }
BOOL WINAPI GetOverlappedResult(HANDLE /*hFile*/, LPOVERLAPPED /*lpOverlapped*/,
                                LPDWORD lpNumberOfBytesTransferred, BOOL /*bWait*/) {
    if (lpNumberOfBytesTransferred) *lpNumberOfBytesTransferred = 0;
    return FALSE;
}

LONG WINAPI RegOpenKeyExA(HKEY /*hKey*/, LPCSTR /*lpSubKey*/, DWORD /*ulOptions*/,
                          REGSAM /*samDesired*/, HKEY* phkResult) {
    if (phkResult) *phkResult = nullptr;
    return static_cast<LONG>(ERROR_FILE_NOT_FOUND);
}
LONG WINAPI RegCloseKey(HKEY /*hKey*/) { return ERROR_SUCCESS; }
LONG WINAPI RegQueryValueExA(HKEY /*hKey*/, LPCSTR /*lpValueName*/, LPDWORD /*lpReserved*/,
                             LPDWORD /*lpType*/, LPBYTE /*lpData*/, LPDWORD /*lpcbData*/) {
    return static_cast<LONG>(ERROR_FILE_NOT_FOUND);
}
LONG WINAPI RegSetValueExA(HKEY /*hKey*/, LPCSTR /*lpValueName*/, DWORD /*Reserved*/,
                           DWORD /*dwType*/, const BYTE* /*lpData*/, DWORD /*cbData*/) {
    return static_cast<LONG>(ERROR_ACCESS_DENIED);
}
LONG WINAPI RegEnumKeyExA(HKEY /*hKey*/, DWORD /*dwIndex*/, LPSTR /*lpName*/, LPDWORD /*lpcchName*/,
                          LPDWORD /*lpReserved*/, LPSTR /*lpClass*/, LPDWORD /*lpcchClass*/,
                          PFILETIME /*lpftLastWriteTime*/) {
    return static_cast<LONG>(ERROR_NO_MORE_FILES);
}

DWORD WINAPI GetFileVersionInfoSizeA(LPCSTR /*lptstrFilename*/, LPDWORD lpdwHandle) {
    if (lpdwHandle) *lpdwHandle = 0;
    return 0;
}
BOOL WINAPI GetFileVersionInfoA(LPCSTR /*lptstrFilename*/, DWORD /*dwHandle*/, DWORD /*dwLen*/, LPVOID /*lpData*/) {
    return FALSE;
}
BOOL WINAPI VerQueryValueA(LPCVOID /*pBlock*/, LPCSTR /*lpSubBlock*/, LPVOID* lplpBuffer, PUINT puLen) {
    if (lplpBuffer) *lplpBuffer = nullptr;
    if (puLen) *puLen = 0;
    return FALSE;
}

HFONT WINAPI CreateFontA(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, LPCSTR) {
    return reinterpret_cast<HFONT>(static_cast<std::uintptr_t>(1));
}
COLORREF WINAPI SetTextColor(HDC, COLORREF color) { return color; }
int WINAPI SetBkMode(HDC, int mode) { return mode; }
HWND WINAPI GetParent(HWND) { return nullptr; }
int WINAPI LoadStringA(HINSTANCE, UINT, LPSTR lpBuffer, int cchBufferMax) {
    if (lpBuffer && cchBufferMax > 0) lpBuffer[0] = '\0';
    return 0;
}

int WINAPI GetKeyNameTextA(LONG, LPSTR lpString, int cchSize) {
    if (lpString && cchSize > 0) lpString[0] = '\0';
    return 0;
}
DWORD WINAPI SetClassLongA(HWND, int, LONG) { return 0; }
COLORREF WINAPI SetBkColor(HDC, COLORREF color) { return color; }
BOOL WINAPI GetTextExtentPoint32A(HDC, LPCSTR lpString, int c, LPSIZE psizl) {
    if (psizl) {
        psizl->cx = (lpString && c > 0) ? (c * 8) : 0;
        psizl->cy = 16;
    }
    return TRUE;
}
BOOL WINAPI PatBlt(HDC, int, int, int, int, DWORD) { return TRUE; }
int WINAPI GetThreadPriority(HANDLE) { return THREAD_PRIORITY_NORMAL; }
BOOL WINAPI GetCommConfig(HANDLE, LPCOMMCONFIG, LPDWORD) { return FALSE; }
BOOL WINAPI SetCommMask(HANDLE, DWORD) { return FALSE; }
BOOL WINAPI GetCommProperties(HANDLE, LPCOMMPROP) { return FALSE; }
int WINAPI DrawTextA(HDC, LPCSTR, int, LPRECT, UINT) { return 0; }
BOOL WINAPI SetCommConfig(HANDLE, LPCOMMCONFIG, DWORD) { return FALSE; }
DWORD WINAPI FormatMessageA(DWORD, LPCVOID, DWORD, DWORD, LPSTR lpBuffer, DWORD nSize, std::va_list*) {
    if (lpBuffer && nSize > 0) lpBuffer[0] = '\0';
    return 0;
}
HLOCAL WINAPI LocalFree(HLOCAL hMem) {
    std::free(hMem);
    return nullptr;
}
LONG WINAPI lineInitialize(HLINEAPP* lphLineApp, HINSTANCE, LINECALLBACK, LPCSTR, LPDWORD lpdwNumDevs) {
    if (lphLineApp) *lphLineApp = 0;
    if (lpdwNumDevs) *lpdwNumDevs = 0;
    return LINEERR_OPERATIONUNAVAIL;
}

BOOL WINAPI SetWindowTextA(HWND, LPCSTR) { return TRUE; }
HMENU WINAPI GetSystemMenu(HWND, BOOL) { return nullptr; }
BOOL WINAPI EnableMenuItem(HMENU, UINT, UINT) { return FALSE; }
HICON WINAPI LoadIconA(HINSTANCE, LPCSTR) { return reinterpret_cast<HICON>(static_cast<std::uintptr_t>(1)); }
DWORD WINAPI GetClassLongA(HWND, int) { return 0; }
BOOL WINAPI GetProcessAffinityMask(HANDLE, DWORD_PTR* pProc, DWORD_PTR* pSys) {
    if (pProc) *pProc = 1u;
    if (pSys) *pSys = 1u;
    return TRUE;
}
void WINAPI ExitThread(DWORD) { ::pthread_exit(nullptr); }
std::uintptr_t _beginthread(void (__cdecl* start_address)(void*), unsigned stack_size, void* arglist) {
    if (!start_address) return static_cast<std::uintptr_t>(-1);
    struct Trampoline { void (*fn)(void*); void* arg; };
    auto* t = new Trampoline{start_address, arglist};
    pthread_t thr{};
    pthread_attr_t attr;
    ::pthread_attr_init(&attr);
    if (stack_size >= 65536u) ::pthread_attr_setstacksize(&attr, stack_size);
    const int rc = ::pthread_create(&thr, &attr, [](void* p) -> void* {
        auto* tr = static_cast<Trampoline*>(p);
        auto fn = tr->fn;
        auto* a = tr->arg;
        delete tr;
        fn(a);
        return nullptr;
    }, t);
    ::pthread_attr_destroy(&attr);
    if (rc != 0) { delete t; return static_cast<std::uintptr_t>(-1); }
    ::pthread_detach(thr);
    return reinterpret_cast<std::uintptr_t>(thr);
}
MMRESULT WINAPI timeGetDevCaps(LPTIMECAPS ptc, UINT cbtc) {
    if (ptc && cbtc >= sizeof(TIMECAPS)) { ptc->wPeriodMin = 1; ptc->wPeriodMax = 1000000; }
    return MMSYSERR_NOERROR;
}
MMRESULT WINAPI timeBeginPeriod(UINT) { return MMSYSERR_NOERROR; }
MMRESULT WINAPI timeEndPeriod(UINT) { return MMSYSERR_NOERROR; }
UINT WINAPI joyGetNumDevs() { return 0; }
MMRESULT WINAPI joyGetPos(UINT, LPJOYINFO) { return MMSYSERR_ERROR; }

LONG WINAPI lineShutdown(HLINEAPP) { return 0; }
LONG WINAPI lineOpenA(HLINEAPP, DWORD, LPHLINE, DWORD, DWORD, DWORD_PTR, DWORD, DWORD, LPLINECALLPARAMS const) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineClose(HLINE) { return 0; }
LONG WINAPI lineDeallocateCall(HCALL) { return 0; }
LONG WINAPI lineAnswer(HCALL, LPCSTR, DWORD) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineDrop(HCALL, LPCSTR, DWORD) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineGetCallStatus(HCALL, LPLINECALLSTATUS) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineGetCallInfoA(HCALL, LPLINECALLINFO) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineSetCallParams(HCALL, DWORD, DWORD, DWORD, LPLINEDIALPARAMS const) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineNegotiateAPIVersion(HLINEAPP, DWORD, DWORD, DWORD, LPDWORD, LPLINEEXTENSIONID) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineGetDevCapsA(HLINEAPP, DWORD, DWORD, DWORD, LPLINEDEVCAPS) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineMakeCallA(HLINE, LPHCALL, LPCSTR, DWORD, LPLINECALLPARAMS const) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineGetIDA(HLINE, DWORD, HCALL, DWORD, LPVARSTRING, LPCSTR) { return LINEERR_OPERATIONUNAVAIL; }
LONG WINAPI lineGetAddressStatusA(HLINE, DWORD, LPLINEADDRESSSTATUS) { return LINEERR_OPERATIONUNAVAIL; }

BOOL WINAPI GetCommMask(HANDLE, LPDWORD lpEvtMask) {
    if (lpEvtMask) *lpEvtMask = 0;
    return FALSE;
}
BOOL WINAPI DestroyCursor(HCURSOR) { return TRUE; }
DWORD_PTR WINAPI SetThreadAffinityMask(HANDLE, DWORD_PTR mask) { return mask ? mask : 1u; }
void WINAPI GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime) {
    SYSTEMTIME st{};
    GetSystemTime(&st);
    SystemTimeToFileTime(&st, lpSystemTimeAsFileTime);
}
BOOL WINAPI IsBadCodePtr(FARPROC lpfn) { return lpfn == nullptr ? TRUE : FALSE; }
BOOL WINAPI IsBadReadPtr(const VOID* lp, UINT_PTR ucb) { return (ucb > 0 && lp == nullptr) ? TRUE : FALSE; }
BOOL WINAPI IsBadWritePtr(LPVOID lp, UINT_PTR ucb) { return (ucb > 0 && lp == nullptr) ? TRUE : FALSE; }
BOOL WINAPI DeleteMenu(HMENU, UINT, UINT) { return TRUE; }
BOOL WINAPI DestroyIcon(HICON) { return TRUE; }
int WINAPIV wsprintfA(LPSTR lpOut, LPCSTR lpFmt, ...) {
    if (!lpOut || !lpFmt) return 0;
    std::va_list args;
    va_start(args, lpFmt);
    const int n = std::vsprintf(lpOut, lpFmt, args);
    va_end(args);
    return n;
}
HWND WINAPI SetFocus(HWND hWnd) { return hWnd; }
DWORD WINAPI WaitForSingleObjectEx(HANDLE hHandle, DWORD dwMilliseconds, BOOL) {
    return WaitForSingleObject(hHandle, dwMilliseconds);
}
LPSTR WINAPI lstrcpynA(LPSTR lpString1, LPCSTR lpString2, int iMaxLength) {
    if (!lpString1 || iMaxLength <= 0) return lpString1;
    if (!lpString2) { lpString1[0] = '\0'; return lpString1; }
    std::strncpy(lpString1, lpString2, static_cast<std::size_t>(iMaxLength - 1));
    lpString1[iMaxLength - 1] = '\0';
    return lpString1;
}
DWORD WINAPI GetTimeZoneInformation(LPTIME_ZONE_INFORMATION lpTimeZoneInformation) {
    if (!lpTimeZoneInformation) return TIME_ZONE_ID_INVALID;
    std::memset(lpTimeZoneInformation, 0, sizeof(*lpTimeZoneInformation));
    std::time_t now = std::time(nullptr);
    std::tm lt{};
    ::localtime_r(&now, &lt);
#if defined(__APPLE__) || defined(__linux__) || defined(__unix__)
    lpTimeZoneInformation->Bias = static_cast<LONG>(-lt.tm_gmtoff / 60);
#endif
    return lt.tm_isdst > 0 ? TIME_ZONE_ID_DAYLIGHT : TIME_ZONE_ID_STANDARD;
}

// ---------------------------------------------------------------------------
// Portable no-op stubs for proprietary Bink Video (binkw32.dll) & MSVC RTTI
// ---------------------------------------------------------------------------
extern "C" {
void*        BinkOpen(const char*, std::uint32_t) { return nullptr; }
void         BinkClose(void*) {}
std::int32_t BinkWait(void*) { return 0; }
std::int32_t BinkDoFrame(void*) { return 0; }
void         BinkNextFrame(void*) {}
std::int32_t BinkPause(void*, std::int32_t) { return 0; }
std::int32_t BinkCopyToBuffer(void*, void*, std::int32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }
std::uint32_t BinkGetRects(void*, std::uint32_t) { return 0; }
void*        BinkOpenDirectSound(std::uintptr_t) { return nullptr; }
std::int32_t BinkSetSoundSystem(void*, std::uintptr_t) { return 0; }
void*        BinkBufferOpen(HWND, std::uint32_t, std::uint32_t, std::uint32_t) { return nullptr; }
void         BinkBufferClose(void*) {}
std::int32_t BinkBufferLock(void*) { return 0; }
std::int32_t BinkBufferUnlock(void*) { return 0; }
void         BinkBufferBlit(void*, const void*, std::uint32_t) {}
std::int32_t BinkBufferSetOffset(void*, std::int32_t, std::int32_t) { return 0; }
void         BinkBufferCheckWinPos(void*, std::int32_t*, std::int32_t*) {}
void*        __RTDynamicCast(void* inptr, long, void*, void*, int) { return inptr; }
void         XYdprintf(const char*, ...) {}
void         clrDebugWin() {}
void*        mgetDebugMemory() { return nullptr; }
#undef GetEnvironmentStrings
LPSTR WINAPI GetEnvironmentStrings() { return GetEnvironmentStringsA(); }
HRESULT WINAPI DirectInputCreateA(HINSTANCE, DWORD, void** ppDI, void*) {
    if (ppDI) *ppDI = nullptr;
    return E_FAIL;
}
}

#endif // !_WIN32
