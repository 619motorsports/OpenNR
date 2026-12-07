#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::graphics {

// The original startup local contains eleven DWORDs, including native handles.
struct StartupDib {
    const void* methods;
    void* window;
    void* memory_dc;
    std::int32_t bytes;
    void* pixels;
    void* previous_bitmap;
    void* bitmap;
    std::int32_t width;
    std::int32_t height;
    std::int32_t depth;
    std::int32_t stride;
};
NR_ASSERT_LAYOUT_32((sizeof(StartupDib) == 44), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupDib, pixels) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupDib, stride) == 0x28), "");

// Private ABI: ECX supplies the object. EDX is unused; four stack arguments use RET 16.
std::int32_t __fastcall create_startup_dib_005d77e0(StartupDib*, void*,
    void* window, std::int32_t width, std::int32_t height, std::int32_t depth);
void __fastcall present_startup_dib_005d7750(StartupDib*, void*,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height);
void __fastcall clear_startup_dib_005d7950(StartupDib*, void*);

}
