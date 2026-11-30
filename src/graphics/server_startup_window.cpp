#include "pixels.h"
#include "server_startup_image.h"
#include "startup_dib.h"
#include "startup_image_decode.h"

#include <windows.h>

#include <algorithm>
#include <cstring>
#include <new>

namespace nr2003::server {

using graphics::StartupDib;
using nr::graphics::PixelSurface;

HWND volatile startup_window_00985d54;
std::uint32_t startup_surface_bytes_00f6d8f4;
extern "C" void* (__cdecl* server_window_address_006e8544)();
#pragma comment(linker, "/alternatename:_server_window_address_006e8544=__imp_?rtsGetHandle@@YAPAXXZ")

void __cdecl startup_intro_004e79a0(const char*, std::int32_t, std::int32_t);

// Server 005EB550. The allocator at 005EA520 owns the same total.
void __cdecl release_startup_surface_005eb550(PixelSurface* surface) {
    startup_surface_bytes_00f6d8f4 -= surface->allocation_size;
    auto* pixels = surface->pixels;
    surface->allocation_size = 0;
    if (pixels) ::_memFree(pixels);
    surface->pixels = nullptr;
    ::_memFree(surface);
}

// Server 005EB440.
std::int32_t __cdecl read_startup_surface_005eb440(PixelSurface** output, PapyFile* file) {
    graphics::detail::SurfaceReadContext context{};
    if (graphics::detail::read_surface<startup_surface_bytes_00f6d8f4>(context, file)) {
        *output = static_cast<PixelSurface*>(context.surface);
        return 1;
    }
    if (context.surface) release_startup_surface_005eb550(static_cast<PixelSurface*>(context.surface));
    return 0;
}

// Server 005D7650.
std::int32_t __fastcall decode_startup_stp_005d7650(StartupImage* image, void*, const char* path, PapyFile* file) {
    return graphics::detail::decode_stp<StartupImage, read_startup_surface_005eb440>(image, path, file);
}

namespace {

constexpr int splash_width = 640;
constexpr int splash_height = 480;
constexpr int splash_depth = 24;
constexpr char startup_copyright_0074747c[] = "copyright.stp";

// 005D7460. Clear only the handles that the native destructor clears.
void clear_startup_dib_005d7460(StartupDib& dib) {
    if (dib.memory_dc) {
        SelectObject(static_cast<HDC>(dib.memory_dc), dib.previous_bitmap);
        DeleteDC(static_cast<HDC>(dib.memory_dc));
        dib.memory_dc = nullptr;
    }
    if (dib.bitmap) {
        DeleteObject(dib.bitmap);
        dib.pixels = nullptr;
        dib.bitmap = nullptr;
    }
}

StartupDib* __fastcall destroy_startup_dib_004e8920(StartupDib*, void*, std::uint32_t);
const auto startup_dib_table_006f2810 = &destroy_startup_dib_004e8920;

StartupDib* __fastcall destroy_startup_dib_004e8920(StartupDib* dib, void*, std::uint32_t flags) {
    dib->methods = &startup_dib_table_006f2810;
    clear_startup_dib_005d7460(*dib);
    if (flags & 1) ::_memFree(dib);
    return dib;
}

// 005D72F0, with the dimensions and depth used by 004E7F60.
bool create_startup_dib_005d72f0(StartupDib& dib, HWND window) {
    dib.window = window;
    dib.width = splash_width;
    dib.height = splash_height;
    dib.depth = splash_depth;
    struct BitmapInfo {
        BITMAPINFOHEADER header;
        RGBQUAD colors[256];
    } info{};
    info.header.biSize = sizeof(info.header);
    info.header.biWidth = splash_width;
    info.header.biHeight = -splash_height;
    info.header.biPlanes = 1;
    info.header.biBitCount = splash_depth;
    info.header.biSizeImage = splash_width * splash_height;
    info.header.biXPelsPerMeter = info.header.biYPelsPerMeter = 0xc18;
    const auto dc = GetDC(window);
    dib.bitmap = CreateDIBSection(dc, reinterpret_cast<const BITMAPINFO*>(&info), DIB_RGB_COLORS,
                                  &dib.pixels, nullptr, 0);
    if (!dib.pixels || !dib.bitmap) return false;
    const auto memory_dc = CreateCompatibleDC(dc);
    dib.memory_dc = memory_dc;
    if (memory_dc) {
        dib.previous_bitmap = SelectObject(memory_dc, dib.bitmap);
        if (dib.previous_bitmap) {
            dib.stride = splash_width * splash_depth / 8;
            dib.bytes = dib.stride * splash_height;
            ReleaseDC(window, dc);
            return true;
        }
    }
    // The native failure path keeps the window DC and leaves memory_dc as stored.
    DeleteObject(dib.bitmap);
    DeleteDC(memory_dc);
    dib.bitmap = nullptr;
    dib.pixels = nullptr;
    return false;
}

// 005D7260. Here the requested size always matches the DIB size.
void present_startup_dib_005d7260(const StartupDib& dib, int x, int y) {
    const auto window = static_cast<HWND>(dib.window);
    const auto dc = GetDC(window);
    if (!BitBlt(dc, x, y, dib.width, dib.height, static_cast<HDC>(dib.memory_dc), 0, 0, SRCCOPY)) {
        GetLastError();
    }
    ReleaseDC(window, dc);
}

StartupImage* __fastcall destroy_startup_image_004e88f0(StartupImage*, void*, std::uint32_t);
const DestroyStartupImage startup_image_table_006f280c[] = {destroy_startup_image_004e88f0};

// 005D76F0 and its deleting destructor at 004E88F0.
StartupImage* __fastcall destroy_startup_image_004e88f0(StartupImage* image, void*, std::uint32_t flags) {
    image->methods = startup_image_table_006f280c;
    if (image->frames) ::_memFree(image->frames);
    image->frames = nullptr;
    if (image->surface) release_startup_surface_005eb550(image->surface);
    image->surface = nullptr;
    if (image->name) ::_memFree(image->name);
    image->name = nullptr;
    image->frame_count = 0;
    if (flags & 1) ::_memFree(image);
    return image;
}

} // namespace

// Server 005D35E0. The decoder owns any partially loaded data.
std::uint32_t __cdecl load_startup_image_file_005d35e0(PapyFile* file, StartupImage* volatile* output) {
    *output = nullptr;
    void* allocation;
    if (::_memAlloc(&allocation, sizeof(StartupImage)) == 0 || !allocation) return 0;
    auto* const image = ::new (allocation) StartupImage{
        startup_image_table_006f280c, 1, nullptr, nullptr, nullptr, 0};
    if (decode_startup_stp_005d7650(image, nullptr, ::fileName(file), file) == 1) {
        *output = image;
        return 1;
    }
    if (--image->references <= 0) image->methods[0](image, nullptr, 1);
    return 0;
}

namespace {

constexpr std::uint8_t expand5(unsigned n) { return static_cast<std::uint8_t>((n << 3) | (n >> 2)); }
constexpr std::uint8_t expand6(unsigned n) { return static_cast<std::uint8_t>((n << 2) | (n >> 4)); }
constexpr std::uint8_t expand4(unsigned n) { return static_cast<std::uint8_t>(n * 17); }

// 004E83FF dispatches on the format. Only B, G, R reach the 24-bit DIB.
void copy_splash(const StartupDib& dib, const PixelSurface& source) {
    auto* output = static_cast<std::uint8_t*>(dib.pixels);
    std::memset(output, 0, dib.bytes);
    const auto width = (std::min)(dib.width, source.width);
    const auto height = (std::min)(dib.height, source.height);
    for (int y = 0; y < height; ++y) {
        auto* dest = output + y * dib.stride;
        for (int x = 0; x < width; ++x, dest += 3) {
            switch (source.format) {
            case 3:
            case 4:
            case 5: {
                const auto* pixel = source.pixels + y * static_cast<std::int32_t>(source.stride) + x * 2;
                const auto value = static_cast<unsigned>(pixel[0]) | (static_cast<unsigned>(pixel[1]) << 8);
                if (source.format == 5) {
                    dest[0] = expand4(value & 15);
                    dest[1] = expand4((value >> 4) & 15);
                    dest[2] = expand4((value >> 8) & 15);
                } else {
                    dest[0] = expand5(value & 31);
                    dest[1] = source.format == 3 ? expand6((value >> 5) & 63) : expand5((value >> 5) & 31);
                    dest[2] = expand5((value >> (source.format == 3 ? 11 : 10)) & 31);
                }
                break;
            }
            case 6: {
                const auto* pixel = source.pixels + y * static_cast<std::int32_t>(source.stride) + x * 3;
                dest[0] = pixel[2];
                dest[1] = pixel[1];
                dest[2] = pixel[0];
                break;
            }
            case 7: {
                const auto* pixel = source.pixels + y * static_cast<std::int32_t>(source.stride) + x * 4;
                dest[0] = pixel[0];
                dest[1] = pixel[1];
                dest[2] = pixel[2];
                break;
            }
            case 8:
                dest[0] = dest[1] = dest[2] = source.pixels[y * static_cast<std::int32_t>(source.stride) + x];
                break;
            case 9:
                dest[0] = dest[1] = dest[2] = 255;
                break;
            default:
                break;
            }
        }
    }
}

void show_splash(StartupDib& dib, int x, int y) {
    if (!create_startup_dib_005d72f0(dib, startup_window_00985d54)) return;
    if (!::fileChDir(::fileGetHomeDir())) return;
    void* allocation;
    if (!::_memAlloc(&allocation, sizeof(StartupImage)) || !allocation) return;
    auto* image = ::new (allocation) StartupImage{startup_image_table_006f280c, 1, nullptr, nullptr, nullptr, 0};
    PapyFile* file;
    if (::libfileOpenRead(&file, startup_copyright_0074747c) == 1) {
        if (decode_startup_stp_005d7650(image, nullptr, ::fileName(file), file) == 1 && dib.pixels) {
            copy_splash(dib, *image->surface);
            present_startup_dib_005d7260(dib, x, y);
        }
        ::fileClose(file);
    }
    if (--image->references <= 0) image->methods[0](image, nullptr, 1);
}

void draw_labels(const char* confidentiality, const char* version, int x, int y) {
    const auto font = CreateFontA(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
                                  0, 0, 0, FF_SWISS, nullptr);
    const auto dc = GetDC(startup_window_00985d54);
    // The native path does not delete the font when GetDC fails.
    if (!dc) return;
    const auto previous_font = font ? SelectObject(dc, font) : nullptr;
    const auto previous_color = SetTextColor(dc, RGB(255, 0, 0));
    const auto previous_background = SetBkColor(dc, RGB(0, 0, 0));
    const auto previous_mode = SetBkMode(dc, OPAQUE);
    if (confidentiality) {
        const int length = static_cast<int>(std::strlen(confidentiality));
        SIZE size;
        GetTextExtentPoint32A(dc, confidentiality, length, &size);
        const LONG left = x + 10;
        const LONG bottom = y + splash_height;
        RECT rect{left, bottom - size.cy - 2, left + size.cx + 4, bottom};
        DrawTextA(dc, confidentiality, length, &rect, DT_CENTER | DT_VCENTER);
    }
    SetTextColor(dc, RGB(255, 255, 255));
    if (version) {
        const int length = static_cast<int>(std::strlen(version));
        SIZE size;
        GetTextExtentPoint32A(dc, version, length, &size);
        const LONG right = x + splash_width - 10;
        const LONG bottom = y + splash_height;
        RECT rect{right - size.cx - 4, bottom - size.cy - 2, right, bottom};
        DrawTextA(dc, version, length, &rect, DT_CENTER | DT_VCENTER);
    }
    SetBkMode(dc, previous_mode);
    SetBkColor(dc, previous_background);
    SetTextColor(dc, previous_color);
    if (font) {
        SelectObject(dc, previous_font);
        DeleteObject(font);
    }
    ReleaseDC(startup_window_00985d54, dc);
}

} // namespace

// Server 005D3590. Clear the output even when the file cannot be opened.
std::uint32_t __cdecl load_startup_image_path_005d3590(const char* name, StartupImage* volatile* output) {
    *output = nullptr;
    PapyFile* file;
    if (::libfileOpenRead(&file, name) != 1) return 0;
    const auto loaded = load_startup_image_file_005d35e0(file, output);
    ::fileClose(file);
    return loaded;
}

// Server 004E7F60. The WinMain state at 00F6D938 does not own this window slot.
void __cdecl begin_window_004e7f60(const char* confidentiality, const char* version,
    const char* product, const char* intro, std::uint8_t option, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height) {
    StartupDib dib{};
    dib.methods = &startup_dib_table_006f2810;
    ShowCursor(FALSE);
    auto window = GetActiveWindow();
    startup_window_00985d54 = window;
    if (!window) {
        const auto handle = server_window_address_006e8544();
        if (handle) {
            window = *static_cast<HWND*>(handle);
            startup_window_00985d54 = window;
        } else {
            window = startup_window_00985d54;
        }
        if (!window) {
            clear_startup_dib_005d7460(dib);
            return;
        }
    }
    SetWindowTextA(window, product);
    int splash_x = 0;
    int splash_y = 0;
    if (option != 0) {
        const auto dc = GetDC(startup_window_00985d54);
        const auto depth = static_cast<DWORD>(GetDeviceCaps(dc, BITSPIXEL));
        ReleaseDC(startup_window_00985d54, dc);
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
            auto parent = GetParent(startup_window_00985d54);
            if (!parent) parent = GetDesktopWindow();
            RECT rect;
            GetWindowRect(parent, &rect);
            splash_x = ((rect.left + rect.right) >> 1) - splash_width / 2;
            splash_y = ((rect.top + rect.bottom) >> 1) - splash_height / 2;
            SetWindowPos(startup_window_00985d54, HWND_TOPMOST, rect.left, rect.top, rect.right, rect.bottom, 0);
        }
    } else {
        splash_x = (width - splash_width) >> 1;
        splash_y = (height - splash_height) >> 1;
        const auto style = GetWindowLongA(startup_window_00985d54, GWL_STYLE);
        SetWindowLongA(startup_window_00985d54, GWL_STYLE, style | 0xca0000);
        const auto menu = GetSystemMenu(startup_window_00985d54, FALSE);
        DeleteMenu(menu, SC_CLOSE, MF_BYCOMMAND);
        SetWindowPos(startup_window_00985d54, HWND_NOTOPMOST, x, y, width, height, SWP_FRAMECHANGED);
        RECT client;
        GetClientRect(startup_window_00985d54, &client);
        SetWindowPos(startup_window_00985d54, HWND_NOTOPMOST, x, y,
                     width * 2 - client.right + client.left, height * 2 - client.bottom + client.top, 0);
    }
    ShowWindow(startup_window_00985d54, SW_SHOWNORMAL);
    UpdateWindow(startup_window_00985d54);
    ShowWindow(startup_window_00985d54, SW_SHOWNORMAL);
    SetForegroundWindow(startup_window_00985d54);
    SetFocus(startup_window_00985d54);
    SetActiveWindow(startup_window_00985d54);
    MSG message;
    while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(message.wParam));
            break;
        }
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
    if (width >= splash_width && height >= splash_height) startup_intro_004e79a0(intro, splash_x, splash_y);
    show_splash(dib, splash_x, splash_y);
    draw_labels(confidentiality, version, splash_x, splash_y);
    clear_startup_dib_005d7460(dib);
}

} // namespace nr2003::server
