#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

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

} // namespace modern_gfx_detail

inline ModernGfxOptions load_modern_gfx_options() {
    ModernGfxOptions opts{};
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
