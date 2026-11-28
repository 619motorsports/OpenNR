#include "bink_state.h"

#include <windows.h>
#include <ddraw.h>

#include <cstddef>
#include <cstring>
#include <new>

namespace bink {

void clear_buffer_pixels_300029d0(void* pixels, std::uint32_t format, std::uint32_t pitch,
    std::uint32_t width, std::uint32_t height);

namespace {

using Word = std::uint32_t;
using Pixels = std::uint8_t*;

constexpr Word mode_mask = 0x1f;
constexpr Word change_resolution = 0x00800000;
constexpr Word scale_mask = 0xff000000;
constexpr Word direct_format = 0x04000000;
constexpr Word scaled_format = 0x08000000;

struct DibInfo {
    BITMAPINFOHEADER header;
    DWORD colors[256];
};

struct DibBacking {
    HBITMAP bitmap;
    Pixels bits;
    Word pitch;
    DibInfo* info;
    HDC dc;
    HGDIOBJ previous;
};

struct Buffer {
    Word width, height, window_width, window_height;
    Word format;
    Pixels bits;
    Word pitch;
    Word frame_x, frame_y, screen_width, screen_height, screen_depth;
    Word frame_width, frame_height, scale_caps, scaled_width, scaled_height;
    Word reserved_44;
    IDirectDrawSurface* surface;
    IDirectDrawClipper* clipper;
    Word screen_x, screen_y, client_x, client_y;
    HWND window;
    Word overlay, offscreen, overlay_visible, software_cursor, cursor_hides;
    void* locked_bits;
    Word mode, primary, draw_attempt, gdi_acquired;
    DibBacking dib;
};

static_assert(sizeof(void*) == 4);
static_assert(sizeof(DDSURFACEDESC) == 0x6c);
static_assert(sizeof(DibInfo) == 0x428 && offsetof(DibInfo, colors) == 0x28);
static_assert(sizeof(Buffer) == 0xa4 && offsetof(Buffer, format) == 0x10 &&
    offsetof(Buffer, scale_caps) == 0x38 && offsetof(Buffer, surface) == 0x48 &&
    offsetof(Buffer, window) == 0x60 && offsetof(Buffer, mode) == 0x7c &&
    offsetof(Buffer, dib) == 0x8c && offsetof(DibBacking, dc) == 0x10);

HMODULE draw_module_30041658;
decltype(&DirectDrawCreate) draw_create_30041654;
Word gdi_changed_mode_30041664;
Word gdi_refs_30041668;

IDirectDrawSurface* primary_surface() {
    return static_cast<IDirectDrawSurface*>(primary_surface_3004163c);
}

bool can_set_requested_mode() {
    return requested_width_30041640 && requested_height_30041644 && requested_depth_30041648;
}

void clear_requested_mode() {
    requested_depth_30041648 = 0;
    requested_height_30041644 = 0;
    requested_width_30041640 = 0;
}

Word window_depth(HWND window) {
    const auto dc = GetDC(window);
    const auto planes = static_cast<Word>(GetDeviceCaps(dc, PLANES));
    const auto bits = static_cast<Word>(GetDeviceCaps(dc, BITSPIXEL));
    desktop_depth_30041650 = planes * bits;
    ReleaseDC(window, dc);
    return desktop_depth_30041650;
}

// Depth codes 1, 2 and 3 try different orders. A literal depth has one try.
Word next_depth(Word& sequence) {
    auto& depth = requested_depth_30041648;
    switch (sequence) {
    case 1:
        depth = depth == 16 ? 32 : depth == 32 ? 24 : 16;
        if (depth != 24) return depth;
        break;
    case 2:
        depth = depth == 32 ? 24 : depth == 24 ? 16 : 32;
        if (depth != 16) return depth;
        break;
    case 3:
        depth = depth == 32 ? 24 : 32;
        if (depth != 24) return depth;
        break;
    }
    sequence = 0;
    return depth;
}

bool draw_module_loaded() {
    return reinterpret_cast<std::uintptr_t>(draw_module_30041658) >= 0x20;
}

// 300025F0. Cache a failed lookup as well as a successful one.
void load_draw_module() {
    const auto previous = SetErrorMode(SEM_NOOPENFILEERRORBOX);
    draw_module_30041658 = LoadLibraryA("DDRAW.DLL");
    SetErrorMode(previous);
    if (draw_module_loaded()) {
        draw_create_30041654 = reinterpret_cast<decltype(draw_create_30041654)>(
            GetProcAddress(draw_module_30041658, "DirectDrawCreate"));
        if (draw_create_30041654) return;
        FreeLibrary(draw_module_30041658);
    }
    draw_module_30041658 = reinterpret_cast<HMODULE>(1);
}

// 30002400, including the refresh at 300025DC.
void acquire_direct_draw(HWND window, bool change_mode) {
    if (direct_draw_refs_30041634) {
        ++direct_draw_refs_30041634;
        return;
    }
    if (!draw_module_30041658) load_draw_module();
    if (!draw_module_loaded() || draw_create_30041654(nullptr, &direct_draw_30041638, nullptr) != DD_OK) return;

    const bool exclusive = change_mode && can_set_requested_mode();
    auto* const draw = direct_draw_30041638;
    if (draw->SetCooperativeLevel(window, exclusive ? DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN : DDSCL_NORMAL) == DD_OK) {
        if (exclusive) {
            auto sequence = requested_depth_30041648;
            do {
                const auto depth = next_depth(sequence);
                if (draw->SetDisplayMode(requested_width_30041640, requested_height_30041644, depth) == DD_OK &&
                    window_depth(window) == requested_depth_30041648) break;
            } while (sequence);
        }
        clear_requested_mode();
        DDSURFACEDESC desc{};
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_CAPS;
        desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
        auto* primary = primary_surface();
        const auto result = draw->CreateSurface(&desc, &primary, nullptr);
        primary_surface_3004163c = primary;
        if (result == DD_OK) {
            refresh_direct_draw_30001200();
            ++direct_draw_refs_30041634;
            return;
        }
    }
    draw->Release();
}

// 30002650. A borrowed DirectDraw starts with a nonzero reference count.
void release_direct_draw() {
    if (--direct_draw_refs_30041634 == 0) {
        primary_surface()->Release();
        direct_draw_30041638->Release();
        direct_draw_30041638 = nullptr;
        primary_surface_3004163c = nullptr;
    }
}

// 30002680. Try the requested depth first, then retry with only the size.
bool acquire_gdi(HWND window, bool change_mode) {
    if (direct_draw_refs_30041634) return false;
    if (change_mode && can_set_requested_mode()) {
        DEVMODEA mode{};
        mode.dmSize = 0x94;
        mode.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
        auto sequence = requested_depth_30041648;
        bool matched_depth = false;
        do {
            mode.dmBitsPerPel = next_depth(sequence);
            mode.dmPelsWidth = requested_width_30041640;
            mode.dmPelsHeight = requested_height_30041644;
            if (ChangeDisplaySettingsA(&mode, CDS_FULLSCREEN) == DISP_CHANGE_SUCCESSFUL) {
                gdi_changed_mode_30041664 = 1;
                if (window_depth(window) == requested_depth_30041648) {
                    matched_depth = true;
                    break;
                }
                ChangeDisplaySettingsA(nullptr, CDS_FULLSCREEN);
            }
        } while (sequence);
        if (!matched_depth) {
            mode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
            mode.dmPelsWidth = requested_width_30041640;
            mode.dmPelsHeight = requested_height_30041644;
            if (ChangeDisplaySettingsA(&mode, CDS_FULLSCREEN) == DISP_CHANGE_SUCCESSFUL) {
                gdi_changed_mode_30041664 = 1;
            }
        }
        clear_requested_mode();
    }
    screen_width_30041528 = static_cast<Word>(GetSystemMetrics(SM_CXSCREEN));
    screen_height_30041524 = static_cast<Word>(GetSystemMetrics(SM_CYSCREEN));
    display_pixel_bytes_3004164c = static_cast<Word>(static_cast<LONG>(window_depth(window)) / 8);
    ++gdi_refs_30041668;
    return true;
}

// 300028B0.
void release_gdi() {
    if (--gdi_refs_30041668 == 0 && gdi_changed_mode_30041664) {
        gdi_changed_mode_30041664 = 0;
        ChangeDisplaySettingsA(nullptr, CDS_FULLSCREEN);
    }
}

struct SurfaceFormat {
    DWORD fourcc;
    Word clear_format;
};

constexpr SurfaceFormat yuv_formats[] = {
    {MAKEFOURCC('Y', 'V', '1', '2'), 15},
    {MAKEFOURCC('Y', 'U', 'Y', '2'), 13},
    {MAKEFOURCC('U', 'Y', 'V', 'Y'), 14},
};

// 300028E0 and 30002BC0. Clear the new surface before reporting success.
IDirectDrawSurface* create_draw_surface(DWORD caps, SurfaceFormat format, Word width, Word height) {
    DDSURFACEDESC desc{};
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
    desc.dwWidth = width;
    desc.dwHeight = height;
    desc.ddsCaps.dwCaps = caps;
    if (format.fourcc) {
        desc.dwFlags |= DDSD_PIXELFORMAT;
        desc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
        desc.ddpfPixelFormat.dwFlags = DDPF_FOURCC;
        desc.ddpfPixelFormat.dwFourCC = format.fourcc;
    }
    IDirectDrawSurface* surface;
    if (direct_draw_30041638->CreateSurface(&desc, &surface, nullptr) != DD_OK) return nullptr;
    if (surface->Lock(nullptr, &desc, DDLOCK_WAIT, nullptr) != DD_OK) {
        surface->Release();
        return nullptr;
    }
    clear_buffer_pixels_300029d0(desc.lpSurface, format.clear_format, static_cast<Word>(desc.lPitch), width, height);
    surface->Unlock(desc.lpSurface);
    return surface;
}

// 30002CC0. Probe the RGB masks on a one-pixel bitmap for 16-bit displays.
Word dib_format(HDC window_dc, DWORD* colors) {
    if (static_cast<LONG>(display_pixel_bytes_3004164c) > 2) {
        colors[0] = 0xff0000;
        colors[1] = 0xff00;
        colors[2] = 0xff;
        return display_pixel_bytes_3004164c == 3 ? 1 : 3;
    }
    DibInfo probe{};
    probe.header.biSize = sizeof(probe.header);
    if (const auto bitmap = CreateCompatibleBitmap(window_dc, 1, 1)) {
        auto* info = reinterpret_cast<BITMAPINFO*>(&probe);
        GetDIBits(window_dc, bitmap, 0, 1, nullptr, info, DIB_RGB_COLORS);
        GetDIBits(window_dc, bitmap, 0, 1, nullptr, info, DIB_RGB_COLORS);
        DeleteObject(bitmap);
        if (probe.header.biCompression == BI_BITFIELDS && probe.colors[0] == 0xf800) {
            colors[0] = 0xf800;
            colors[1] = 0x07e0;
            colors[2] = 0x001f;
            return 10;
        }
    }
    colors[0] = 0x7c00;
    colors[1] = 0x03e0;
    colors[2] = 0x001f;
    return 9;
}

struct Backing {
    IDirectDrawSurface* surface;
    Word format, scale_caps, software_cursor;
    DibBacking dib;
};

bool create_dib(Backing& backing, HWND window, Word width, Word height, Word required_caps) {
    if (static_cast<LONG>(display_pixel_bytes_3004164c) < 2) return false;
    auto& dib = backing.dib;
    const auto window_dc = GetDC(window);
    dib.dc = CreateCompatibleDC(window_dc);
    ReleaseDC(window, window_dc);
    if (!dib.dc) return false;
    auto* const allocation = allocate_30001020(sizeof(DibInfo));
    if (!allocation) return false;

    dib.info = ::new (allocation) DibInfo{};
    auto& header = dib.info->header;
    header.biSize = sizeof(header);
    const auto bytes = display_pixel_bytes_3004164c;
    header.biWidth = static_cast<LONG>(((bytes * width + 31u) & ~31u) / bytes);
    header.biHeight = static_cast<LONG>(0u - height);
    header.biPlanes = 1;
    header.biBitCount = static_cast<WORD>(display_pixel_bytes_3004164c * 8);
    header.biCompression = display_pixel_bytes_3004164c == 3 ? BI_RGB : BI_BITFIELDS;
    backing.format = dib_format(window_dc, dib.info->colors);
    void* pixels = dib.bits;
    dib.bitmap = CreateDIBSection(dib.dc, reinterpret_cast<const BITMAPINFO*>(dib.info),
        DIB_RGB_COLORS, &pixels, nullptr, 0);
    dib.bits = static_cast<Pixels>(pixels);
    if (!dib.bitmap) {
        DeleteDC(dib.dc);
        free_300010a0(dib.info);
        return false;
    }
    dib.previous = SelectObject(dib.dc, dib.bitmap);
    dib.pitch = (static_cast<Word>(header.biWidth) * display_pixel_bytes_3004164c + 3u) & ~3u;
    if (required_caps) backing.format |= scaled_format;
    backing.scale_caps = scale_mask;
    return true;
}

bool select_draw_surface(Backing& backing, HWND window, Word mode, Word width, Word height,
    Word required_caps, char* error) {
    if (mode == 1) {
        if (required_caps) return false;
        const auto format = BinkDDSurfaceType(primary_surface());
        if (format == 0) return false;
        if (format == -1) {
            std::memcpy(error, "Video mode not supported.", sizeof("Video mode not supported."));
            return false;
        }
        backing.surface = primary_surface();
        backing.format = static_cast<Word>(format) | direct_format;
        const auto cursor = static_cast<std::uintptr_t>(GetClassLongA(window, GCL_HCURSOR));
        backing.software_cursor = BinkIsSoftwareCursor(backing.surface, reinterpret_cast<void*>(cursor));
        return true;
    }
    if (mode >= 3 && mode <= 5) {
        if ((overlay_scale_caps_3004165c & required_caps) != required_caps) return false;
        backing.surface = create_draw_surface(DDSCAPS_OVERLAY | DDSCAPS_VIDEOMEMORY, yuv_formats[mode - 3], width, height);
        if (!backing.surface) return false;
        backing.format = static_cast<Word>(BinkDDSurfaceType(backing.surface)) | direct_format;
        backing.scale_caps = overlay_scale_caps_3004165c;
        return true;
    }
    if (mode < 6 || mode > 10 || (offscreen_scale_caps_30041660 & required_caps) != required_caps) return false;
    const DWORD memory = mode == 10 ? DDSCAPS_SYSTEMMEMORY : DDSCAPS_VIDEOMEMORY;
    const auto initial_format = mode < 9 ? yuv_formats[mode - 6] : SurfaceFormat{};
    backing.surface = create_draw_surface(DDSCAPS_OFFSCREENPLAIN | memory, initial_format, width, height);
    if (!backing.surface) return false;
    const auto format = BinkDDSurfaceType(backing.surface);
    if (mode >= 9 && (format == 0 || format == -1)) {
        backing.surface->Release();
        backing.surface = nullptr;
        if (format == -1) std::memcpy(error, "Video mode not supported.", sizeof("Video mode not supported."));
        return false;
    }
    backing.format = static_cast<Word>(format) | (required_caps ? scaled_format : 0u);
    backing.scale_caps = offscreen_scale_caps_30041660;
    return true;
}

void set_buffer_error(char* error, const char* message) {
    std::memcpy(error, message, std::strlen(message) + 1);
}

Buffer* finish_open(HWND window, Word width, Word height, Word mode, bool draw_attempt, bool gdi_acquired,
    const Backing& backing) {
    IDirectDrawClipper* clipper = nullptr;
    if (backing.surface) direct_draw_30041638->CreateClipper(0, &clipper, nullptr);

    auto* const buffer = ::new (allocate_30001020(sizeof(Buffer))) Buffer{};
    buffer->width = width;
    buffer->height = height;
    buffer->format = backing.format;
    buffer->screen_width = screen_width_30041528;
    buffer->screen_height = screen_height_30041524;
    buffer->screen_depth = desktop_depth_30041650;
    buffer->scale_caps = backing.scale_caps;
    buffer->surface = backing.surface;
    buffer->clipper = clipper;
    buffer->window = window;
    buffer->overlay = mode >= 3 && mode <= 5;
    buffer->offscreen = mode >= 6;
    buffer->software_cursor = backing.software_cursor;
    buffer->mode = mode;
    buffer->primary = mode == 1;
    buffer->draw_attempt = draw_attempt;
    buffer->gdi_acquired = gdi_acquired;
    buffer->dib = backing.dib;

    RECT rectangle;
    GetWindowRect(window, &rectangle);
    const auto window_width = static_cast<Word>(rectangle.right) - static_cast<Word>(rectangle.left);
    const auto window_height = static_cast<Word>(rectangle.bottom) - static_cast<Word>(rectangle.top);
    POINT client{};
    ClientToScreen(window, &client);
    buffer->frame_x = static_cast<Word>(client.x) - static_cast<Word>(rectangle.left);
    buffer->frame_y = static_cast<Word>(client.y) - static_cast<Word>(rectangle.top);
    GetClientRect(window, &rectangle);
    buffer->frame_width = window_width - static_cast<Word>(rectangle.right);
    buffer->frame_height = window_height - static_cast<Word>(rectangle.bottom);
    buffer->window_width = buffer->frame_width + width;
    buffer->window_height = buffer->frame_height + height;
    BinkBufferSetOffset(buffer, 0, 0);
    BinkBufferSetScale(buffer, width, height);
    if (clipper) clipper->SetHWnd(0, window);
    return buffer;
}

} // namespace

// binkw32.dll 30001B70. Automatic mode tries the primary, DIB, overlays, then offscreen surfaces.
void* __stdcall BinkBufferOpen(void* window_handle, Word width, Word height, Word flags) {
    if (!width || !height) return nullptr;
    const auto window = static_cast<HWND>(window_handle);
    const auto requested = flags & mode_mask;
    const auto required_caps = flags & scale_mask;
    const bool change_mode = (flags & change_resolution) != 0;
    auto* const error = BinkBufferGetError();
    bool gdi_acquired = requested == 2 && acquire_gdi(window, change_mode);
    const bool draw_attempt = !gdi_acquired;
    if (draw_attempt) acquire_direct_draw(window, change_mode);
    if (requested != 0 && requested != 2 && !direct_draw_30041638) {
        set_buffer_error(error, "DirectDraw is not available");
        release_direct_draw();
        return nullptr;
    }

    Backing backing{};
    backing.dib.pitch = flags;
    auto mode = requested ? requested : direct_draw_30041638 ? 1u : 2u;
    for (;;) {
        if (mode == 2) {
            if (!gdi_acquired && (!direct_draw_30041638 || !display_pixel_bytes_3004164c)) {
                gdi_acquired = acquire_gdi(window, change_mode);
            }
            if (create_dib(backing, window, width, height, required_caps)) {
                return finish_open(window, width, height, mode, draw_attempt, gdi_acquired, backing);
            }
            if (requested) {
                set_buffer_error(error, static_cast<LONG>(display_pixel_bytes_3004164c) < 2 ?
                    "256 color mode not supported." : "Unable to create DIBSection.");
                break;
            }
        } else {
            if (select_draw_surface(backing, window, mode, width, height, required_caps, error)) {
                return finish_open(window, width, height, mode, draw_attempt, gdi_acquired, backing);
            }
            if (!requested) *error = '\0';
            if (requested || mode == 10) {
                if (!*error) {
                    const auto depth = static_cast<LONG>(desktop_depth_30041650);
                    set_buffer_error(error, depth != 0 && depth <= 8 ? "256 color mode not supported." :
                        "No capable blitting style available.");
                }
                break;
            }
        }
        ++mode;
    }
    if (draw_attempt) release_direct_draw();
    if (gdi_acquired) release_gdi();
    return nullptr;
}

// binkw32.dll 30002DD0. The primary is borrowed, and stock does not release the clipper here.
void __stdcall BinkBufferClose(void* handle) {
    auto* const buffer = static_cast<Buffer*>(handle);
    if (!buffer || !buffer->width) return;
    if (buffer->overlay) {
        buffer->surface->UpdateOverlay(nullptr, primary_surface(), nullptr, DDOVER_HIDE, nullptr);
        buffer->surface->Release();
    } else if (buffer->offscreen) {
        buffer->surface->Release();
    }
    const auto& dib = buffer->dib;
    if (dib.dc) {
        SelectObject(dib.dc, dib.previous);
        DeleteObject(dib.bitmap);
        DeleteDC(dib.dc);
        free_300010a0(dib.info);
    }
    if (buffer->draw_attempt) release_direct_draw();
    if (buffer->gdi_acquired) release_gdi();
    std::memset(buffer, 0, sizeof(*buffer));
    free_300010a0(buffer);
}

} // namespace bink
