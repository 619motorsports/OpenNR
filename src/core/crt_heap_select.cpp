#include "crt_heap_startup.h"
#include "crt_integer_parse.h"
#include "crt_strings.h"

namespace nr2003::core {

namespace {
void upper_ascii(char* text) {
    for (; *text; ++text) {
        if (*text >= 'a' && *text <= 'z') *text -= 'a' - 'A';
    }
}
}

// NR2003.exe 006D0DDD. Newer NT selects the Windows heap before reading overrides.
std::int32_t __cdecl crt_select_heap_006d0ddd() {
    OSVERSIONINFOA windows;
    windows.dwOSVersionInfoSize = sizeof(windows);
    #pragma warning(suppress : 4996)
    if (GetVersionExA(&windows) && windows.dwPlatformId == VER_PLATFORM_WIN32_NT && windows.dwMajorVersion >= 5)
        return 1;

    char overrides[0x1090];
    if (GetEnvironmentVariableA(crt_heap_select_name_00700008, overrides, sizeof(overrides))) {
        upper_ascii(overrides);
        const char* rule = overrides;
        if (compare_n_006c4fe0(crt_global_heap_name_006ffff0, overrides, 0x16) != 0) {
            char module[MAX_PATH];
            GetModuleFileNameA(nullptr, module, sizeof(module));
            upper_ascii(module);
            rule = find_string_006c5910(overrides, module);
        }
        if (rule) {
            if (auto* comma = find_character_006c6190(rule, ',')) {
                auto* value = const_cast<char*>(comma + 1);
                for (auto* end = value; *end; ++end) {
                    if (*end == ';') {
                        *end = '\0';
                        break;
                    }
                }
                const auto mode = crt_strtol_006c702b(value, nullptr, 10);
                if (mode >= 1 && mode <= 3) return mode;
            }
        }
    }

    std::uint32_t linker_version = 0;
    crt_module_linker_version_006d0db0(&linker_version);
    return (linker_version & 0xffu) < 6 ? 2 : 3;
}

}
