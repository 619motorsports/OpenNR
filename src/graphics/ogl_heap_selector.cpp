#include "../platform/msvc_alias.h"
#include "ogl_heap_producers.h"
#include "ogl_heap_realloc.h"
#include "ogl_heap_size.h"
#include "ogl_heap_runtime.h"
#include <intrin.h>
#include "ogl_texture_runtime.h"
#include "ogl_heap_selector.h"

namespace nr::graphics {

NR_ASSERT_LAYOUT_32((sizeof(OSVERSIONINFOA) == 0x94), "");

const char ogl_global_heap_prefix_10067670[23] = "__GLOBAL_HEAP_SELECTED";
const char ogl_heap_environment_10067688[21] = "__MSVCRT_HEAP_SELECT";

// rend_ogl.dll 1005F2DB..1005F422, 328 bytes. These four fields account for the native scratch frame.
int __cdecl select_ogl_heap_mode_1005f2db() {
    struct Scratch {
        char environment[0x1090];
        char module[0x104];
        OSVERSIONINFOA version;
        std::uint32_t linker;
    } scratch;
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, module) == 0x1090), "");
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, version) == 0x1194), "");
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, linker) == 0x1228), "");
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 0x122C), "");
    auto* version = static_cast<volatile OSVERSIONINFOA*>(&scratch.version);
    version->dwOSVersionInfoSize = 0x94;
#pragma warning(suppress: 4996)
    if (GetVersionExA(&scratch.version) != 0 && version->dwPlatformId == 2
        && version->dwMajorVersion >= 5u) return 1;
    if (GetEnvironmentVariableA(ogl_heap_environment_10067688, scratch.environment, 0x1090) != 0) {
        auto* cursor = reinterpret_cast<volatile std::int8_t*>(scratch.environment);
        if (*cursor != 0) {
            do {
                const auto byte = *cursor;
                if (byte >= 0x61 && byte <= 0x7A) *cursor = static_cast<std::int8_t>(byte - 0x20);
                ++cursor;
            } while (*cursor != 0);
        }
        const char* selected;
        if (compare_ogl_selector_prefix_10059db0(ogl_global_heap_prefix_10067670, scratch.environment, 0x16) == 0) {
            selected = scratch.environment;
        } else {
            GetModuleFileNameA(nullptr, scratch.module, 0x104);
            cursor = reinterpret_cast<volatile std::int8_t*>(scratch.module);
            if (*cursor != 0) {
                do {
                    const auto byte = *cursor;
                    if (byte >= 0x61 && byte <= 0x7A) *cursor = static_cast<std::int8_t>(byte - 0x20);
                    ++cursor;
                } while (*cursor != 0);
            }
            selected = find_ogl_substring_10059d00(scratch.environment, scratch.module);
        }
        if (selected) {
            const auto comma = find_ogl_character_1005c640(selected, 0x2C);
            if (comma) {
                auto* number = const_cast<char*>(comma) + 1;
                cursor = reinterpret_cast<volatile std::int8_t*>(number);
                if (*cursor != 0) {
                    do {
                        if (*cursor == 0x3B) *cursor = 0;
                        else ++cursor;
                    } while (*cursor != 0);
                }
                const auto mode = parse_ogl_heap_integer_10062f8f(number, nullptr, 10);
                if (mode == 2 || mode == 3 || mode == 1) return mode;
            }
        }
    }
    read_ogl_linker_version_1005f2ae(&scratch.linker);
    return *reinterpret_cast<const volatile std::uint8_t*>(&scratch.linker) < 6u ? 2 : 3;
}

}

