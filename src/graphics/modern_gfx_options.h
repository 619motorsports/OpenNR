#pragma once

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <cstdio>
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#endif

#include <cstddef>
#include <cstring>

namespace nr::graphics {

struct ModernGfxOptions {
    bool enableXeGTAO = true;
    bool enableRealtimeReflections = true;
    bool enableVolumetricSmoke = true;
    bool enableSmaaT2x = true;
};

namespace modern_gfx_detail {

#ifdef _WIN32

inline bool file_exists_a(const char* path) {
    if (!path || path[0] == '\0') return false;
    const DWORD attrs = GetFileAttributesA(path);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

inline bool resolve_app_ini_path(char* out, std::size_t cap) {
    if (!out || cap < 16) return false;
    out[0] = '\0';

    // 1. Check current working directory first (matching NR2003 / config.exe).
    char cwd[MAX_PATH] = {};
    const DWORD cwd_len = GetCurrentDirectoryA(MAX_PATH, cwd);
    if (cwd_len > 0 && cwd_len < MAX_PATH - 10) {
        std::size_t pos = static_cast<std::size_t>(cwd_len);
        if (pos + 9 < cap) {
            std::memcpy(out, cwd, pos);
            if (out[pos - 1] != '\\' && out[pos - 1] != '/') {
                out[pos++] = '\\';
            }
            constexpr char kIniName[] = "app.ini";
            if (pos + sizeof(kIniName) <= cap) {
                std::memcpy(out + pos, kIniName, sizeof(kIniName));
                if (file_exists_a(out)) return true;
            }
        }
    }

    // 2. Fallback to the executable's directory.
    char exe[MAX_PATH] = {};
    const DWORD exe_len = GetModuleFileNameA(nullptr, exe, MAX_PATH);
    if (exe_len > 0 && exe_len < MAX_PATH) {
        const char* last_slash = nullptr;
        for (DWORD i = 0; i < exe_len; ++i) {
            if (exe[i] == '\\' || exe[i] == '/') last_slash = exe + i;
        }
        if (last_slash != nullptr) {
            const std::size_t dir_len = static_cast<std::size_t>(last_slash - exe + 1);
            constexpr char kIniName[] = "app.ini";
            if (dir_len + sizeof(kIniName) <= cap) {
                std::memcpy(out, exe, dir_len);
                std::memcpy(out + dir_len, kIniName, sizeof(kIniName));
                if (file_exists_a(out)) return true;
            }
        }
    }

    out[0] = '\0';
    return false;
}

#else // !_WIN32

constexpr std::size_t kPortableMaxPath = 1024u;

inline bool file_exists_a(const char* path) {
    if (!path || path[0] == '\0') return false;
    struct stat st{};
    return ::stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

inline char ascii_lower(char c) {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

inline bool iequals_n(const char* a, std::size_t aLen, const char* b) {
    const std::size_t bLen = std::strlen(b);
    if (aLen != bLen) return false;
    for (std::size_t i = 0; i < aLen; ++i) {
        if (ascii_lower(a[i]) != ascii_lower(b[i])) return false;
    }
    return true;
}

inline bool resolve_app_ini_path(char* out, std::size_t cap) {
    if (!out || cap < 16) return false;
    out[0] = '\0';

    constexpr char kIniName[] = "app.ini";

    // 1. Check current working directory first.
    char cwd[kPortableMaxPath] = {};
    if (::getcwd(cwd, sizeof(cwd) - 10) != nullptr) {
        std::size_t pos = std::strlen(cwd);
        if (pos > 0 && pos + 9 < cap) {
            std::memcpy(out, cwd, pos);
            if (out[pos - 1] != '/') {
                out[pos++] = '/';
            }
            if (pos + sizeof(kIniName) <= cap) {
                std::memcpy(out + pos, kIniName, sizeof(kIniName));
                if (file_exists_a(out)) return true;
            }
        }
    }

    // 2. Fallback to the executable's directory.
    char exe[kPortableMaxPath] = {};
    std::size_t exe_len = 0;
#ifdef __APPLE__
    std::uint32_t sz = static_cast<std::uint32_t>(sizeof(exe));
    if (::_NSGetExecutablePath(exe, &sz) == 0) {
        exe[sizeof(exe) - 1] = '\0';
        exe_len = std::strlen(exe);
    }
#else
    const ssize_t n = ::readlink("/proc/self/exe", exe, sizeof(exe) - 1);
    if (n > 0) {
        exe[n] = '\0';
        exe_len = static_cast<std::size_t>(n);
    }
#endif
    if (exe_len > 0) {
        const char* last_slash = nullptr;
        for (std::size_t i = 0; i < exe_len; ++i) {
            if (exe[i] == '/') last_slash = exe + i;
        }
        if (last_slash != nullptr) {
            const std::size_t dir_len = static_cast<std::size_t>(last_slash - exe + 1);
            if (dir_len + sizeof(kIniName) <= cap) {
                std::memcpy(out, exe, dir_len);
                std::memcpy(out + dir_len, kIniName, sizeof(kIniName));
                if (file_exists_a(out)) return true;
            }
        }
    }

    out[0] = '\0';
    return false;
}

inline int read_ini_int_posix(const char* section, const char* key, int defaultVal, const char* path) {
    if (!section || !key || !path || path[0] == '\0') return defaultVal;
    std::FILE* fp = std::fopen(path, "r");
    if (!fp) return defaultVal;

    bool inSection = false;
    int result = defaultVal;
    char line[512];
    while (std::fgets(line, sizeof(line), fp) != nullptr) {
        const char* p = line;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0' || *p == '\r' || *p == '\n' || *p == ';' || *p == '#') continue;

        if (*p == '[') {
            ++p;
            const char* end = std::strchr(p, ']');
            if (!end) continue;
            while (p < end && (*p == ' ' || *p == '\t')) ++p;
            while (end > p && (end[-1] == ' ' || end[-1] == '\t')) --end;
            inSection = iequals_n(p, static_cast<std::size_t>(end - p), section);
            continue;
        }

        if (!inSection) continue;
        const char* eq = std::strchr(p, '=');
        if (!eq) continue;

        const char* kEnd = eq;
        while (kEnd > p && (kEnd[-1] == ' ' || kEnd[-1] == '\t')) --kEnd;
        if (!iequals_n(p, static_cast<std::size_t>(kEnd - p), key)) continue;

        const char* v = eq + 1;
        while (*v == ' ' || *v == '\t') ++v;
        char* endPtr = nullptr;
        const long parsed = std::strtol(v, &endPtr, 10);
        if (endPtr != v) {
            result = static_cast<int>(parsed);
        }
        break;
    }

    std::fclose(fp);
    return result;
}

#endif // _WIN32

} // namespace modern_gfx_detail

inline ModernGfxOptions load_modern_gfx_options() {
    ModernGfxOptions opts{};
#ifdef _WIN32
    char ini_path[MAX_PATH] = {};
    if (!modern_gfx_detail::resolve_app_ini_path(ini_path, sizeof(ini_path))) {
        return opts;
    }
    opts.enableXeGTAO =
        GetPrivateProfileIntA("Graphics", "enableXeGTAO", 1, ini_path) != 0;
    opts.enableRealtimeReflections =
        GetPrivateProfileIntA("Graphics", "enableRealtimeReflections", 1, ini_path) != 0;
    opts.enableVolumetricSmoke =
        GetPrivateProfileIntA("Graphics", "enableVolumetricSmoke", 1, ini_path) != 0;
    opts.enableSmaaT2x =
        GetPrivateProfileIntA("Graphics", "enableSmaaT2x", 1, ini_path) != 0;
#else
    char ini_path[modern_gfx_detail::kPortableMaxPath] = {};
    if (!modern_gfx_detail::resolve_app_ini_path(ini_path, sizeof(ini_path))) {
        return opts;
    }
    opts.enableXeGTAO =
        modern_gfx_detail::read_ini_int_posix("Graphics", "enableXeGTAO", 1, ini_path) != 0;
    opts.enableRealtimeReflections =
        modern_gfx_detail::read_ini_int_posix("Graphics", "enableRealtimeReflections", 1, ini_path) != 0;
    opts.enableVolumetricSmoke =
        modern_gfx_detail::read_ini_int_posix("Graphics", "enableVolumetricSmoke", 1, ini_path) != 0;
    opts.enableSmaaT2x =
        modern_gfx_detail::read_ini_int_posix("Graphics", "enableSmaaT2x", 1, ini_path) != 0;
#endif
    return opts;
}

inline const ModernGfxOptions& get_cached_modern_gfx_options(bool reload = false) {
    static bool initialized = false;
    static ModernGfxOptions cached{};
    if (!initialized || reload) {
        cached = load_modern_gfx_options();
        initialized = true;
    }
    return cached;
}

} // namespace nr::graphics
