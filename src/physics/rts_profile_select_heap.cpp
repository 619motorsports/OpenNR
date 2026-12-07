#include "../platform/msvc_alias.h"
#include "rts_profile_heap_startup.h"
#include <cstddef>

namespace nr::physics {

#pragma optimize("", off)
// RTS 1001C5EA..1001C731, 328 bytes. Keep the adjacent private API buffers.
__declspec(noinline) std::int32_t __cdecl rts_profile_select_heap_1001c5ea() {
    using Word = std::uint32_t;
    struct Frame {
        char environment[0x1090];
        char module[0x104];
        OSVERSIONINFOA version;
        Word image_version;
    } frame;
    NR_ASSERT_LAYOUT_32((sizeof(Frame) == 0x122c), "");
    NR_ASSERT_LAYOUT_32((offsetof(Frame, module) == 0x1090), "");
    NR_ASSERT_LAYOUT_32((offsetof(Frame, version) == 0x1194), "");
    NR_ASSERT_LAYOUT_32((offsetof(Frame, image_version) == 0x1228), "");

    frame.version.dwOSVersionInfoSize = 0x94;
    const BOOL version_status = GetVersionExA(&frame.version);
    if (version_status != 0) {
        const Word platform = *reinterpret_cast<const volatile Word*>(&frame.version.dwPlatformId);
        if (platform == 2u) {
            const Word major = *reinterpret_cast<const volatile Word*>(&frame.version.dwMajorVersion);
            if (major >= 5u) return 1;
        }
    }

    const DWORD environment_status = GetEnvironmentVariableA(
        rts_profile_heap_selection_name_100256a8, frame.environment, 0x1090);
    if (environment_status != 0) {
        auto* cursor = reinterpret_cast<volatile std::uint8_t*>(frame.environment);
        if (*cursor != 0) {
            do {
                const auto value = static_cast<std::int8_t>(*cursor);
                if (value >= 0x61 && value <= 0x7a) {
                    *cursor = static_cast<std::uint8_t>(value - 0x20);
                }
                ++cursor;
            } while (*cursor != 0);
        }

        char* selection;
        const std::int32_t global = rts_strncmp(
            rts_profile_heap_global_selection_10025690, frame.environment, 0x16);
        if (global == 0) {
            selection = frame.environment;
        } else {
            GetModuleFileNameA(nullptr, frame.module, 0x104);
            cursor = reinterpret_cast<volatile std::uint8_t*>(frame.module);
            if (*cursor != 0) {
                do {
                    const auto value = static_cast<std::int8_t>(*cursor);
                    if (value >= 0x61 && value <= 0x7a) {
                        *cursor = static_cast<std::uint8_t>(value - 0x20);
                    }
                    ++cursor;
                } while (*cursor != 0);
            }
            selection = rts_strstr(frame.environment, frame.module);
        }
        if (selection != nullptr) {
            char* const comma = rts_strchr(selection, 0x2c);
            if (comma != nullptr) {
                char* const number = comma + 1;
                cursor = reinterpret_cast<volatile std::uint8_t*>(number);
                if (*cursor != 0) {
                    do {
                        if (*cursor == 0x3b) *cursor = 0;
                        else ++cursor;
                    } while (*cursor != 0);
                }
                const std::int32_t mode = rts_strtol(number, nullptr, 10);
                if (mode == 2 || mode == 3 || mode == 1) return mode;
            }
        }
    }

    frame.image_version = 0;
    rts_profile_heap_image_version_1001c5bd(&frame.image_version);
    const auto major = *reinterpret_cast<const volatile std::uint8_t*>(&frame.image_version);
    return major < 6u ? 2 : 3;
}
#pragma optimize("", on)

}
