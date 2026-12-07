#pragma once

#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#if defined(_WIN32)
#define NR_PLATFORM_WINDOWS 1
#define NR_PLATFORM_POSIX 0
#define NR_PLATFORM_MACOS 0
#define NR_PLATFORM_LINUX 0
#define NR_SHARED_LIB_PREFIX ""
#define NR_SHARED_LIB_EXT ".dll"
#define NR_PATH_SEP '\\'
#elif defined(__APPLE__)
#define NR_PLATFORM_WINDOWS 0
#define NR_PLATFORM_POSIX 1
#define NR_PLATFORM_MACOS 1
#define NR_PLATFORM_LINUX 0
#define NR_SHARED_LIB_PREFIX "lib"
#define NR_SHARED_LIB_EXT ".dylib"
#define NR_PATH_SEP '/'
#else
#define NR_PLATFORM_WINDOWS 0
#define NR_PLATFORM_POSIX 1
#define NR_PLATFORM_MACOS 0
#define NR_PLATFORM_LINUX 1
#define NR_SHARED_LIB_PREFIX "lib"
#define NR_SHARED_LIB_EXT ".so"
#define NR_PATH_SEP '/'
#endif

#if NR_PLATFORM_WINDOWS
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#if !defined(NR_PLATFORM_NO_SOCKETS) && !defined(_WINDOWS_)
#include <winsock2.h>
#include <ws2tcpip.h>
#endif
#include <windows.h>
#else
#include <cerrno>
#include <ctime>
#include <dlfcn.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>
#include <sys/stat.h>
#include <unistd.h>
#if !defined(NR_PLATFORM_NO_SOCKETS)
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#endif
#if NR_PLATFORM_MACOS
#include <mach-o/dyld.h>
#endif
#endif

namespace nr::platform {

// -----------------------------------------------------------------------------
// Dynamic Library Loading (dlopen/dlsym on POSIX, LoadLibrary/GetProcAddress on Windows)
// -----------------------------------------------------------------------------

#if NR_PLATFORM_WINDOWS
using LibraryHandle = HMODULE;
#else
using LibraryHandle = void*;
#endif

inline std::string format_shared_library_name(const std::string& stem) {
    return std::string(NR_SHARED_LIB_PREFIX) + stem + NR_SHARED_LIB_EXT;
}

inline LibraryHandle open_library(const char* path) {
    if (!path || path[0] == '\0') {
        return nullptr;
    }
#if NR_PLATFORM_WINDOWS
    return ::LoadLibraryA(path);
#else
    return ::dlopen(path, RTLD_NOW | RTLD_LOCAL);
#endif
}

inline void close_library(LibraryHandle handle) {
    if (!handle) {
        return;
    }
#if NR_PLATFORM_WINDOWS
    ::FreeLibrary(handle);
#else
    ::dlclose(handle);
#endif
}

inline void* get_symbol(LibraryHandle handle, const char* symbol_name) {
    if (!handle || !symbol_name || symbol_name[0] == '\0') {
        return nullptr;
    }
#if NR_PLATFORM_WINDOWS
    return reinterpret_cast<void*>(::GetProcAddress(handle, symbol_name));
#else
    return ::dlsym(handle, symbol_name);
#endif
}

template <typename FnPtr>
inline FnPtr get_symbol_as(LibraryHandle handle, const char* symbol_name) {
    return reinterpret_cast<FnPtr>(get_symbol(handle, symbol_name));
}

inline std::string last_library_error() {
#if NR_PLATFORM_WINDOWS
    const DWORD err = ::GetLastError();
    if (err == 0) {
        return {};
    }
    char buf[256] = {};
    const DWORD len = ::FormatMessageA(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr,
        err,
        0,
        buf,
        static_cast<DWORD>(sizeof(buf) - 1),
        nullptr);
    std::string msg(buf, static_cast<std::size_t>(len));
    while (!msg.empty() && (msg.back() == '\r' || msg.back() == '\n')) {
        msg.pop_back();
    }
    return msg;
#else
    const char* err = ::dlerror();
    return err ? std::string(err) : std::string{};
#endif
}

class DynamicLibrary {
public:
    DynamicLibrary() = default;
    explicit DynamicLibrary(const char* path) : handle_(open_library(path)) {}
    explicit DynamicLibrary(const std::string& path) : handle_(open_library(path.c_str())) {}

