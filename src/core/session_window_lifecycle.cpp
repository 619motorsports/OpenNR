#include "session_window_lifecycle.h"
#include "game_session_lifecycle.h"
#include "application.h"
#include "game_server_track_initialize.h"
#include "task_state_exchange.h"
#include "physics/track_frame.h"
#include "graphics/main_renderer.h"
#include "menus/application_view_session.h"
#include "menus/window_services.h"

namespace nr2003::core {
extern std::uint8_t input_start_flag_00f72870[];

// Main 0060E4C0..0060E61F.
std::uint32_t __cdecl begin_session_window_0060e4c0(std::uint32_t width, std::uint32_t height,
    std::uint32_t format, std::uint32_t mode, std::uint32_t options, std::uint32_t adapter) {
    const auto saved_adapter = static_cast<volatile std::uint32_t&>(adapter);
    const auto saved_options = static_cast<volatile std::uint32_t&>(options);
    const auto saved_format = static_cast<volatile std::uint32_t&>(format);
    const auto saved_mode = *reinterpret_cast<const volatile std::uint8_t*>(&mode);
    auto saved_height = static_cast<volatile std::uint32_t&>(height);
    auto saved_width = static_cast<volatile std::uint32_t&>(width);
    std::int32_t offset;
    std::int32_t show;
    menus::ViewManager* manager;
    *reinterpret_cast<volatile std::uint8_t*>(menus::application_fullscreen_00f72871) = saved_mode;
    if (menus::configure_renderer_005d31f0(1, saved_options, saved_adapter, saved_width,
            saved_height, saved_format, 1) != 1) return 0;
    menus::configure_renderer_ec_005d34a0(0, 1);
    menus::set_renderer_100_005d3a60(1);
    if (select_session_window_mode_0060e620(saved_width, saved_height, saved_format) == nullptr) goto close_context;
    menus::set_renderer_callbacks_005d4480(reinterpret_cast<void*>(write_track_position_005f58d0),
        reinterpret_cast<void*>(nr::physics::calculate_track_coordinates_005150fa),
        reinterpret_cast<void*>(convert_track_position_0051370a));
    menus::begin_renderer_e8_005d40c0();
    if (load_session_window_images_0060e6b0() != 1) goto close_context;
    if (menus::begin_resource_manager_00612ac0() == 0) goto reset_renderer;
    if (menus::get_view_manager_0060ebc0() == nullptr) goto end_resources;
    manager = menus::get_view_manager_0060ebc0();
    if (menus::select_view_mode_0060edd0(manager, nullptr, saved_width, saved_height, saved_format) == 0) goto end_resources;
    if (static_cast<std::uint8_t>(saved_options) == 0) {
        saved_height += 30;
        saved_width += 30;
    }
    offset = static_cast<std::uint8_t>(saved_options) == 0 ? -30 : 0;
    if (menus::begin_foreground_input_006197d0(game_foreground_view_00f75168, nullptr, offset, offset,
            static_cast<std::int32_t>(saved_width), static_cast<std::int32_t>(saved_height), 3) == 0) goto end_resources;
    if (menus::begin_view_event_rings_0061a5d0() == 0) goto end_foreground;
    *reinterpret_cast<volatile std::uint8_t*>(menus::view_draw_enabled_00f72869) = 0;
    if (menus::begin_window_dialogs_00603df0() == 0) goto end_events;
    show = show_mode_005f50d0();
    if (static_cast<std::uint8_t>(saved_options) == 0 && (show == 6 || show == 2 || show == 7))
        ::ShowWindow(main_window_005f50b0(), 6);
    *reinterpret_cast<volatile std::uint8_t*>(input_start_flag_00f72870) = 1;
    *reinterpret_cast<volatile std::uint8_t*>(menus::view_draw_enabled_00f72869) = 1;
    return 1;

end_events:
    menus::end_view_event_rings_0061a610();
end_foreground:
    menus::end_foreground_input_00619830(game_foreground_view_00f75168, nullptr);
end_resources:
    menus::end_resource_manager_00612ad0();
reset_renderer:
    menus::reset_renderer_005d36c0();
close_context:
    menus::close_renderer_context_005d33e0();
    return 0;
}

// Main 0060E7C0..0060E7F3.
void __cdecl end_session_window_0060e7c0() {
    *reinterpret_cast<volatile std::uint8_t*>(input_start_flag_00f72870) = 0;
    menus::end_window_dialogs_00603ed0();
    menus::end_foreground_input_00619830(game_foreground_view_00f75168, nullptr);
    menus::cleanup_view_manager_0060ec50();
    menus::end_primary_registry_00611980();
    menus::end_view_event_rings_0061a610();
    menus::end_resource_manager_00612ad0();
    release_session_window_images_0060e800();
    menus::close_renderer_context_005d33e0();
}
}
