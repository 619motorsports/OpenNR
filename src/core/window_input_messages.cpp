#include "window_input_startup.h"
#include "window_input_messages.h"
#include "platform_input_sdl3.h"
#include "graphics/main_renderer.h"
#include "menus/view_event_graph.h"
#include "menus/window_services.h"

namespace nr2003::core {

extern std::uint8_t game_foreground_view_00f75168[];
extern volatile std::int32_t input_wheel_remainder_00f7289c;

namespace {
struct MainWindowInput {
    static constexpr auto view = menus::get_view_manager_0060ebc0;
    static constexpr auto clear_keys = menus::clear_profile_input_005d0050;
    static constexpr auto disable_renderer = menus::renderer_flag_off_005d3350;

    static void on_activate_app(bool active) {
        sdl3_input::set_app_focused(active);
    }

    static std::int32_t pointer_x() {
        return menus::scaled_pointer_x_00619ab0(game_foreground_view_00f75168, nullptr);
    }

    static std::int32_t pointer_y() {
        return menus::scaled_pointer_y_00619af0(game_foreground_view_00f75168, nullptr);
    }
};
}

// Main 0060FE10.
LRESULT CALLBACK input_outer_callback_0060fe10(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    const input::WindowInputState state{*reinterpret_cast<volatile LONG*>(input_outer_previous_00f72818),
        window_input_byte(input_start_flag_00f72870), window_input_byte(menus::view_draw_enabled_00f72869),
        window_input_byte(menus::view_draw_active_00f7286a), menus::view_flag_00f72884,
        *menus::view_draw_countdown_00f7286c, input_wheel_remainder_00f7289c,
        game_foreground_view_00f75168, menus::foreground_input_ring_00f75154};
    return input::dispatch_window_input<MainWindowInput>(state, input_outer_callback_0060fe10, hwnd, message, wparam, lparam);
}

}
