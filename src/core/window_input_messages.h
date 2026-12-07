#pragma once
#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"

#include <cstdint>
#include <cstring>
#include <windows.h>
#include "network/rts_ring.h"

namespace nr2003::input {

std::int32_t __cdecl project_window_coordinate(std::uint32_t coordinate, float scale);

struct PointerEvent {
    std::uint32_t message;
    std::int32_t x, y;
    std::uint32_t button, edge;
};
NR_ASSERT_LAYOUT_32((sizeof(PointerEvent) == 0x14), "");

inline std::int32_t pointer_position(const void* input, std::size_t offset) {
    std::int32_t position;
    std::memcpy(&position, static_cast<const std::uint8_t*>(input) + offset, sizeof(position));
    return position;
}

inline void queue_pointer_event(void* ring, const volatile std::uint8_t* pointer, const PointerEvent& packet) {
    if (!pointer[0x2b] && ::ringbufAvail(ring) > 0) ::ringbufWrite(ring, 1, &packet);
}

struct WindowInputState {
    volatile LONG& previous;
    const volatile std::uint8_t& enabled;
    volatile std::uint8_t& draw, &drawing, &left_button;
    volatile std::int32_t& draw_countdown, &wheel;
    const volatile std::uint8_t* pointer;
    void* ring;
};

// Main 0060FE10 / Server 0060F920. The dispatch and packet fields match.
template <typename Window>
LRESULT dispatch_window_input(const WindowInputState& state, WNDPROC current,
                              HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    const auto forward = [&](HWND target) {
        return CallWindowProcA(reinterpret_cast<WNDPROC>(state.previous), target, message, wparam, lparam);
    };
    const auto pointer_allowed = [&] { return !state.pointer[0x2c] && !state.pointer[0x2b]; };
    const auto mouse_button = [&](std::uint32_t button, std::uint32_t edge) {
        if (!pointer_allowed()) return;
        const float x_scale = Window::view()->value_1e;
        const float y_scale = Window::view()->value_22;
        const auto x_origin = Window::view()->value_26;
        const auto position = static_cast<std::uint32_t>(lparam);
        const PointerEvent packet{0xb0c, project_window_coordinate(LOWORD(position) - x_origin, x_scale),
            project_window_coordinate(HIWORD(position), y_scale), button, edge};
        queue_pointer_event(state.ring, state.pointer, packet);
    };

    switch (message) {
    case 0xd81:
        if (wparam) {
            while (ShowCursor(TRUE) < 0) {}
        } else {
            while (ShowCursor(FALSE) >= 0) {}
        }
        return 1;
    case 0xd82: {
        HCURSOR hcursor = reinterpret_cast<HCURSOR>(lparam);
        if (!hcursor) hcursor = LoadCursorA(nullptr, IDC_ARROW);
        SetClassLongA(hwnd, GCL_HCURSOR, static_cast<LONG>(nr::platform::ptr_to_u32(hcursor)));
        SetCursor(hcursor);
        POINT cursor;
        GetCursorPos(&cursor);
        SetCursorPos(static_cast<LONG>(static_cast<DWORD>(cursor.x) + 1), cursor.y);
        SetCursorPos(cursor.x, cursor.y);
        return 1;
    }
    case 0xd88: reinterpret_cast<void (__cdecl*)()>(lparam)(); return 1;
    default: break;
    }
    if (!state.enabled) return forward(hwnd);

    switch (message) {
    case WM_CLOSE:
        if (Window::view()) Window::view()->flag_12 = 1;
        return 0;
    case WM_ACTIVATE:
        return forward(hwnd);
    case WM_ACTIVATEAPP:
        if (wparam) {
            Window::clear_keys();
            Window::on_activate_app(true);
            state.draw = 1;
            state.draw_countdown = 10;
        } else {
            Window::on_activate_app(false);
            state.draw = 0;
            while (state.drawing) Sleep(5);
            Window::disable_renderer();
        }
        return forward(hwnd);
    case WM_NCDESTROY:
        if (GetWindowLongA(hwnd, GWL_WNDPROC) == static_cast<LONG>(nr::platform::ptr_to_u32(current))) {
            SetWindowLongA(hwnd, GWL_WNDPROC, static_cast<LONG>(state.previous));
            const auto result = forward(hwnd);
            state.previous = 0;
            return result;
        }
        return 0;
    case WM_LBUTTONDOWN: mouse_button(1, 2); state.left_button = 1; return 0;
    case WM_LBUTTONUP: mouse_button(1, 4); state.left_button = 0; return 0;
    case WM_RBUTTONDOWN: mouse_button(2, 8); return 0;
    case WM_RBUTTONUP: mouse_button(2, 16); return 0;
    case WM_MOUSEWHEEL: {
        const auto delta = static_cast<std::int16_t>(HIWORD(wparam));
        const auto accumulated = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.wheel) - delta);
        state.wheel = accumulated;
        if (accumulated != INT32_MIN && (accumulated >= WHEEL_DELTA || accumulated <= -WHEEL_DELTA)) {
            const auto clicks = accumulated / WHEEL_DELTA;
            state.wheel = accumulated % WHEEL_DELTA;
            if (pointer_allowed()) {
                const auto x = Window::pointer_x();
                const auto y = Window::pointer_y();
                const PointerEvent packet{0xb0c, x, y, 4, clicks < 0 ? 0x20u : 0x40u};
                queue_pointer_event(state.ring, state.pointer, packet);
            }
        }
        return forward(hwnd);
    }
    case WM_HOTKEY: return 1;
    default: return forward(hwnd);
    }
}

}
