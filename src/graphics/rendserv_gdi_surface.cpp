#include "../platform/msvc_alias.h"
#include "rendserv_gdi_surface.h"
#include "../runtime/rts_startup.h"

#include <new>

namespace nr::graphics {
namespace {
struct DibInfo {
    BITMAPINFO info;
    RGBQUAD remaining_colors[255];
};
NR_ASSERT_LAYOUT_32((sizeof(DibInfo) == sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD)), "");

// MSVC x86 shifts signed words arithmetically, matching the stock SAR.
std::int32_t bytes_from_bits(std::uint32_t bits) {
    return static_cast<std::int32_t>(bits) >> 3;
}
} // namespace

// rendserv.dll 10034460..10034463: one deleting destructor, then float data.
extern "C" const void* const rendserv_gdi_surface_table_10034460[1] = {
    reinterpret_cast<const void*>(&rendserv_gdi_surface_delete_10005c30),
};

// Allocation and inlined construction at rendserv.dll 10005980..100059C5.
RendservGdiSurface* rendserv_gdi_surface_allocate(void* owner) {
    void* memory = owner;
    if (static_cast<int>(::_memAlloc(&memory, sizeof(RendservGdiSurface))) == 0 || !memory)
        return nullptr;
    auto* const surface = ::new (memory) RendservGdiSurface;
    volatile auto& initial = *surface;
    initial.window = nullptr;
    initial.memory_dc = nullptr;
    initial.image_bytes = 0;
    initial.pixels = nullptr;
    initial.previous_bitmap = nullptr;
    initial.bitmap = nullptr;
    initial.width = 0;
    initial.height = 0;
    initial.depth = 0;
    initial.row_bytes = 0;
    initial.table = rendserv_gdi_surface_table_10034460;
    return surface;
}

// rendserv.dll 10007190..10007218.
extern "C" void __fastcall rendserv_gdi_surface_present_10007190(
    RendservGdiSurface* surface, void*, int x, int y, int width, int height) {
    const HDC dc = ::GetDC(surface->window);
    const BOOL copied = width == surface->width && height == surface->height
        ? ::BitBlt(dc, x, y, width, height, surface->memory_dc, 0, 0, SRCCOPY)
        : ::StretchBlt(dc, x, y, width, height, surface->memory_dc, 0, 0,
                       surface->width, surface->height, SRCCOPY);
    if (!copied) ::GetLastError();
    ::ReleaseDC(surface->window, dc);
}

// rendserv.dll 10007220..1000738F.
extern "C" int __fastcall rendserv_gdi_surface_init_10007220(
    RendservGdiSurface* surface, void*, HWND window, int width, int height, int depth) {
    surface->window = window;
    surface->depth = depth;
    surface->width = width;
    surface->height = height;

    DibInfo info{};
    auto& header = info.info.bmiHeader;
    header.biSize = sizeof(header);
    header.biWidth = width;
    header.biHeight = static_cast<LONG>(0u - static_cast<std::uint32_t>(height));
    header.biPlanes = 1;
    header.biBitCount = static_cast<WORD>(depth);
    header.biCompression = BI_RGB;
    header.biSizeImage = static_cast<DWORD>(width) * static_cast<DWORD>(height);
    header.biXPelsPerMeter = header.biYPelsPerMeter = 0xc18;
    header.biClrUsed = depth == 8 ? 255 : 0;

    const HDC dc = ::GetDC(window);
    surface->pixels = nullptr;
    const HBITMAP bitmap = ::CreateDIBSection(dc, &info.info, DIB_RGB_COLORS,
                                              &surface->pixels, nullptr, 0);
    surface->bitmap = bitmap;
    if (!surface->pixels || !bitmap) return 0;

    const HDC memory_dc = ::CreateCompatibleDC(dc);
    surface->memory_dc = memory_dc;
    if (memory_dc) {
        const HGDIOBJ previous = ::SelectObject(memory_dc, surface->bitmap);
        surface->previous_bitmap = previous;
        if (previous) {
            // Stock uses the bit count, not the padded DIB stride.
            const auto row_bits = static_cast<std::uint32_t>(surface->width) *
                                  static_cast<std::uint32_t>(surface->depth);
            surface->row_bytes = bytes_from_bits(row_bits);
            surface->image_bytes = bytes_from_bits(row_bits * static_cast<std::uint32_t>(surface->height));
            ::ReleaseDC(surface->window, dc);
            return 1;
        }
    }

    // Failure leaves the window DC unreleased and retains the memory DC field.
    ::DeleteObject(surface->bitmap);
    ::DeleteDC(surface->memory_dc);
    surface->bitmap = nullptr;
    surface->pixels = nullptr;
    return 0;
}

// rendserv.dll 10007390..100073D3.
extern "C" void __fastcall rendserv_gdi_surface_cleanup_10007390(RendservGdiSurface* surface) {
    if (const HDC dc = surface->memory_dc) {
        ::SelectObject(dc, surface->previous_bitmap);
        ::DeleteDC(surface->memory_dc);
        surface->memory_dc = nullptr;
    }
    if (const HBITMAP bitmap = surface->bitmap) {
        ::DeleteObject(bitmap);
        surface->pixels = nullptr;
        surface->bitmap = nullptr;
    }
}

// rendserv.dll 10005C30..10005C53.
extern "C" RendservGdiSurface* __fastcall rendserv_gdi_surface_delete_10005c30(
    RendservGdiSurface* surface, void*, unsigned flags) {
    surface->table = rendserv_gdi_surface_table_10034460;
    rendserv_gdi_surface_cleanup_10007390(surface);
    if (flags & 1u) ::_memFree(surface);
    return surface;
}

} // namespace nr::graphics
