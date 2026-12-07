#pragma once
#include "../platform/msvc_alias.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

struct RendservGdiSurface {
    const void* const* table;
    HWND window;
    HDC memory_dc;
    std::int32_t image_bytes;
    void* pixels;
    HGDIOBJ previous_bitmap;
    HBITMAP bitmap;
    int width;
    int height;
    int depth;
    std::int32_t row_bytes;
};

NR_ASSERT_LAYOUT_32((sizeof(RendservGdiSurface) == 0x2c), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservGdiSurface, window) == 0x04 &&
              offsetof(RendservGdiSurface, memory_dc) == 0x08 &&
              offsetof(RendservGdiSurface, image_bytes) == 0x0c &&
              offsetof(RendservGdiSurface, pixels) == 0x10 &&
              offsetof(RendservGdiSurface, previous_bitmap) == 0x14 &&
              offsetof(RendservGdiSurface, bitmap) == 0x18 &&
              offsetof(RendservGdiSurface, width) == 0x1c &&
              offsetof(RendservGdiSurface, height) == 0x20 &&
              offsetof(RendservGdiSurface, depth) == 0x24 &&
              offsetof(RendservGdiSurface, row_bytes) == 0x28), "");

// The allocation output starts with the owner pointer saved by 10005980.
RendservGdiSurface* rendserv_gdi_surface_allocate(void* owner);

extern "C" {
extern const void* const rendserv_gdi_surface_table_10034460[1];

int __fastcall rendserv_gdi_surface_init_10007220(
    RendservGdiSurface*, void*, HWND, int width, int height, int depth);
void __fastcall rendserv_gdi_surface_cleanup_10007390(RendservGdiSurface*);
RendservGdiSurface* __fastcall rendserv_gdi_surface_delete_10005c30(
    RendservGdiSurface*, void*, unsigned flags);
void __fastcall rendserv_gdi_surface_present_10007190(
    RendservGdiSurface*, void*, int x, int y, int width, int height);
}

} // namespace nr::graphics
