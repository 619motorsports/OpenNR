#pragma once
#include "core/application.h"
#include "core/task_scheduler.h"
#include "menus/application_profile.h"
#include "menus/view_manager_pump.h"
#include "menus/view_registry_finalizers.h"
#include "network/session_queues.h"

namespace nr2003::core {
using menus::registry_overlay_ready_007564d0;
using menus::registry_overlay_guard_007564d1;
using menus::pending_view_overlay_007564d4;
using menus::registry_overlay_width_00f72874;
using menus::registry_overlay_height_00f72878;
using menus::view_overlay_message_00f72888;
using menus::view_overlay_active_message_00f7288c;
using menus::profile_input_keys_00f5cd90;
using menus::profile_input_buttons_00f5d1ac;
using menus::profile_input_flag_00f5d1a8;
using menus::profile_input_ring_00f5d194;
using menus::clear_profile_input_state_005cfff0;
using network::ring_init_005cff00;

LRESULT CALLBACK input_outer_callback_0060fe10(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK input_keyboard_callback_005d1320(HWND, UINT, WPARAM, LPARAM);
extern std::uint8_t input_outer_previous_00f72818[];
extern std::uint8_t input_start_flag_00f72870[];
extern std::uint8_t input_previous_class_cursor_00f72890[];
extern std::uint8_t input_previous_class_icon_00f72894[];
extern std::uint8_t input_icon_00f72898[];
extern std::uint8_t input_previous_event_00f5c988[];
extern std::uint8_t input_signal_00f5d1b0[];
extern std::uint8_t input_ring_storage_00f5d1b8[];
extern std::uint8_t input_active_00f5d1f8[];
extern std::uint8_t input_keyboard_previous_00f5d4f4[];

__declspec(noinline) void __cdecl configure_window_input_0060e300(std::uint32_t, std::uint32_t, std::uint32_t);
__declspec(noinline) void __cdecl begin_keyboard_input_005cff90();
__declspec(noinline) void __cdecl end_keyboard_input_005cffe0();
__declspec(noinline) void __cdecl install_keyboard_input_005d1260();
__declspec(noinline) void __cdecl restore_keyboard_input_005d12e0();
__declspec(noinline) std::uint32_t __cdecl press_input_key_005d0230(std::uint32_t);
__declspec(noinline) std::uint32_t __cdecl release_input_key_005d0320(std::uint32_t);

inline volatile std::uint32_t& window_input_word(void* address) {
    return *reinterpret_cast<volatile std::uint32_t*>(address);
}
inline volatile std::uint8_t& window_input_byte(void* address) {
    return *reinterpret_cast<volatile std::uint8_t*>(address);
}
}
