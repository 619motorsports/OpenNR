#include "bink_state.h"

#include <windows.h>
#include <ddraw.h>

#include <cstddef>
#include <cstring>
#include <string_view>
#include <immintrin.h>
#include <intrin.h>

namespace bink {

std::uint32_t direct_draw_refs_30041634;
IDirectDraw* direct_draw_30041638;
std::uint32_t desktop_depth_30041650;
std::uint32_t overlay_scale_caps_3004165c;
std::uint32_t offscreen_scale_caps_30041660;

namespace {

using Word = std::uint32_t;

char buffer_description_30041424[256];
char buffer_error_30041530[256];
HCURSOR tested_cursor_3004166c;
void* tested_surface_data_30041670;
Word tested_surface_depth_30041674;
Word software_cursor_30041420;

constexpr char cursor_window_class[] = "MouseTypeWind";
constexpr Word integer_stretch = 0x80000000u;
constexpr Word arbitrary_stretch = 0x40000000u;
constexpr Word integer_shrink = 0x20000000u;
constexpr Word arbitrary_shrink = 0x10000000u;

static_assert(sizeof(void*) == 4);
static_assert(sizeof(DDCAPS_DX3) == 0x13c && offsetof(DDCAPS_DX3, dwFXCaps) == 0x10);
static_assert(sizeof(DDPIXELFORMAT) == 0x20);
static_assert(sizeof(DDSURFACEDESC) == 0x6c);
static_assert(sizeof(DDBLTFX) == 0x64 && offsetof(DDBLTFX, dwFillColor) == 0x50);

template<class T>
T& field(void* buffer, unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<std::byte*>(buffer) + offset);
}

IDirectDrawSurface* primary_surface() {
    return static_cast<IDirectDrawSurface*>(primary_surface_3004163c);
}

// 300013F0. Both callers spread the value 1 into the supplied channel mask.
Word low_bit(Word mask) {
    return mask & (0u - mask);
}

// 30001420. The probe window uses only its cursor and ignores background paint.
LRESULT CALLBACK cursor_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_DESTROY:
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint;
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    default:
        return DefWindowProcA(window, message, LOWORD(wparam), lparam);
    }
}

struct BufferRect {
    Word x, y, width, height;
};
static_assert(sizeof(BufferRect) == 0x10);

BufferRect read_rect(const void* rectangles, Word index) {
    BufferRect rect;
    std::memcpy(&rect, static_cast<const std::byte*>(rectangles) + index * sizeof(rect), sizeof(rect));
    return rect;
}

RECT edges(Word x, Word y, Word width, Word height) {
    return {static_cast<LONG>(x), static_cast<LONG>(y),
        static_cast<LONG>(x + width), static_cast<LONG>(y + height)};
}

Word scale_extent(Word value, Word scaled, Word original) {
    Word remainder;
    return _udiv64(__emulu(value, scaled), original, &remainder);
}

BufferRect scaled_rect(void* buffer, const BufferRect& rect) {
    const auto width = field<Word>(buffer, 0);
    const auto height = field<Word>(buffer, 4);
    const auto scaled_width = field<Word>(buffer, 0x3c);
    const auto scaled_height = field<Word>(buffer, 0x40);
    return {scale_extent(rect.x, scaled_width, width), scale_extent(rect.y, scaled_height, height),
        scale_extent(rect.width, scaled_width, width), scale_extent(rect.height, scaled_height, height)};
}

Word required_scale(Word original, Word requested, Word stretch_numerator) {
    if (requested == original) return 0;
    if (stretch_numerator % original == 0) return integer_stretch;
    if (original % requested == 0) return integer_shrink;
    return requested > original ? arbitrary_stretch : arbitrary_shrink;
}

} // namespace

