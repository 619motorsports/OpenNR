#include "startup_window.h"
#include "startup_dib.h"
#include <windows.h>

// === src/graphics/startup_dib_destroy.cpp ===
namespace nr2003::graphics {

// NR2003.exe 004E8E10..004E8E33; the one-slot table supplies this deleting destructor.
StartupDib* __fastcall destroy_startup_dib_004e8e10(StartupDib* dib, void*, std::uint32_t flags) {
    dib->methods = startup_dib_table_006f3810;
    clear_startup_dib_005d7950(dib, nullptr);
    if (flags & 1u) startup_free_005cfccc(dib);
    return dib;
}

}

// === src/graphics/startup_dib_create.cpp ===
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

// === src/graphics/startup_dib_present.cpp ===
namespace nr2003::graphics {

// NR2003.exe 005D7750..005D77D8, including the original GetLastError call.
void __fastcall present_startup_dib_005d7750(
    StartupDib* dib, void*, std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    const auto window_dc = GetDC(static_cast<HWND>(dib->window));
    const auto source_width = dib->width;
    const auto source_height = dib->height;
    const auto source_dc = static_cast<HDC>(dib->memory_dc);
    BOOL copied;
    if (width == source_width && height == source_height) {
        copied = BitBlt(window_dc, x, y, source_width, source_height, source_dc, 0, 0, SRCCOPY);
    } else {
        copied = StretchBlt(window_dc, x, y, width, height, source_dc, 0, 0, source_width, source_height, SRCCOPY);
    }
    if (!copied) GetLastError();
    ReleaseDC(static_cast<HWND>(dib->window), window_dc);
}

}

// === src/graphics/startup_dib_clear.cpp ===
namespace nr2003::graphics {

// NR2003.exe 005D7950..005D7993. The previous bitmap field remains unchanged.
void __fastcall clear_startup_dib_005d7950(StartupDib* dib, void*) {
    if (dib->memory_dc) {
        SelectObject(static_cast<HDC>(dib->memory_dc), dib->previous_bitmap);
        DeleteDC(static_cast<HDC>(dib->memory_dc));
        dib->memory_dc = nullptr;
    }
    if (dib->bitmap) {
        DeleteObject(dib->bitmap);
        dib->pixels = nullptr;
        dib->bitmap = nullptr;
    }
}

}
