#include "startup_dib.h"

#include <Windows.h>

namespace nr2003::graphics {

// NR2003.exe 005D77E0..005D794F. Failure paths preserve the original DC leak.
std::int32_t __fastcall create_startup_dib_005d77e0(
    StartupDib* dib, void*, void* window, std::int32_t width, std::int32_t height, std::int32_t depth) {
    dib->window = window;
    dib->depth = depth;
    dib->width = width;
    dib->height = height;

    struct BitmapInfo {
        BITMAPINFOHEADER header;
        RGBQUAD colors[256];
    } info;
    const auto width_bits = static_cast<std::uint32_t>(width);
    const auto height_bits = static_cast<std::uint32_t>(height);
    info.header.biSize = sizeof(info.header);
    info.header.biWidth = width;
    info.header.biHeight = static_cast<LONG>(0u - height_bits);
    info.header.biPlanes = 1;
    info.header.biBitCount = static_cast<WORD>(depth);
    info.header.biCompression = BI_RGB;
    info.header.biSizeImage = width_bits * height_bits;
    info.header.biXPelsPerMeter = 0xc18;
    info.header.biYPelsPerMeter = 0xc18;
    info.header.biClrUsed = depth == 8 ? 255 : 0;
    info.header.biClrImportant = 0;
    for (auto& color : info.colors) color = {};

    const auto window_dc = GetDC(static_cast<HWND>(window));
    dib->pixels = nullptr;
    dib->bitmap = CreateDIBSection(window_dc, reinterpret_cast<const BITMAPINFO*>(&info),
                                   DIB_RGB_COLORS, &dib->pixels, nullptr, 0);
    if (!dib->pixels || !dib->bitmap) return 0;

    const auto memory_dc = CreateCompatibleDC(window_dc);
    dib->memory_dc = memory_dc;
    if (memory_dc) {
        dib->previous_bitmap = SelectObject(memory_dc, dib->bitmap);
        if (dib->previous_bitmap) {
            // Keep the low 32 bits before each signed shift.
            const auto row_bits = static_cast<std::uint32_t>(dib->depth) * static_cast<std::uint32_t>(dib->width);
            const auto total_bits = row_bits * static_cast<std::uint32_t>(dib->height);
            dib->stride = static_cast<std::int32_t>(row_bits) >> 3;
            dib->bytes = static_cast<std::int32_t>(total_bits) >> 3;
            ReleaseDC(static_cast<HWND>(dib->window), window_dc);
            return 1;
        }
    }

    DeleteObject(dib->bitmap);
    DeleteDC(static_cast<HDC>(dib->memory_dc));
    dib->bitmap = nullptr;
    dib->pixels = nullptr;
    return 0;
}

}