    ~DynamicLibrary() { reset(); }

    DynamicLibrary(const DynamicLibrary&) = delete;
    DynamicLibrary& operator=(const DynamicLibrary&) = delete;

    DynamicLibrary(DynamicLibrary&& other) noexcept : handle_(other.handle_) {
        other.handle_ = nullptr;
    }

    DynamicLibrary& operator=(DynamicLibrary&& other) noexcept {
        if (this != &other) {
            reset();
            handle_ = other.handle_;
            other.handle_ = nullptr;
        }
        return *this;
    }

    bool open(const char* path) {
        reset();
        handle_ = open_library(path);
        return handle_ != nullptr;
    }

    bool open(const std::string& path) { return open(path.c_str()); }

    void reset() {
        if (handle_) {
            close_library(handle_);
            handle_ = nullptr;
        }
    }

    bool is_open() const noexcept { return handle_ != nullptr; }
    explicit operator bool() const noexcept { return is_open(); }
    LibraryHandle native_handle() const noexcept { return handle_; }

    void* symbol(const char* name) const { return get_symbol(handle_, name); }

    template <typename FnPtr>
    FnPtr symbol_as(const char* name) const {
        return get_symbol_as<FnPtr>(handle_, name);
    }

private:
    LibraryHandle handle_ = nullptr;
};

// -----------------------------------------------------------------------------
// Monotonic High-Resolution Timer & Sleep
// -----------------------------------------------------------------------------

inline std::uint64_t monotonic_ns() {
#if NR_PLATFORM_WINDOWS
    static LARGE_INTEGER freq = []() {
        LARGE_INTEGER f{};
        ::QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER now{};
    ::QueryPerformanceCounter(&now);
    if (freq.QuadPart <= 0) {
        return 0;
    }
    const std::uint64_t sec = static_cast<std::uint64_t>(now.QuadPart / freq.QuadPart);
    const std::uint64_t rem = static_cast<std::uint64_t>(now.QuadPart % freq.QuadPart);
    return sec * 1000000000ULL + (rem * 1000000000ULL) / static_cast<std::uint64_t>(freq.QuadPart);
#else
    struct timespec ts {};
    if (::clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return static_cast<std::uint64_t>(ts.tv_sec) * 1000000000ULL +
               static_cast<std::uint64_t>(ts.tv_nsec);
    }
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    return static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(now).count());
#endif
}

inline std::uint64_t monotonic_ms() {
    return monotonic_ns() / 1000000ULL;
}

inline double monotonic_seconds() {
    return static_cast<double>(monotonic_ns()) * 1e-9;
}

inline void sleep_ms(std::uint32_t milliseconds) {
#if NR_PLATFORM_WINDOWS
    ::Sleep(milliseconds);
#else
    struct timespec req {};
    req.tv_sec = static_cast<time_t>(milliseconds / 1000U);
    req.tv_nsec = static_cast<long>((milliseconds % 1000U) * 1000000UL);
    while (::nanosleep(&req, &req) == -1 && errno == EINTR) {
    }
#endif
}

inline void sleep_us(std::uint64_t microseconds) {
#if NR_PLATFORM_WINDOWS
    if (microseconds >= 1000ULL) {
        ::Sleep(static_cast<DWORD>(microseconds / 1000ULL));
    } else if (microseconds > 0) {
        std::this_thread::sleep_for(std::chrono::microseconds(microseconds));
    }
#else
    struct timespec req {};
    req.tv_sec = static_cast<time_t>(microseconds / 1000000ULL);
    req.tv_nsec = static_cast<long>((microseconds % 1000000ULL) * 1000ULL);
    while (::nanosleep(&req, &req) == -1 && errno == EINTR) {
    }
#endif
}

// -----------------------------------------------------------------------------
// Paths & Filesystem Helpers
// -----------------------------------------------------------------------------

inline bool is_path_separator(char c) noexcept {
    return c == '/' || c == '\\';
}

inline std::string join_path(const std::string& a, const std::string& b) {
    if (a.empty()) {
        return b;
    }
    if (b.empty()) {
        return a;
    }
    std::string result = a;
    if (!is_path_separator(result.back()) && !is_path_separator(b.front())) {
        result.push_back(NR_PATH_SEP);
    }
    result += b;
    return result;
}

inline std::string dirname_of(const std::string& path) {
    const std::size_t pos = path.find_last_of("/\\");
    if (pos == std::string::npos) {
        return {};
    }
    return path.substr(0, pos);
}

inline std::string get_current_directory() {
#if NR_PLATFORM_WINDOWS
    const DWORD needed = ::GetCurrentDirectoryA(0, nullptr);
    if (needed == 0) {
        return {};
    }
    std::string buf(static_cast<std::size_t>(needed), '\0');
    const DWORD written = ::GetCurrentDirectoryA(needed, &buf[0]);
    if (written == 0 || written >= needed) {
        return {};
    }
    buf.resize(static_cast<std::size_t>(written));
    return buf;
#else
    char buf[PATH_MAX] = {};
    if (::getcwd(buf, sizeof(buf)) != nullptr) {
        return std::string(buf);
    }
    return {};
#endif
}

inline std::string get_executable_path() {
#if NR_PLATFORM_WINDOWS
    std::vector<char> buf(MAX_PATH, '\0');
    for (;;) {
        const DWORD len = ::GetModuleFileNameA(nullptr, buf.data(), static_cast<DWORD>(buf.size()));
        if (len == 0) {
            return {};
        }
        if (len < buf.size() - 1) {
            return std::string(buf.data(), static_cast<std::size_t>(len));
        }
        buf.resize(buf.size() * 2);
    }
#elif NR_PLATFORM_MACOS
    uint32_t size = 0;
    ::_NSGetExecutablePath(nullptr, &size);
    if (size == 0) {
        return {};
    }
    std::vector<char> buf(size + 1, '\0');
    if (::_NSGetExecutablePath(buf.data(), &size) != 0) {
        return {};
    }
    char resolved[PATH_MAX] = {};
    if (::realpath(buf.data(), resolved) != nullptr) {
        return std::string(resolved);
    }
    return std::string(buf.data());
#else
    char buf[PATH_MAX] = {};
    const ssize_t len = ::readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (len <= 0) {
        return {};
    }
    buf[len] = '\0';
    return std::string(buf, static_cast<std::size_t>(len));
#endif
}

inline std::string get_executable_directory() {
    return dirname_of(get_executable_path());
}

inline bool file_exists(const std::string& path) {
    if (path.empty()) {
        return false;
    }
#if NR_PLATFORM_WINDOWS
    const DWORD attrs = ::GetFileAttributesA(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
#else
    struct stat st {};
    return ::stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode);
#endif
}

inline bool directory_exists(const std::string& path) {
    if (path.empty()) {
        return false;
    }
#if NR_PLATFORM_WINDOWS
    const DWORD attrs = ::GetFileAttributesA(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
#else
    struct stat st {};
    return ::stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

// -----------------------------------------------------------------------------
// Threads, Mutexes, Condition Variables
// -----------------------------------------------------------------------------

using Thread = std::thread;
using Mutex = std::mutex;
using RecursiveMutex = std::recursive_mutex;
using ConditionVariable = std::condition_variable;
using LockGuard = std::lock_guard<std::mutex>;
using UniqueLock = std::unique_lock<std::mutex>;

inline std::uint64_t current_thread_id() {
#if NR_PLATFORM_WINDOWS
    return static_cast<std::uint64_t>(::GetCurrentThreadId());
#elif NR_PLATFORM_MACOS
    uint64_t tid = 0;
    ::pthread_threadid_np(nullptr, &tid);
    return static_cast<std::uint64_t>(tid);
#else
    return static_cast<std::uint64_t>(::pthread_self());
#endif
}

// -----------------------------------------------------------------------------
// Portable Socket Wrappers (WinSock2 / POSIX BSD Sockets)
// -----------------------------------------------------------------------------

#if !defined(NR_PLATFORM_NO_SOCKETS) && (!NR_PLATFORM_WINDOWS || defined(_WINSOCK2API_))

#if NR_PLATFORM_WINDOWS
using SocketHandle = SOCKET;
constexpr SocketHandle kInvalidSocket = INVALID_SOCKET;
#else
using SocketHandle = int;
constexpr SocketHandle kInvalidSocket = -1;
#endif

inline bool sockets_init() {
#if NR_PLATFORM_WINDOWS
    WSADATA wsa{};
    return ::WSAStartup(MAKEWORD(2, 2), &wsa) == 0;
#else
    return true;
#endif
}

inline void sockets_shutdown() {
#if NR_PLATFORM_WINDOWS
    ::WSACleanup();
#endif
}

inline SocketHandle socket_open(int domain, int type, int protocol = 0) {
    return ::socket(domain, type, protocol);
}

inline void socket_close(SocketHandle sock) {
    if (sock == kInvalidSocket) {
        return;
    }
#if NR_PLATFORM_WINDOWS
    ::closesocket(sock);
#else
    ::close(sock);
#endif
}

inline bool socket_set_nonblocking(SocketHandle sock, bool nonblocking) {
    if (sock == kInvalidSocket) {
        return false;
    }
#if NR_PLATFORM_WINDOWS
    u_long mode = nonblocking ? 1UL : 0UL;
    return ::ioctlsocket(sock, FIONBIO, &mode) == 0;
#else
    const int flags = ::fcntl(sock, F_GETFL, 0);
    if (flags < 0) {
        return false;
    }
    const int next = nonblocking ? (flags | O_NONBLOCK) : (flags & ~O_NONBLOCK);
    return ::fcntl(sock, F_SETFL, next) == 0;
#endif
}

inline int socket_last_error() {
#if NR_PLATFORM_WINDOWS
    return ::WSAGetLastError();
#else
    return errno;
#endif
}

inline bool socket_would_block(int err) {
#if NR_PLATFORM_WINDOWS
    return err == WSAEWOULDBLOCK;
#else
    return err == EWOULDBLOCK || err == EAGAIN;
#endif
}

class ScopedSocket {
public:
    ScopedSocket() = default;
    explicit ScopedSocket(SocketHandle handle) noexcept : handle_(handle) {}
    ~ScopedSocket() { reset(); }

    ScopedSocket(const ScopedSocket&) = delete;
    ScopedSocket& operator=(const ScopedSocket&) = delete;

    ScopedSocket(ScopedSocket&& other) noexcept : handle_(other.handle_) {
        other.handle_ = kInvalidSocket;
    }

    ScopedSocket& operator=(ScopedSocket&& other) noexcept {
        if (this != &other) {
            reset();
            handle_ = other.handle_;
            other.handle_ = kInvalidSocket;
        }
        return *this;
    }

    void reset(SocketHandle next = kInvalidSocket) {
        if (handle_ != kInvalidSocket) {
            socket_close(handle_);
        }
        handle_ = next;
    }

    SocketHandle release() noexcept {
        const SocketHandle out = handle_;
        handle_ = kInvalidSocket;
        return out;
    }

    bool valid() const noexcept { return handle_ != kInvalidSocket; }
    explicit operator bool() const noexcept { return valid(); }
    SocketHandle get() const noexcept { return handle_; }

private:
    SocketHandle handle_ = kInvalidSocket;
};

#endif // !NR_PLATFORM_NO_SOCKETS

} // namespace nr::platform