// 30001200. The capability masks accumulate across setup calls.
void refresh_direct_draw_30001200() {
    DDCAPS_DX3 caps{};
    caps.dwSize = sizeof(caps);
    direct_draw_30041638->GetCaps(reinterpret_cast<LPDDCAPS>(&caps), nullptr);
    const auto fx = caps.dwFXCaps;
    auto& overlay = overlay_scale_caps_3004165c;
    if (fx & DDFXCAPS_OVERLAYSTRETCHX) overlay |= arbitrary_stretch | integer_stretch;
    if (fx & DDFXCAPS_OVERLAYSTRETCHXN) overlay |= integer_stretch;
    if (fx & DDFXCAPS_OVERLAYSHRINKX) overlay |= arbitrary_shrink | integer_shrink;
    if (fx & DDFXCAPS_OVERLAYSHRINKXN) overlay |= integer_shrink;
    if (fx & DDFXCAPS_OVERLAYSTRETCHY) overlay |= (arbitrary_stretch | integer_stretch) >> 4;
    if (fx & DDFXCAPS_OVERLAYSTRETCHYN) overlay |= integer_stretch >> 4;
    if (fx & DDFXCAPS_OVERLAYSHRINKY) overlay |= (arbitrary_shrink | integer_shrink) >> 4;
    if (fx & DDFXCAPS_OVERLAYSHRINKYN) overlay |= integer_shrink >> 4;

    auto& offscreen = offscreen_scale_caps_30041660;
    if (fx & DDFXCAPS_BLTSTRETCHX) offscreen |= arbitrary_stretch | integer_stretch;
    if (fx & DDFXCAPS_BLTSTRETCHXN) offscreen |= integer_stretch;
    if (fx & DDFXCAPS_BLTSHRINKX) offscreen |= arbitrary_shrink | integer_shrink;
    if (fx & DDFXCAPS_BLTSHRINKXN) offscreen |= integer_shrink;
    if (fx & DDFXCAPS_BLTSTRETCHY) offscreen |= (arbitrary_stretch | integer_stretch) >> 4;
    if (fx & DDFXCAPS_BLTSTRETCHYN) offscreen |= integer_stretch >> 4;
    if (fx & DDFXCAPS_BLTSHRINKY) offscreen |= (arbitrary_shrink | integer_shrink) >> 4;
    if (fx & DDFXCAPS_BLTSHRINKYN) offscreen |= integer_shrink >> 4;

    DDPIXELFORMAT format{};
    format.dwSize = sizeof(format);
    primary_surface()->GetPixelFormat(&format);
    display_pixel_bytes_3004164c = format.dwRGBBitCount >> 3;
    screen_width_30041528 = static_cast<Word>(GetSystemMetrics(SM_CXSCREEN));
    screen_height_30041524 = static_cast<Word>(GetSystemMetrics(SM_CYSCREEN));

    const auto desktop = GetDC(nullptr);
    const auto planes = static_cast<Word>(GetDeviceCaps(desktop, PLANES));
    desktop_depth_30041650 = planes * static_cast<Word>(GetDeviceCaps(desktop, BITSPIXEL));
    ReleaseDC(nullptr, desktop);
    overlay_key_3004152c = desktop_depth_30041650 == 8 ? 0xfdu :
        low_bit(format.dwRBitMask) + low_bit(format.dwBBitMask);
}

// 300011B0. These pointers are borrowed. Do not AddRef or Release them here.
Word __stdcall BinkBufferSetDirectDraw(IDirectDraw* direct_draw, IDirectDrawSurface* primary) {
    if (direct_draw && primary) {
        direct_draw_30041638 = direct_draw;
        primary_surface_3004163c = primary;
        direct_draw_refs_30041634 = 0x08000000u;
        refresh_direct_draw_30001200();
    } else {
        direct_draw_30041638 = nullptr;
        primary_surface_3004163c = nullptr;
        direct_draw_refs_30041634 = 0;
    }
    return 1;
}

