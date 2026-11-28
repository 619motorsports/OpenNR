#include "layout_tiled_button.h"
#include "layout_button_shared.h"
#include "button_audio_input.h"
#include "layout_control_state.h"
#include "layout_control_list.h"
#include "layout_multiline_events.h"
#include "window_dialog_commands.h"
#include "layout_layered_methods.h"

namespace nr2003::menus {

// Main .data 007564A8..007564C7: four distinct dword-aligned slots.
// Each supplies the same "16.pbf" bytes in the native 4 + 2 + 1 load widths.
#pragma section(".data$tiled_button_suffixes", read, write)
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_first_suffix_007564a8 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_first_suffix_007564ac = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_first_suffix_007564ae = 0;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_pressed_suffix_007564b0 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_pressed_suffix_007564b4 = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_pressed_suffix_007564b6 = 0;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_hover_suffix_007564b8 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_hover_suffix_007564bc = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_hover_suffix_007564be = 0;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_disabled_suffix_007564c0 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_disabled_suffix_007564c4 = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_disabled_suffix_007564c6 = 0;

void* const layout_tiled_button_table_006f9f20[34] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_tiled_button_0060d410),
    reinterpret_cast<void*>(dispatch_button_input_0060b1a0),
    reinterpret_cast<void*>(enter_button_pointer_0060b230),
    reinterpret_cast<void*>(leave_button_pointer_0060b2a0),
    reinterpret_cast<void*>(acquire_button_control_focus_0060b200),
    reinterpret_cast<void*>(release_button_control_focus_0060b210),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_button_control_view_0060adc0),
    reinterpret_cast<void*>(refresh_button_control_0060adf0),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_button_control_0060ad80),
    reinterpret_cast<void*>(disable_button_control_0060ad50),
    reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(set_layout_control_state_00609e40),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    reinterpret_cast<void*>(multiline_focus_event_005fda30),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_child_bounds_00609f30),
    reinterpret_cast<void*>(offset_multiline_control_005fda40),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(set_control_list_parameter_0060d160),
    reinterpret_cast<void*>(append_control_list_value_0060d170),
    reinterpret_cast<void*>(remove_control_list_value_0060d250),
    reinterpret_cast<void*>(apply_tiled_button_state_0060cd60),
    reinterpret_cast<void*>(set_tiled_button_text_0060ceb0),
};
void* const layout_tiled_sprite_table_006f9c90[26] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_tiled_sprite_0060d130),
    reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(set_view_resource_order_006151b0),
    reinterpret_cast<void*>(view_resource_order_005fc7d0),
    reinterpret_cast<void*>(hide_view_resource_006151e0),
    reinterpret_cast<void*>(show_view_resource_00615200),
    reinterpret_cast<void*>(move_view_resource_006150d0),
    reinterpret_cast<void*>(view_resource_notify_005fc7e0),
    reinterpret_cast<void*>(resize_view_resource_00615140),
    reinterpret_cast<void*>(view_resource_live_005fc7f0),
    reinterpret_cast<void*>(view_resource_entry_11_005fc820),
    reinterpret_cast<void*>(view_resource_entry_12_005fc810),
    reinterpret_cast<void*>(view_resource_entry_13_005fc830),
    reinterpret_cast<void*>(view_resource_entry_14_005fc850),
    reinterpret_cast<void*>(view_resource_entry_15_005fc840),
    reinterpret_cast<void*>(view_resource_entry_16_005fc860),
    reinterpret_cast<void*>(view_resource_entry_17_005fc870),
    reinterpret_cast<void*>(view_resource_entry_18_005fc880),
    reinterpret_cast<void*>(view_resource_entry_19_005fc890),
    reinterpret_cast<void*>(view_resource_entry_20_005fc8a0),
    reinterpret_cast<void*>(draw_tiled_sprite_0060ab30),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
}
