#include "layout_bitmap_observer.h"
#include "view_object_initialize.h"
#include "../core/car_resources.h"
#include "../core/profile_series.h"
#include "view_event_graph.h"
#include "button_audio_input.h"
#include "layout_button_shared.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "view_tables.h"
#include "window_dialog_commands.h"

// === src/menus/layout_bitmap_observer.cpp ===
namespace nr2003::menus {
using pump_detail::field;

// Main 0061ACA0..0061AEC6.
void* __fastcall initialize_layout_control_0061aca0(void* control, void*, LayoutCursor* cursor) {
    initialize_layout_base_00609880(control, nullptr, cursor);
    auto* record = field<void*>(cursor, 4);
    field<void* const*>(control, 0) = layout_bitmap_observer_table_006fa978;
    field<std::uint32_t>(control, 0x1C2) = 0;
    const std::uint32_t kind = field<std::uint32_t>(record, 0x439) ? 4u : 3u;
    std::uint32_t scale = field<std::uint32_t>(record, 0x435);
    field<std::uint32_t>(control, 0x1BA) = 0;
    field<std::uint32_t>(control, 0x1BE) = 0;
    field<std::uint32_t>(control, 0x1AD) = 0;
    field<std::uint32_t>(control, 0x1B5) = 0;
    field<std::uint32_t>(control, 0x1C6) = scale;
    if (static_cast<std::int32_t>(scale) <= 0) field<std::uint32_t>(control, 0x1C6) = 1;
    std::uint32_t loaded = 0;
    auto* name = static_cast<const char*>(record) + 0x32F;
    if (*reinterpret_cast<const volatile char*>(name)) {
        if (!core::file_change_directory_005cfd14(core::file_home_directory_005cfd1a())) return control;
        if (!core::file_change_directory_005cfd14(bitmap_observer_directory_0075667c)) return control;
        core::PapyFile* file = nullptr;
        if (!core::file_open_read_005cfd0e(&file, name)) return control;
        auto* output = reinterpret_cast<void**>(static_cast<char*>(control) + 0x1B1);
        loaded = load_bitmap_observer_surface_0061aa60(output, file);
        if (loaded) {
            if (field<std::uint32_t>(record, 0x10C)) bitmap_width_0061a8c0(field<void*>(output, 0));
            if (field<std::uint32_t>(record, 0x110)) bitmap_height_0061a8d0(field<void*>(output, 0));
        }
        field<std::uint8_t>(control, 0x1B9) = 1;
        core::file_close_005cfd08(file);
    } else {
        field<std::uint8_t>(control, 0x1B9) = 0;
        loaded = allocate_tiled_surface_0061a9f0(
            reinterpret_cast<void**>(static_cast<char*>(control) + 0x1B1),
            kind, field<std::uint32_t>(record, 0x10C), field<std::uint32_t>(record, 0x110), 0);
        if (!loaded) return control;
        clear_tiled_surface_0061a9d0(field<void*>(control, 0x1B1), 0xFF000000u);
    }
    if (!loaded) return control;
    field<std::uint8_t>(control, 0x1CA) = 0;
    void* sprite = nullptr;
    if (mem_allocate_005cfce4(&sprite, 0x57) && sprite) {
        auto* bitmap = field<void*>(control, 0x1B1);
        scale = field<std::uint32_t>(control, 0x1C6);
        const auto height = static_cast<std::int32_t>(bitmap_height_0061a8d0(bitmap) * scale);
        const auto width = static_cast<std::int32_t>(bitmap_width_0061a8c0(bitmap) * scale);
        initialize_view_resource_base_00614fd0(
            sprite, nullptr,
            field<std::int32_t>(record, 0x104),
            field<std::int32_t>(record, 0x108),
            width, height, 0, 0);
        field<void* const*>(sprite, 0) = layout_bitmap_observer_sprite_table_006fa910;
        field<void*>(sprite, 0x47) = bitmap;
        field<std::uint32_t>(sprite, 0x4B) = 0;
        field<std::uint32_t>(sprite, 0x53) = scale;
        field<void*>(sprite, 0x4F) = control;
    } else {
        sprite = nullptr;
    }
    field<void*>(control, 0x1C2) = sprite;
    field<void*>(control, 0x12) = nullptr;
    if (sprite) {
        field<void*>(control, 0x12) = sprite;
        field<std::uint8_t>(control, 0x8F) = 1;
    }
    return control;
}

// Main 0061AA60..0061AA62 and 0061AC90..0061AC92.
std::uint32_t __cdecl load_bitmap_observer_surface_0061aa60(void**, void*) {
    return 0;
}

void __fastcall draw_bitmap_observer_sprite_0061ac90(void*, void*, std::uint32_t, std::uint32_t) {
}

// === src/menus/layout_bitmap_observer_routes.cpp ===
// Main 00609E60.
std::uint32_t __fastcall register_layout_allocation_00609e60(void* control, void*) {
    return register_cached_view_allocation_005fc510(field<void*>(control, 0x0A), nullptr, control);
}

// Main 005FC510.
std::uint32_t __fastcall register_cached_view_allocation_005fc510(void* view, void*, void* control) {
    return register_view_allocation_0060eac0(view, static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(control)));
}

// Main 0060EAC0.
std::uint32_t __cdecl register_view_allocation_0060eac0(void* view, std::uint32_t control) {
    if (!get_view_manager_0060ebc0()) return 0;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        add_view_allocation_event_0060f540(get_view_manager_0060ebc0(), nullptr, view, control)));
}

// Main 0060E960.
std::uint32_t __cdecl route_view_value_0060e960(std::uint32_t value) {
    if (!get_view_manager_0060ebc0()) return 0;
    view_noop_0060eef0(get_view_manager_0060ebc0(), nullptr, value);
    return 0;
}

// Main 0060E980.
std::uint32_t __cdecl current_view_value_0060e980() {
    if (!get_view_manager_0060ebc0()) return 0;
    return view_value_0060ef00(get_view_manager_0060ebc0(), nullptr);
}

// === src/menus/layout_bitmap_observer_tables.cpp ===

// This is the observer's own writable-image literal, not the profile cache path.
#pragma section(".data$bitmap_observer_path", read, write)
__declspec(allocate(".data$bitmap_observer_path")) alignas(4) const char bitmap_observer_directory_0075667c[] = "LAYOUT";

void* const layout_bitmap_observer_sprite_table_006fa910[26] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_bitmap_observer_sprite_0061b210),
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
    reinterpret_cast<void*>(draw_bitmap_observer_sprite_0061ac90),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
void* const layout_bitmap_observer_table_006fa978[29] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_bitmap_observer_0061b240),
    reinterpret_cast<void*>(dispatch_bitmap_observer_0061af40),
    reinterpret_cast<void*>(activate_bitmap_observer_0061b0f0),
    reinterpret_cast<void*>(deactivate_bitmap_observer_0061b140),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_bitmap_observer_view_0061b1f0),
    reinterpret_cast<void*>(refresh_bitmap_observer_0061af30),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_multiline_control_005fd9e0),
    reinterpret_cast<void*>(disable_multiline_control_005fd9f0),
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
};
}