// 300014A0. Compare the same pixel with the cursor hidden, before and after a surface write.
Word __stdcall BinkIsSoftwareCursor(IDirectDrawSurface* surface, void* cursor_handle) {
    if (!GetSystemMetrics(SM_MOUSEPRESENT)) return 0;
    const auto cursor = static_cast<HCURSOR>(cursor_handle);
    DDSURFACEDESC desc{};
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS;
    desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    for (;;) {
        const auto result = surface->Lock(nullptr, &desc, DDLOCK_WAIT, nullptr);
        if (result == DD_OK) break;
        if (result != DDERR_SURFACELOST || surface->Restore() != DD_OK) return 0;
    }
    surface->Unlock(desc.lpSurface);
    if (tested_cursor_3004166c == cursor && tested_surface_data_30041670 == desc.lpSurface &&
        tested_surface_depth_30041674 == desc.ddpfPixelFormat.dwRGBBitCount) {
        return software_cursor_30041420;
    }

    const auto module = GetModuleHandleA(nullptr);
    const WNDCLASSA window_class{CS_NOCLOSE, cursor_window_proc, 0, 0,
        module, nullptr, cursor, nullptr, nullptr, cursor_window_class};
    RegisterClassA(&window_class);
    POINT screen;
    GetCursorPos(&screen);
    const auto window = CreateWindowExA(WS_EX_TOPMOST, cursor_window_class, "",
        WS_POPUP | WS_VISIBLE, screen.x - 16, screen.y - 16, 32, 32,
        nullptr, nullptr, module, nullptr);
    MSG message;
    PeekMessageA(&message, nullptr, 0, 0, PM_NOREMOVE);
    POINT client = screen;
    ScreenToClient(window, &client);

    LONG hide_balance = 0;
    do { ++hide_balance; } while (ShowCursor(FALSE) >= 0);
    auto dc = GetDC(window);
    const auto before = GetPixel(dc, client.x, client.y);
    ReleaseDC(window, dc);

    const auto previous_cursor = SetCursor(cursor);
    do { --hide_balance; } while (ShowCursor(TRUE) < 0);
    SetCursor(cursor);

    // The second lock uses the original descriptor and does not test HRESULT.
    surface->Lock(nullptr, &desc, DDLOCK_WAIT, nullptr);
    const Word column = (static_cast<Word>(screen.x) * desc.ddpfPixelFormat.dwRGBBitCount) >> 3;
    const Word row = static_cast<Word>(screen.y) * static_cast<Word>(desc.lPitch);
    auto* pixel = reinterpret_cast<std::byte*>(reinterpret_cast<std::uintptr_t>(desc.lpSurface) + column + row);
    *pixel = before == 0 ? std::byte{0xff} : std::byte{0};
    surface->Unlock(desc.lpSurface);

    do { ++hide_balance; } while (ShowCursor(FALSE) >= 0);
    dc = GetDC(window);
    const auto after = GetPixel(dc, client.x, client.y);
    if (before != after) SetPixel(dc, client.x, client.y, before);
    ReleaseDC(window, dc);
    DestroyWindow(window);
    UnregisterClassA(cursor_window_class, module);
    for (; hide_balance > 0; --hide_balance) ShowCursor(TRUE);
    for (; hide_balance < 0; ++hide_balance) ShowCursor(FALSE);
    SetCursor(previous_cursor);

    tested_cursor_3004166c = cursor;
    tested_surface_data_30041670 = desc.lpSurface;
    tested_surface_depth_30041674 = desc.ddpfPixelFormat.dwRGBBitCount;
    software_cursor_30041420 = before == after;
    return software_cursor_30041420;
}

