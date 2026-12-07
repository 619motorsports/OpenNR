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
#include <mach-o/dyld.h>
#include <sys/sysctl.h>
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

void WINAPI InitializeCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return;
    }
    pthread_mutexattr_t attr;
    ::pthread_mutexattr_init(&attr);
    ::pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    ::pthread_mutex_init(&lpCriticalSection->mutex, &attr);
    ::pthread_mutexattr_destroy(&attr);
    lpCriticalSection->initialized = TRUE;
}

BOOL WINAPI InitializeCriticalSectionAndSpinCount(LPCRITICAL_SECTION lpCriticalSection, DWORD /*dwSpinCount*/) {
    InitializeCriticalSection(lpCriticalSection);
    return lpCriticalSection != nullptr ? TRUE : FALSE;
}

void WINAPI DeleteCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection || !lpCriticalSection->initialized) {
        return;
    }
    ::pthread_mutex_destroy(&lpCriticalSection->mutex);
    lpCriticalSection->initialized = FALSE;
}

void WINAPI EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return;
    }
    if (!lpCriticalSection->initialized) {
        InitializeCriticalSection(lpCriticalSection);
    }
    ::pthread_mutex_lock(&lpCriticalSection->mutex);
}

BOOL WINAPI TryEnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection) {
        return FALSE;
    }
    if (!lpCriticalSection->initialized) {
        InitializeCriticalSection(lpCriticalSection);
    }
    return ::pthread_mutex_trylock(&lpCriticalSection->mutex) == 0 ? TRUE : FALSE;
}

void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection) {
    if (!lpCriticalSection || !lpCriticalSection->initialized) {
        return;
    }
    ::pthread_mutex_unlock(&lpCriticalSection->mutex);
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

LPVOID WINAPI HeapReAlloc(HANDLE /*hHeap*/, DWORD dwFlags, LPVOID lpMem, SIZE_T dwBytes) {
    if (!lpMem) {
        return HeapAlloc(nullptr, dwFlags, dwBytes);
    }
    const SIZE_T sz = dwBytes == 0 ? 1u : dwBytes;
    return std::realloc(lpMem, sz);
}

BOOL WINAPI HeapFree(HANDLE /*hHeap*/, DWORD /*dwFlags*/, LPVOID lpMem) {
    std::free(lpMem);
    return TRUE;
}

SIZE_T WINAPI HeapSize(HANDLE /*hHeap*/, DWORD /*dwFlags*/, LPCVOID /*lpMem*/) {
    return 0;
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

LPSTR WINAPI GetCommandLineA() {
    static char empty_cmd[] = "";
    return empty_cmd;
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

#endif // !_WIN32
