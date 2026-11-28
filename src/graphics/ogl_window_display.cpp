#include "ogl_reset_window.h"
#include "ogl_restore_display.h"
#include "ogl_window_display_state.h"
#include "ogl_framebuffer.h"

#pragma optimize("", off)
namespace nr::graphics {

alignas(4) std::uint8_t ogl_window_display_state_10075c90[0xb8]{};

// rend_ogl.dll 10009DB0..10009E8B. Keep ignored rectangle failure and both original mode samples.
void __thiscall OglWindowResetView::reset_10009db0() {
    auto position = &SetWindowPos;
    const auto first_mode = ogl_frame_field<std::uint8_t>(this, 0x7C) != 0 ? 1u : 0u;
    const auto first_flags = ((0u - first_mode) & 6u) + 2u;
    const auto first_order = reinterpret_cast<HWND>(first_mode - 2u);
    const auto first_window = ogl_configuration_window_10079e8c;
    position(first_window, first_order, 0, 0, 640, 480, first_flags);
    alignas(4) std::uint8_t rectangle[16];
    const auto client_window = ogl_configuration_window_10079e8c;
    GetClientRect(client_window, reinterpret_cast<RECT*>(rectangle));
    const auto second_mode = ogl_frame_field<std::uint8_t>(this, 0x7C) != 0 ? 1u : 0u;
    const auto top = ogl_frame_field<std::uint32_t>(rectangle, 4);
    const auto second_flags = ((0u - second_mode) & 6u) + 2u;
    const auto bottom = ogl_frame_field<std::uint32_t>(rectangle, 12);
    const auto left = ogl_frame_field<std::uint32_t>(rectangle, 0);
    const auto height = top - bottom + 960u;
    const auto right = ogl_frame_field<std::uint32_t>(rectangle, 8);
    const auto width = left - right + 1280u;
    const auto second_order = reinterpret_cast<HWND>(second_mode - 2u);
    const auto second_window = ogl_configuration_window_10079e8c;
    position(second_window, second_order, 0, 0, static_cast<int>(width), static_cast<int>(height), second_flags);
    if (ChangeDisplaySettingsA(nullptr, 0) == 0) ogl_frame_field<std::uint8_t>(this, 0xBE) = 0;
    auto flush = &RegFlushKey;
    flush(reinterpret_cast<HKEY>(0x80000000u));
    flush(reinterpret_cast<HKEY>(0x80000001u));
    flush(reinterpret_cast<HKEY>(0x80000002u));
    flush(reinterpret_cast<HKEY>(0x80000003u));
    ogl_frame_field<std::uint8_t>(ogl_window_display_state_10075c90, 0xB5) = 1;
}

// rend_ogl.dll 10009E90..10009FC6. The original ignores this and captures the global renderer mode first.
void __thiscall OglDisplayRestoreView::restore_display_10009e90() {
    const auto renderer = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
    const auto mode = ogl_frame_field<std::uint8_t>(renderer, 0x7C) != 0 ? 1u : 0u;
    const auto desktop = GetDesktopWindow();
    std::uint32_t desktop_width = 0, desktop_height = 0;
    alignas(4) std::uint8_t rectangle[16];
    if (desktop != nullptr && GetWindowRect(desktop, reinterpret_cast<RECT*>(rectangle)) != 0) {
        const auto right = ogl_frame_field<std::uint32_t>(rectangle, 8);
        const auto left = ogl_frame_field<std::uint32_t>(rectangle, 0);
        const auto bottom = ogl_frame_field<std::uint32_t>(rectangle, 12);
        const auto top = ogl_frame_field<std::uint32_t>(rectangle, 4);
        desktop_width = right - left;
        desktop_height = bottom - top;
    }
    if ((desktop_width == ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0x8C) &&
        desktop_height == ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0x90)) || mode == 0) {
        ogl_frame_field<std::uint8_t>(ogl_window_display_state_10075c90, 0xB4) = 1;
    } else {
        const auto changed = ChangeDisplaySettingsA(reinterpret_cast<DEVMODEA*>(
            ogl_window_display_state_10075c90 + 0x20), 4);
        ogl_frame_field<std::uint8_t>(ogl_window_display_state_10075c90, 0xB4) = changed == 0 ? 1 : 0;
    }
    const auto flags = ((0u - mode) & 6u) + 2u;
    const auto first_height = ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0);
    const auto order = reinterpret_cast<HWND>(mode - 2u);
    const auto first_width = ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0x14);
    auto position = &SetWindowPos;
    const auto first_window = ogl_configuration_window_10079e8c;
    position(first_window, order, 0, 0, static_cast<int>(first_width), static_cast<int>(first_height), flags);
    const auto client_window = ogl_configuration_window_10079e8c;
    GetClientRect(client_window, reinterpret_cast<RECT*>(rectangle));
    const auto left = ogl_frame_field<std::uint32_t>(rectangle, 0);
    const auto right = ogl_frame_field<std::uint32_t>(rectangle, 8);
    const auto width_one = ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0x14);
    auto width = left - right;
    const auto bottom = ogl_frame_field<std::uint32_t>(rectangle, 12);
    width += width_one;
    const auto top = ogl_frame_field<std::uint32_t>(rectangle, 4);
    auto height = top - bottom;
    height += ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0);
    height += ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0);
    width += ogl_frame_field<std::uint32_t>(ogl_window_display_state_10075c90, 0x14);
    const auto second_window = ogl_configuration_window_10079e8c;
    position(second_window, order, 0, 0, static_cast<int>(width), static_cast<int>(height), flags);
    auto flush = &RegFlushKey;
    flush(reinterpret_cast<HKEY>(0x80000000u));
    flush(reinterpret_cast<HKEY>(0x80000001u));
    flush(reinterpret_cast<HKEY>(0x80000002u));
    flush(reinterpret_cast<HKEY>(0x80000003u));
    ogl_frame_field<std::uint8_t>(ogl_window_display_state_10075c90, 0xB5) = 1;
}
}
#pragma optimize("", on)