// 30003050. A null rectangle list with a nonzero count presents the full buffer once.
void __stdcall BinkBufferBlit(void* buffer, const void* rectangles, Word count) {
    if (!buffer || !count) return;
    if (!rectangles) count = 1;

    if (field<Word>(buffer, 0x64)) {
        primary_surface()->SetClipper(field<IDirectDrawClipper*>(buffer, 0x4c));
        DDBLTFX effects;
        effects.dwSize = sizeof(effects);
        effects.dwFillColor = overlay_key_3004152c;
        for (Word i = 0; i != count; ++i) {
            const auto rect = rectangles ? read_rect(rectangles, i) :
                BufferRect{0, 0, field<Word>(buffer, 0x3c), field<Word>(buffer, 0x40)};
            auto destination = edges(field<Word>(buffer, 0x50) + rect.x,
                field<Word>(buffer, 0x54) + rect.y, rect.width, rect.height);
            primary_surface()->Blt(&destination, nullptr, &destination, DDBLT_WAIT | DDBLT_COLORFILL, &effects);
        }
        primary_surface()->SetClipper(nullptr);
    } else if (field<Word>(buffer, 0x68)) {
        primary_surface()->SetClipper(field<IDirectDrawClipper*>(buffer, 0x4c));
        for (Word i = 0; i != count; ++i) {
            const auto original = rectangles ? read_rect(rectangles, i) :
                BufferRect{0, 0, field<Word>(buffer, 0), field<Word>(buffer, 4)};
            const auto scaled = rectangles ? scaled_rect(buffer, original) :
                BufferRect{0, 0, field<Word>(buffer, 0x3c), field<Word>(buffer, 0x40)};
            auto source = edges(original.x, original.y, original.width, original.height);
            auto destination = edges(field<Word>(buffer, 0x50) + scaled.x,
                field<Word>(buffer, 0x54) + scaled.y, scaled.width, scaled.height);
            primary_surface()->Blt(&destination, field<IDirectDrawSurface*>(buffer, 0x48),
                &source, DDBLT_WAIT, nullptr);
        }
        primary_surface()->SetClipper(nullptr);
    } else if (field<Word>(buffer, 0x8c)) {
        const auto dc = GetDC(field<HWND>(buffer, 0x60));
        SetStretchBltMode(dc, COLORONCOLOR);
        for (Word i = 0; i != count; ++i) {
            const auto original = rectangles ? read_rect(rectangles, i) :
                BufferRect{0, 0, field<Word>(buffer, 0), field<Word>(buffer, 4)};
            const auto scaled = rectangles ? scaled_rect(buffer, original) :
                BufferRect{0, 0, field<Word>(buffer, 0x3c), field<Word>(buffer, 0x40)};
            StretchBlt(dc, static_cast<int>(field<Word>(buffer, 0x58) + scaled.x),
                static_cast<int>(field<Word>(buffer, 0x5c) + scaled.y),
                static_cast<int>(scaled.width), static_cast<int>(scaled.height), field<HDC>(buffer, 0x9c),
                static_cast<int>(original.x), static_cast<int>(original.y),
                static_cast<int>(original.width), static_cast<int>(original.height), SRCCOPY);
        }
        ReleaseDC(field<HWND>(buffer, 0x60), dc);
    }
}

// 300033D0. The original uses the new width in the first vertical remainder test.
Word __stdcall BinkBufferSetScale(void* buffer, Word width, Word height) {
    if (!buffer) return 0;
    if (!width) width = screen_width_30041528;
    if (!height) height = screen_height_30041524;
    const auto width_cap = required_scale(field<Word>(buffer, 0), width, width);
    const auto caps = field<Word>(buffer, 0x38);
    const bool width_ok = (caps & width_cap) == width_cap;
    if (width_ok) field<Word>(buffer, 0x3c) = width;
    const auto height_cap = required_scale(field<Word>(buffer, 4), height, width) >> 4;
    const bool height_ok = (caps & height_cap) == height_cap;
    if (height_ok) field<Word>(buffer, 0x40) = height;
    field<Word>(buffer, 8) = field<Word>(buffer, 0x30) + field<Word>(buffer, 0x3c);
    field<Word>(buffer, 0xc) = field<Word>(buffer, 0x34) + field<Word>(buffer, 0x40);
    return width_ok && height_ok;
}

// 300034F0. Each known mode replaces only its own text and terminator.
char* __stdcall BinkBufferGetDescription(const void* buffer) {
    if (!buffer) return nullptr;
    static constexpr std::string_view names[]{
        "DirectDraw primary surface", "DIB Section", "DirectDraw YV12 overlay",
        "DirectDraw YUY2 overlay", "DirectDraw UYVY overlay", "DirectDraw YV12 off-screen surface",
        "DirectDraw YUY2 off-screen surface", "DirectDraw UYVY off-screen surface",
        "DirectDraw RGB off-screen video surface", "DirectDraw RGB off-screen system surface"
    };
    const auto mode = *reinterpret_cast<const Word*>(static_cast<const std::byte*>(buffer) + 0x7c) - 1;
    if (mode < sizeof(names) / sizeof(*names)) {
        const auto name = names[mode];
        std::memcpy(buffer_description_30041424, name.data(), name.size() + 1);
    }
    return buffer_description_30041424;
}

// 30003670. Buffer creation writes here, not to the decoder error string.
char* __stdcall BinkBufferGetError() {
    return buffer_error_30041530;
}

} // namespace bink
