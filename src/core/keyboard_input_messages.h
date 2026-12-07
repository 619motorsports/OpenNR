#pragma once
#include "../platform/ptr32.h"

#include "input_key_transitions.h"
#include "network/rts_ring.h"
#include "runtime/rts.h"

namespace nr2003::input {

// Main 005D03B0 / Server 005CFEC0. The ring reads from a persistent word.
inline void enqueue_key_event(void* ring, const volatile std::uint32_t& modifiers,
    volatile std::uint32_t& scratch, std::uint32_t code) {
    if (ringbufAvail(ring) > 0) {
        scratch = modifiers | code;
        ringbufWrite(ring, 1, const_cast<const std::uint32_t*>(&scratch));
    }
}

// Main 005D0060 / Server 005CFB70 read only the low byte of the key word.
template <typename Keyboard>
bool key_is_down(std::uint32_t key) {
    return (*reinterpret_cast<const volatile std::uint8_t*>(&Keyboard::keys[key]) & 1u) != 0;
}

template <typename Keyboard>
bool handle_key_message(UINT message, WPARAM key, LPARAM key_data) {
    const auto flags = static_cast<std::uint32_t>(key_data);
    const bool extended = (flags & 0x01000000u) != 0;
    const bool down = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
    switch (key) {
    case VK_SHIFT:
        // A right Shift message is consumed without a key transition.
        switch ((flags >> 16) & 0xffu) {
        case 0x2a: Keyboard::update_key(message, VK_SHIFT); return true;
        case 0x36: return true;
        default: return false;
        }
    case VK_CONTROL:
        Keyboard::update_key(message, extended ? 0xc1 : VK_CONTROL);
        return true;
    case VK_MENU:
        Keyboard::update_key(message, extended ? 0xc2 : VK_MENU);
        return true;
    case VK_RETURN:
        Keyboard::update_key(message, extended ? 0xbe : VK_RETURN);
        return true;
    case VK_PAUSE:
    case VK_CLEAR:
    case VK_INSERT:
    case VK_DELETE: {
        auto code = static_cast<std::uint32_t>(key);
        if (!extended && key == VK_INSERT) code = 0xb8;
        if (!extended && key == VK_DELETE) code = 0xb9;
        Keyboard::update_key(message, code);
        if (down) Keyboard::enqueue(static_cast<std::uint32_t>(key) << 8);
        return true;
    }
    case VK_SNAPSHOT:
    case VK_LWIN:
    case VK_RWIN:
        Keyboard::press(static_cast<std::uint32_t>(key));
        Keyboard::release(static_cast<std::uint32_t>(key));
        if (key == VK_SNAPSHOT && !down) Keyboard::enqueue(VK_SNAPSHOT << 8);
        return true;
    default:
        break;
    }

    if (key >= VK_PRIOR && key <= VK_DOWN) {
        // The extended table is 21–28, the keypad table B0–B7.
        const auto navigation = static_cast<std::uint32_t>(key);
        Keyboard::update_key(message, extended ? navigation : navigation + 0x8f);
        if (down) Keyboard::enqueue(navigation << 8);
        return true;
    }
    if (key >= VK_F1 && key <= VK_F16) {
        const auto code = static_cast<std::uint32_t>(key) + 0x55;
        Keyboard::update_key(message, code);
        if (down) Keyboard::enqueue(code << 8);
        return true;
    }

    // Only the table index truncates wParam; special-key comparisons above do not.
    std::uint32_t code = virtual_key_codes[static_cast<std::uint8_t>(key)];
    if (code == 0) code = Keyboard::name_key(key, key_data);
    if (code == 0) return false;
    Keyboard::update_key(message, code);
    return true;
}

// The 389 instructions and jump table have the same control flow after rebasing.
// The absolute bindings and all mutable state still belong to their own image.
template <typename Keyboard, typename Previous>
LRESULT keyboard_callback(HWND window, UINT message, WPARAM wparam, LPARAM lparam,
    WNDPROC self, volatile Previous& previous) {
    switch (message) {
    case WM_DESTROY:
        if ((GetWindowLongA(window, GWL_STYLE) & WS_CHILD) == 0) break;
        [[fallthrough]];
    case WM_NCDESTROY:
        if (GetWindowLongA(window, GWL_WNDPROC) == static_cast<LONG>(nr::platform::ptr_to_u32(self))) {
            SetWindowLongA(window, GWL_WNDPROC, static_cast<LONG>(previous));
            const auto result = CallWindowProcA(reinterpret_cast<WNDPROC>(previous), window, message, wparam, lparam);
            previous = 0;
            return result;
        }
        break;
    case WM_CHAR:
    case WM_SYSCHAR:
        if (wparam == VK_TAB) {
            const bool shift = key_is_down<Keyboard>(VK_SHIFT) || key_is_down<Keyboard>(0xc0);
            Keyboard::enqueue(shift ? 0xbf00 : VK_TAB);
            return 0;
        }
        if (wparam >= 1 && wparam <= 0xff) {
            Keyboard::enqueue(static_cast<std::uint32_t>(wparam));
            return 0;
        }
        break;
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP: {
        const bool handled = handle_key_message<Keyboard>(message, wparam, lparam);
        // Check the chord after processing the key, even when it was not mapped.
        if ((key_is_down<Keyboard>(VK_CONTROL) || key_is_down<Keyboard>(0xc1)) &&
            (key_is_down<Keyboard>(VK_MENU) || key_is_down<Keyboard>(0xc2)) &&
            (key_is_down<Keyboard>(0xb9) || key_is_down<Keyboard>(VK_DELETE))) {
            PapyExitProcess(50, false);
        }
        if (handled) return 0;
        break;
    }
    default:
        break;
    }

    if (const auto saved = previous) {
        return CallWindowProcA(reinterpret_cast<WNDPROC>(saved), window, message, wparam, lparam);
    }
    return 0;
}
}
