#include "startup_window.h"
#include "main_image.h"
#include <Windows.h>
#include <algorithm>
#include <cstring>
#include <new>

// === src/graphics/startup_window.cpp ===
namespace nr2003::core {
namespace {

using namespace nr2003::graphics;
using nr::graphics::PixelSurface;
using nr2003::menus::MainImage;
using nr2003::menus::image_table_006f380c;

constexpr int splash_width = 640;
constexpr int splash_height = 480;
constexpr int splash_depth = 24;

HWND startup_window() {
    return static_cast<HWND>(startup_window_00986ce4);
}

constexpr auto expand5(unsigned value) {
    return static_cast<std::uint8_t>((value << 3) | (value >> 2));
}

constexpr auto expand6(unsigned value) {
    return static_cast<std::uint8_t>((value << 2) | (value >> 4));
}

constexpr auto expand4(unsigned value) {
    return static_cast<std::uint8_t>(value * 17);
}

// 004E88EF. The DIB takes B, G, R and discards alpha.
void copy_splash(const StartupDib& dib, const PixelSurface& source) {
    auto* output = static_cast<std::uint8_t*>(dib.pixels);
    std::memset(output, 0, static_cast<std::uint32_t>(dib.bytes));
    const auto width = (std::min)(dib.width, source.width);
    const auto height = (std::min)(dib.height, source.height);
    if (width <= 0 || height <= 0 || source.format < 3 || source.format > 9) return;

    for (int y = 0; y < height; ++y, output += dib.stride) {
        if (source.format == 9) {
            std::memset(output, 255, width * 3);
            continue;
        }
        const auto* row = source.pixels + static_cast<std::int32_t>(source.stride * y);
        auto* dest = output;
        for (int x = 0; x < width; ++x, dest += 3) {
            switch (source.format) {
            case 3:
            case 4:
            case 5: {
                const auto* pixel = row + x * 2;
                const auto value = static_cast<unsigned>(pixel[0]) | (static_cast<unsigned>(pixel[1]) << 8);
                if (source.format == 5) {
                    dest[0] = expand4(value & 15);
                    dest[1] = expand4((value >> 4) & 15);
                    dest[2] = expand4((value >> 8) & 15);
                } else if (source.format == 3) {
                    dest[0] = expand5(value & 31);
                    dest[1] = expand6((value >> 5) & 63);
                    dest[2] = expand5(value >> 11);
                } else {
                    dest[0] = expand5(value & 31);
                    dest[1] = expand5((value >> 5) & 31);
                    dest[2] = expand5((value >> 10) & 31);
                }
                break;
            }
            case 6: {
                const auto* pixel = row + x * 3;
                dest[0] = pixel[2];
                dest[1] = pixel[1];
                dest[2] = pixel[0];
                break;
            }
            case 7: {
                const auto* pixel = row + x * 4;
                dest[0] = pixel[0];
                dest[1] = pixel[1];
                dest[2] = pixel[2];
                break;
            }
            case 8:
                dest[0] = dest[1] = dest[2] = row[x];
                break;
            }
        }
    }
}

void show_splash(StartupDib& dib, int x, int y) {
    if (!create_startup_dib_005d77e0(&dib, nullptr, startup_window(), splash_width, splash_height, splash_depth)) return;
    if (!startup_chdir_005cfd14(startup_home_005cfd1a())) return;
    void* allocation;
    if (!startup_allocate_005cfce4(&allocation, sizeof(MainImage)) || !allocation) return;
    auto* image = ::new (allocation) MainImage{image_table_006f380c, 1, nullptr, nullptr, nullptr, 0};

    ::PapyFile* file;
    if (startup_open_005cfd0e(&file, startup_copyright_00748414) == 1) {
        const auto* path = startup_file_name_005cfea0(file);
        if (image->decode_stp_005d7b40(path, reinterpret_cast<nr2003::menus::PapyFile*>(file)) == 1 && dib.pixels) {
            copy_splash(dib, *static_cast<const PixelSurface*>(image->surface));
            present_startup_dib_005d7750(&dib, nullptr, x, y, splash_width, splash_height);
        }
        startup_close_005cfd08(file);
    }
    if (static_cast<std::int32_t>(--image->references) <= 0) {
        using DestroyImage = decltype(&nr2003::menus::destroy_image_004e8de0);
        reinterpret_cast<DestroyImage>(image->table[0])(image, nullptr, 1);
    }
}

void draw_labels(const char* confidentiality, const char* version, int x, int y) {
    const auto font = CreateFontA(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
                                  0, 0, 0, FF_SWISS, nullptr);
    const auto dc = GetDC(startup_window());
    // The native path leaves the font alone when GetDC fails.
    if (!dc) return;
    const auto previous_font = font ? SelectObject(dc, font) : nullptr;
    const auto previous_color = SetTextColor(dc, RGB(255, 0, 0));
    const auto previous_background = SetBkColor(dc, RGB(0, 0, 0));
    const auto previous_mode = SetBkMode(dc, OPAQUE);
    const LONG bottom = y + splash_height;
    SIZE size{};
    if (confidentiality) {
        GetTextExtentPoint32A(dc, confidentiality, static_cast<int>(std::strlen(confidentiality)), &size);
        const LONG left = x + 10;
        RECT rect{left, bottom - size.cy - 2, left + size.cx + 4, bottom};
        DrawTextA(dc, confidentiality, static_cast<int>(std::strlen(confidentiality)), &rect, DT_CENTER | DT_VCENTER);
    }
    SetTextColor(dc, RGB(255, 255, 255));
    if (version) {
        GetTextExtentPoint32A(dc, version, static_cast<int>(std::strlen(version)), &size);
        const LONG right = x + splash_width - 10;
        RECT rect{right - size.cx - 4, bottom - size.cy - 2, right, bottom};
        DrawTextA(dc, version, static_cast<int>(std::strlen(version)), &rect, DT_CENTER | DT_VCENTER);
    }
    SetBkMode(dc, previous_mode);
    SetBkColor(dc, previous_background);
    SetTextColor(dc, previous_color);
    if (font) {
        SelectObject(dc, previous_font);
        DeleteObject(font);
    }
    ReleaseDC(startup_window(), dc);
}

} // namespace

// NR2003.exe 004E8450..004E8D44.
void __cdecl begin_window_004e8450(const char* confidentiality, const char* version,
    const char* product, const char* intro, std::uint8_t option, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height) {
    using namespace nr2003::graphics;
    StartupDib dib{};
    dib.methods = startup_dib_table_006f3810;
    ShowCursor(FALSE);
    auto window = GetActiveWindow();
    startup_window_00986ce4 = window;
    if (!window) {
        if (const auto handle = startup_handle_005cfe9a()) {
            startup_window_00986ce4 = *static_cast<void**>(handle);
        }
        window = startup_window();
        if (!window) {
            clear_startup_dib_005d7950(&dib, nullptr);
            return;
        }
    }

    SetWindowTextA(window, product);
    int splash_x = 0;
    int splash_y = 0;
    if (option != 0) {
        const auto dc = GetDC(startup_window());
        const auto depth = static_cast<DWORD>(GetDeviceCaps(dc, BITSPIXEL));
        ReleaseDC(startup_window(), dc);
        bool changed = false;
        if (depth < 16) {
            DEVMODEA mode{};
            mode.dmSize = 0x94;
            mode.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
            mode.dmBitsPerPel = depth;
            mode.dmPelsWidth = splash_width;
            mode.dmPelsHeight = splash_height;
            changed = ChangeDisplaySettingsA(&mode, CDS_FULLSCREEN) == DISP_CHANGE_SUCCESSFUL;
        }
        if (!changed) {
            auto parent = GetParent(startup_window());
            if (!parent) parent = GetDesktopWindow();
            RECT rect{};
            GetWindowRect(parent, &rect);
            splash_x = (static_cast<std::int32_t>(static_cast<DWORD>(rect.left) + rect.right) >> 1) - splash_width / 2;
            splash_y = (static_cast<std::int32_t>(static_cast<DWORD>(rect.top) + rect.bottom) >> 1) - splash_height / 2;
            SetWindowPos(startup_window(), HWND_TOPMOST, rect.left, rect.top, rect.right, rect.bottom, 0);
        }
    } else {
        splash_x = static_cast<std::int32_t>(static_cast<DWORD>(width) - splash_width) >> 1;
        splash_y = static_cast<std::int32_t>(static_cast<DWORD>(height) - splash_height) >> 1;
        const auto style = GetWindowLongA(startup_window(), GWL_STYLE);
        SetWindowLongA(startup_window(), GWL_STYLE, style | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX);
        const auto menu = GetSystemMenu(startup_window(), FALSE);
        DeleteMenu(menu, SC_CLOSE, MF_BYCOMMAND);
        SetWindowPos(startup_window(), HWND_NOTOPMOST, x, y, width, height, SWP_FRAMECHANGED);
        RECT client{};
        GetClientRect(startup_window(), &client);
        SetWindowPos(startup_window(), HWND_NOTOPMOST, x, y,
                     static_cast<int>(static_cast<DWORD>(width) * 2 - client.right + client.left),
                     static_cast<int>(static_cast<DWORD>(height) * 2 - client.bottom + client.top), 0);
    }

    ShowWindow(startup_window(), SW_SHOWNORMAL);
    UpdateWindow(startup_window());
    ShowWindow(startup_window(), SW_SHOWNORMAL);
    SetForegroundWindow(startup_window());
    SetFocus(startup_window());
    SetActiveWindow(startup_window());
    MSG message;
    while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(message.wParam));
            break;
        }
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }

    if (width >= splash_width && height >= splash_height) startup_intro_004e7e90(intro, splash_x, splash_y);
    show_splash(dib, splash_x, splash_y);
    draw_labels(confidentiality, version, splash_x, splash_y);
    dib.methods = startup_dib_table_006f3810;
    clear_startup_dib_005d7950(&dib, nullptr);
}

}

