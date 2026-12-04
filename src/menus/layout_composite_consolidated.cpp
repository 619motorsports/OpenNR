#include "layout_composite_button.h"
#include "view_object_initialize.h"
#include "application_profile.h"
#include "layout_composite_sprite_methods.h"
#include "layout_button_shared.h"
#include "button_audio_input.h"
#include "layout_control_state.h"
#include "layout_control_list.h"
#include "layout_multiline_events.h"
#include "window_dialog_commands.h"

// === src/menus/layout_composite_sprite.cpp ===
namespace nr2003::menus {
using pump_detail::field;

// Main 0060A760.
void* __fastcall initialize_bitmap_text_sprite_0060a760(void* sprite, void*,
    std::uint32_t x, std::uint32_t y, std::uint32_t offset_x, std::uint32_t offset_y,
    std::uint32_t mode, std::uint32_t identifier, void* bitmap) {
    initialize_view_resource_base_00614fd0(sprite, nullptr, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), 0, 0, 0, 0);
    initialize_layout_bitmap_sprite_00615880(static_cast<char*>(sprite) + 0x47, nullptr,
        x, y, 0, 0, bitmap);
    initialize_layered_text_00616830(static_cast<char*>(sprite) + 0x137, nullptr,
        static_cast<std::int32_t>(x + offset_x), static_cast<std::int32_t>(y + offset_y), 6, mode, identifier);
    field<std::uint32_t>(sprite, 0x1ba) = offset_x;
    field<std::uint32_t>(sprite, 0x1be) = offset_y;
    field<void* const*>(sprite, 0) = layout_bitmap_text_sprite_table_006f9c28;
    merge_composite_bounds_0060a920(sprite, nullptr);
    return sprite;
}

// Main 0060A920.
std::uint32_t __fastcall merge_composite_bounds_0060a920(void* sprite, void*) {
    const auto left = field<std::uint32_t>(sprite, 0x4f);
    const auto top = field<std::uint32_t>(sprite, 0x53);
    const auto right = field<std::uint32_t>(sprite, 0x57);
    const auto bottom = field<std::uint32_t>(sprite, 0x5b);
    auto* text = static_cast<char*>(sprite) + 0x137;
    auto* table = field<const volatile std::uintptr_t*>(text, 0);
    reinterpret_cast<void(__thiscall*)(void*)>(table[0x68 / 4])(text);
    const auto text_left = field<std::uint32_t>(sprite, 0x13f);
    const auto text_top = field<std::uint32_t>(sprite, 0x143);
    const auto text_right = field<std::uint32_t>(sprite, 0x147);
    const auto text_bottom = field<std::uint32_t>(sprite, 0x14b);
    field<std::uint32_t>(sprite, 8) = left;
    field<std::uint32_t>(sprite, 12) = top;
    field<std::uint32_t>(sprite, 16) = right;
    field<std::uint32_t>(sprite, 20) = bottom;
    if (static_cast<std::int32_t>(text_left) < static_cast<std::int32_t>(left)) field<std::uint32_t>(sprite, 8) = text_left;
    if (static_cast<std::int32_t>(text_top) < static_cast<std::int32_t>(top)) field<std::uint32_t>(sprite, 12) = text_top;
    if (static_cast<std::int32_t>(text_right) > static_cast<std::int32_t>(right)) field<std::uint32_t>(sprite, 16) = text_right;
    if (static_cast<std::int32_t>(text_bottom) > static_cast<std::int32_t>(bottom)) field<std::uint32_t>(sprite, 20) = text_bottom;
    return text_bottom;
}

// Main 0060A840.
std::uint32_t __fastcall replace_composite_bitmap_0060a840(void* sprite, void*, void* bitmap) {
    auto* image = static_cast<char*>(sprite) + 0x47;
    if (field<void*>(sprite, 0x8e) != bitmap) {
        auto* table = field<const volatile std::uintptr_t*>(image, 0);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(image);
        auto* resize_table = field<const volatile std::uintptr_t*>(image, 0);
        field<void*>(image, 0x47) = bitmap;
        const auto height = bitmap_height_0061a8d0(bitmap);
        const auto width = bitmap_width_0061a8c0(bitmap);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(resize_table[0x24 / 4])(image, width, height);
        table = field<const volatile std::uintptr_t*>(image, 0);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(image);
    }
    return merge_composite_bounds_0060a920(sprite, nullptr);
}

// Main 0060A8A0.
std::uint32_t __fastcall set_composite_text_layer_0060a8a0(void* sprite, void*,
    std::uint32_t layer, std::uint32_t x, std::uint32_t y, const char* font, std::uint32_t color) {
    set_text_layer_00616b20(static_cast<char*>(sprite) + 0x137, nullptr, layer, x, y, font, color);
    return merge_composite_bounds_0060a920(sprite, nullptr);
}

// Main 0060A8F0.
std::uint32_t __fastcall set_composite_layer_color_0060a8f0(void* sprite, void*, std::uint32_t layer, std::uint32_t color) {
    set_text_layer_color_00616bf0(static_cast<char*>(sprite) + 0x137, nullptr, layer, color);
    return 0;
}
}

// === src/menus/layout_composite_sprite_table.cpp ===
namespace nr2003::menus {
void* const layout_bitmap_text_sprite_table_006f9c28[26] = {
    reinterpret_cast<void*>(bitmap_text_sprite_ready_0060d0a0),
    reinterpret_cast<void*>(destroy_bitmap_text_sprite_0060d100),
    reinterpret_cast<void*>(invalidate_bitmap_text_sprite_0060cf80),
    reinterpret_cast<void*>(set_bitmap_text_sprite_order_0060cfb0),
    reinterpret_cast<void*>(bitmap_text_sprite_order_0060cfe0),
    reinterpret_cast<void*>(hide_bitmap_text_sprite_0060cff0),
    reinterpret_cast<void*>(show_bitmap_text_sprite_0060d020),
    reinterpret_cast<void*>(move_bitmap_text_sprite_0060d050),
    reinterpret_cast<void*>(view_resource_notify_005fc7e0),
    reinterpret_cast<void*>(resize_view_resource_00615140),
    reinterpret_cast<void*>(bitmap_text_sprite_live_0060d0d0),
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
    reinterpret_cast<void*>(draw_bitmap_text_sprite_0060a810),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
}

// === src/menus/layout_composite_button_table.cpp ===
namespace nr2003::menus {
void* const layout_composite_button_table_006f9e90[35] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_composite_button_0060d3e0),
    reinterpret_cast<void*>(dispatch_button_input_0060b1a0),
    reinterpret_cast<void*>(enter_button_pointer_0060b230),
    reinterpret_cast<void*>(leave_button_pointer_0060b2a0),
    reinterpret_cast<void*>(acquire_button_control_focus_0060b200),
    reinterpret_cast<void*>(release_button_control_focus_0060b210),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_button_control_view_0060adc0),
    reinterpret_cast<void*>(refresh_button_control_0060adf0),
    reinterpret_cast<void*>(set_composite_button_checked_0060d390),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(composite_button_payload_0060d3b0),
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
    reinterpret_cast<void*>(apply_composite_button_state_0060c4e0),
    reinterpret_cast<void*>(composite_button_checked_0060d3d0),
    reinterpret_cast<void*>(set_composite_button_text_0060ce90),
};
}