// === src/graphics/startup_window_color.cpp ===
namespace nr2003::graphics {

// Main 00465B80: store the low bytes in B, G, R, A order.
std::uint8_t* __fastcall construct_startup_color_00465b80(
    std::uint8_t* output, void*, std::uint32_t red, std::uint32_t green, std::uint32_t blue, std::uint32_t alpha) {
    output[0] = static_cast<std::uint8_t>(blue);
    output[1] = static_cast<std::uint8_t>(green);
    output[2] = static_cast<std::uint8_t>(red);
    output[3] = static_cast<std::uint8_t>(alpha);
    return output;
}

// Main 004E8D70: duplicate each packed nibble.
std::uint8_t* __fastcall read_startup_argb4444_004e8d70(
    const nr::graphics::PixelSurface* surface, void*, std::uint8_t* output, std::int32_t x, std::int32_t y) {
    const auto offset = surface->stride * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x) * 2;
    const auto* pixel = surface->pixels + static_cast<std::int32_t>(offset);
    const auto packed = static_cast<unsigned>(pixel[0]) | (static_cast<unsigned>(pixel[1]) << 8);
    output[0] = static_cast<std::uint8_t>((packed & 15) * 17);
    output[1] = static_cast<std::uint8_t>(((packed >> 4) & 15) * 17);
    output[2] = static_cast<std::uint8_t>(((packed >> 8) & 15) * 17);
    output[3] = static_cast<std::uint8_t>((packed >> 12) * 17);
    return output;
}

}

// === src/graphics/startup_window_native.cpp ===
namespace nr2003::graphics {

// These entries forward to the rebuilt RTS bindings.
void* __cdecl startup_handle_005cfe9a() { return ::rtsGetHandle(); }
const char* __cdecl startup_home_005cfd1a() { return ::fileGetHomeDir(); }
success __cdecl startup_chdir_005cfd14(const char* path) { return ::fileChDir(path); }
success __cdecl startup_allocate_005cfce4(void** output, unsigned long size) { return ::_memAlloc(output, size); }
success __cdecl startup_open_005cfd0e(::PapyFile** output, const char* path) { return ::libfileOpenRead(output, path); }
const char* __cdecl startup_file_name_005cfea0(::PapyFile* file) { return ::fileName(file); }
success __cdecl startup_close_005cfd08(::PapyFile* file) { return ::fileClose(file); }
void __cdecl startup_free_005cfccc(void* allocation) { ::_memFree(allocation); }

}

// === src/graphics/startup_window_data.cpp ===
namespace nr2003::graphics {

const void* const startup_dib_table_006f3810[1] = {
    reinterpret_cast<const void*>(destroy_startup_dib_004e8e10)
};
const char startup_copyright_00748414[14] = "copyright.stp";

}
