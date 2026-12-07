#include "../platform/ptr32.h"
#include "layout_repeat_values.h"
#include "application_profile.h"
#include "layout_repeat_button.h"
#include "menu_voice_lifecycle.h"
#include <intrin.h>
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "resource_objects.h"
#include "window_dialog_commands.h"

// === src/menus/layout_repeat_values.cpp ===
namespace nr2003::menus {
namespace {
void update_repeat_bitmap_extents(void* res, std::int32_t& max_w, std::int32_t& max_h) {
    if (!res) return;
    void* bmp = pump_detail::field<void*>(res, 0xC);
    const auto w = static_cast<std::int32_t>(bitmap_width_0061a8c0(bmp));
    if (max_w < w) max_w = w;
    const auto h = static_cast<std::int32_t>(bitmap_height_0061a8d0(bmp));
    if (max_h < h) max_h = h;
}
}

// Main 005FF0B0..005FF3A8 initializes a repeat button from explicit parameters.
void* __fastcall initialize_repeat_button_values_005ff0b0(
    void* control, void*, const char* a0, std::uint32_t a1, std::uint32_t a2,
    std::uint32_t x, std::uint32_t y, std::uint32_t a5, std::uint32_t direction,
    std::uint32_t min_val, std::uint32_t max_val, std::uint32_t step,
    const char* bmp0, const char* bmp1, const char* bmp2, const char* bmp3) {
    using pump_detail::field;
    initialize_multiline_base_005fdb60(control, nullptr, a0, a1, a2, x, y, a5);
    field<void*>(control, 0x1B2) = static_cast<std::uint8_t*>(control) + 0x12;
    field<std::uint32_t>(control, 0x1BE) = min_val;
    field<std::uint32_t>(control, 0x1B6) = min_val;
    field<std::uint32_t>(control, 0x1C2) = max_val;
    field<void* const*>(control, 0) = layout_repeat_button_table_006f92a0;
    field<std::uint8_t>(control, 0x16) = 0;
    field<std::uint32_t>(control, 0x1CB) = direction;
    field<std::uint32_t>(control, 0x1C7) = 10;
    std::int32_t signed_step = step ? static_cast<std::int32_t>(step) : 1;
    if (!direction) signed_step = -signed_step;
    field<std::int32_t>(control, 0x1BA) = signed_step;
    field<std::uint8_t>(control, 0x1C6) = 0;

    void* res0 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, bmp0);
    field<void*>(control, 0x1CF) = res0;
    void* res1 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, bmp1);
    field<void*>(control, 0x1D3) = res1;
    void* res2 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, bmp2);
    field<void*>(control, 0x1D7) = res2;
    void* res3 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, bmp3);
    field<void*>(control, 0x1DB) = res3;

    std::int32_t max_w = 0;
    std::int32_t max_h = 0;
    update_repeat_bitmap_extents(res0, max_w, max_h);
    update_repeat_bitmap_extents(res1, max_w, max_h);
    update_repeat_bitmap_extents(res2, max_w, max_h);
    update_repeat_bitmap_extents(res3, max_w, max_h);

    if (res0) {
        void* allocated = nullptr;
        void* sprite = nullptr;
        if (mem_allocate_005cfce4(&allocated, 0x4B) && allocated) {
            sprite = initialize_repeat_button_sprite_005fed20(
                allocated, nullptr, x, y,
                nr::platform::ptr_to_u32(res0),
                static_cast<std::uint32_t>(max_w),
                static_cast<std::uint32_t>(max_h));
        }
        field<void*>(control, 0x12) = sprite;
        if (sprite) field<std::uint8_t>(control, 0x16) = 1;
    }

    if (!field<std::uint8_t>(control, 0x16)) {
        if (res0) resource_manager_00611db0()->release_00612950(res0);
        if (res1) resource_manager_00611db0()->release_00612950(res1);
        if (res2) resource_manager_00611db0()->release_00612950(res2);
        if (res3) resource_manager_00611db0()->release_00612950(res3);
        field<void*>(control, 0x1CF) = nullptr;
        field<void*>(control, 0x1D3) = nullptr;
        field<void*>(control, 0x1D7) = nullptr;
        field<void*>(control, 0x1DB) = nullptr;
    }
    return control;
}
}

// === src/menus/layout_repeat_button.cpp ===
namespace nr2003::menus {
using pump_detail::field;
namespace {
void __cdecl release_repeat_resource(void* resource) {
    resource_manager_00611db0()->release_00612950(resource);
}
}
__declspec(noinline) void* __fastcall initialize_repeat_button_sprite_005fed20(void* sprite, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t resource, std::uint32_t width, std::uint32_t height) {
    initialize_view_resource_base_00614fd0(sprite, nullptr, x, y, width, height, 0, 0);
    field<void* const*>(sprite, 0) = layout_repeat_button_sprite_table_006f9238;
    field<std::uint32_t>(sprite, 0x47) = resource;
    return sprite;
}
__declspec(noinline) void __fastcall dispose_repeat_button_005ff3b0(void* control, void*) {
    auto* original = control;
    auto* resource = field<void*>(original, 0x1d3);
    field<void* const*>(original, 0) = layout_repeat_button_table_006f92a0;
    if (resource) release_repeat_resource(resource);
    resource = field<void*>(original, 0x1d7);
    if (resource) release_repeat_resource(resource);
    resource = field<void*>(original, 0x1cf);
    if (resource) release_repeat_resource(resource);
    resource = field<void*>(original, 0x1db);
    if (resource) release_repeat_resource(resource);
    auto* child = field<void*>(original, 0x12);
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
    }
    field<void*>(original, 0x1d3) = nullptr;
    field<void*>(original, 0x1d7) = nullptr;
    field<void*>(original, 0x1cf) = nullptr;
    field<void*>(original, 0x1db) = nullptr;
    field<void*>(original, 0x12) = nullptr;
    field<std::uint8_t>(original, 0x16) = 0;
    dispose_multiline_base_005fdbe0(original, nullptr);
}
__declspec(noinline) std::uint32_t __fastcall apply_repeat_button_bitmap_005ff590(void* control, void*) {
    const auto pressed = field<std::uint8_t>(control, 0x1c6);
    const auto hovered = field<std::uint8_t>(control, 8);
    const auto index = static_cast<std::uint32_t>(pressed) * 2u | hovered;
    std::uint32_t resource = 0;
    switch (index) {
    case 0: case 2: resource = field<std::uint32_t>(control, 0x1cf); break;
    case 1: resource = field<std::uint32_t>(control, 0x1d7); break;
    case 3: resource = field<std::uint32_t>(control, 0x1d3); break;
    }
    const auto visible = field<std::uint8_t>(control, 0x8f);
    auto result = (index & 0xffffff00u) | visible;
    if (!visible) {
        result = field<std::uint32_t>(control, 0x1db);
        if (result) resource = result;
    }
    if (!resource) return result;
    const auto slot = field<std::uint32_t>(control, 0x1b2);
    auto* child = field<void*>(reinterpret_cast<void*>(slot), 0);
    auto* table = field<const volatile std::uintptr_t*>(child, 0);
    field<std::uint32_t>(child, 0x47) = resource;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[2])(child);
}
__declspec(noinline) std::uint32_t __fastcall dispatch_repeat_button_event_005ff660(void* control, void*, const std::uint32_t* packet) {
    auto* original = control;
    auto* event = const_cast<std::uint32_t*>(packet);
    const auto kind = field<std::uint32_t>(event, 0);
    if (kind == 0xb0c) {
        const auto flags = field<std::uint32_t>(event, 0x10);
        if (flags & 2u) {
            field<std::uint8_t>(original, 0x1c6) = 1;
            apply_repeat_button_bitmap_005ff590(original, nullptr);
            auto* table = field<const volatile std::uintptr_t*>(original, 0);
            reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t)>(table[30])(original, field<std::uint32_t>(original, 0x1ba));
            notify_multiline_selection_005fdc00(original, nullptr, field<std::uint32_t>(original, 0x1b6));
            auto* sound = field<void*>(original, 0x17);
            if (sound && !field<std::uint8_t>(original, 0x1ad))
                play_menu_resource_sound_00619cc0(sound, nullptr, field<std::uint32_t>(original, 0x1b));
        }
        if (flags & 4u) {
            field<std::uint8_t>(original, 0x1c6) = 0;
            field<std::uint32_t>(original, 0x1c7) = 10;
            apply_repeat_button_bitmap_005ff590(original, nullptr);
        }
        return 0xf00d;
    }
    if (kind == 0xb0e) {
        tick_repeat_button_005ff610(original, nullptr);
        return 0xf00d;
    }
    return 0xf00e;
}
}

// === src/menus/layout_repeat_button_abi.cpp ===
namespace nr2003::menus {
// Main 005FED60 draws the repeat button's bitmap sprite.
std::uint32_t __fastcall draw_repeat_button_sprite_005fed60(
    void* sprite, void*, std::uint32_t x, std::uint32_t y) {
    using pump_detail::field;
    void* res = field<void*>(sprite, 0x47);
    void* bmp = field<void*>(res, 0xC);
    draw_scaled_tiled_bitmap_0061a920(
        field<std::uint32_t>(sprite, 0x8) + x,
        field<std::uint32_t>(sprite, 0xC) + y,
        bmp, 0, 0, 0, 0, 0);
    return 0;
}

// Main 005FED90..005FF0A9 initializes a repeat button from a layout cursor record.
void* __fastcall initialize_layout_control_005fed90(void* control, void*, LayoutCursor* cursor) {
    using pump_detail::field;
    initialize_multiline_base_cursor_005fdbb0(control, nullptr, cursor);
    void* record = field<void*>(cursor, 4);
    field<void*>(control, 0x1B2) = static_cast<std::uint8_t*>(control) + 0x12;

    const auto min_val = field<std::uint32_t>(record, 0x435);
    const auto max_val = field<std::uint32_t>(record, 0x439);
    const auto step = field<std::uint32_t>(record, 0x43D);
    const auto direction = field<std::uint32_t>(record, 0x441);

    field<std::uint32_t>(control, 0x1BE) = min_val;
    field<std::uint32_t>(control, 0x1B6) = min_val;
    field<std::uint32_t>(control, 0x1C2) = max_val;
    field<void* const*>(control, 0) = layout_repeat_button_table_006f92a0;
    field<std::uint8_t>(control, 0x16) = 0;
    field<std::uint32_t>(control, 0x1C7) = 10;
    field<std::uint32_t>(control, 0x1CB) = direction;
    std::int32_t signed_step = step ? static_cast<std::int32_t>(step) : 1;
    if (!direction) signed_step = -signed_step;
    field<std::int32_t>(control, 0x1BA) = signed_step;
    field<std::uint8_t>(control, 0x1C6) = 0;

    auto* rec_bytes = static_cast<const char*>(record);
    void* res0 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, rec_bytes + 0x1CC);
    field<void*>(control, 0x1CF) = res0;
    void* res1 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, rec_bytes + 0x20E);
    field<void*>(control, 0x1D3) = res1;
    void* res2 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, rec_bytes + 0x1ED);
    field<void*>(control, 0x1D7) = res2;
    void* res3 = load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, rec_bytes + 0x22F);
    field<void*>(control, 0x1DB) = res3;

    std::int32_t max_w = 0;
    std::int32_t max_h = 0;
    update_repeat_bitmap_extents(res0, max_w, max_h);
    update_repeat_bitmap_extents(res1, max_w, max_h);
    update_repeat_bitmap_extents(res2, max_w, max_h);
    update_repeat_bitmap_extents(res3, max_w, max_h);

    if (res0) {
        void* allocated = nullptr;
        void* sprite = nullptr;
        if (mem_allocate_005cfce4(&allocated, 0x4B) && allocated) {
            sprite = initialize_repeat_button_sprite_005fed20(
                allocated, nullptr,
                field<std::uint32_t>(record, 0x104),
                field<std::uint32_t>(record, 0x108),
                nr::platform::ptr_to_u32(res0),
                static_cast<std::uint32_t>(max_w),
                static_cast<std::uint32_t>(max_h));
        }
        field<void*>(control, 0x12) = sprite;
        if (sprite) field<std::uint8_t>(control, 0x16) = 1;
    }

    if (!field<std::uint8_t>(control, 0x16)) {
        if (res0) resource_manager_00611db0()->release_00612950(res0);
        if (res1) resource_manager_00611db0()->release_00612950(res1);
        if (res2) resource_manager_00611db0()->release_00612950(res2);
        if (res3) resource_manager_00611db0()->release_00612950(res3);
        field<void*>(control, 0x1CF) = nullptr;
        field<void*>(control, 0x1D3) = nullptr;
        field<void*>(control, 0x1D7) = nullptr;
        field<void*>(control, 0x1DB) = nullptr;
    }
    return control;
}

// Main 005FF450 binds the event view and registers the allocation.
std::uint32_t __fastcall bind_repeat_button_event_005ff450(void* control, void*, std::uint32_t view) {
    bind_layout_event_view_00609d10(control, nullptr, view);
    return register_layout_allocation_00609e60(control, nullptr);
}

// Main 005FF470 sets and clamps the repeat button value within [min, max].
std::uint32_t __fastcall set_repeat_button_value_005ff470(void* control, void*, std::uint32_t value) {
    using pump_detail::field;
    const auto val = static_cast<std::int32_t>(value);
    if (field<std::int32_t>(control, 0x1B6) != val) {
        field<std::int32_t>(control, 0x1B6) = val;
        const auto min_val = field<std::int32_t>(control, 0x1BE);
        if (val < min_val) {
            field<std::int32_t>(control, 0x1B6) = min_val;
        } else {
            const auto max_val = field<std::int32_t>(control, 0x1C2);
            if (val > max_val) {
                field<std::int32_t>(control, 0x1B6) = max_val;
            }
        }
    }
    return 0;
}

// Main 005FF4B0 adds a delta and dispatches through vtable slot +0x74.
std::uint32_t __fastcall add_repeat_button_value_005ff4b0(void* control, void*, std::uint32_t delta) {
    using pump_detail::field;
    const auto next = field<std::uint32_t>(control, 0x1B6) + delta;
    auto* table = field<const volatile std::uintptr_t*>(control, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t)>(table[0x74 / 4])(control, next);
}

// Main 005FF4D0 updates [min, max] and re-clamps via vtable slot +0x78.
std::uint32_t __fastcall set_repeat_button_range_005ff4d0(
    void* control, void*, std::uint32_t min_val, std::uint32_t max_val) {
    using pump_detail::field;
    field<std::uint32_t>(control, 0x1BE) = min_val;
    field<std::uint32_t>(control, 0x1C2) = max_val;
    auto* table = field<const volatile std::uintptr_t*>(control, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t)>(table[0x78 / 4])(control, 0);
}

// Main 005FF530 marks the repeat button hovered and updates its bitmap.
std::uint32_t __fastcall enter_repeat_button_005ff530(void* control, void*) {
    if (pump_detail::field<std::uint8_t>(control, 0x8)) return 0;
    pump_detail::field<std::uint8_t>(control, 0x8) = 1;
    return apply_repeat_button_bitmap_005ff590(control, nullptr);
}

// Main 005FF550 clears the hovered flag and updates its bitmap.
std::uint32_t __fastcall leave_repeat_button_005ff550(void* control, void*) {
    if (!pump_detail::field<std::uint8_t>(control, 0x8)) return 0;
    pump_detail::field<std::uint8_t>(control, 0x8) = 0;
    return apply_repeat_button_bitmap_005ff590(control, nullptr);
}

// Main 005FF570 shows the repeat button and updates its bitmap.
std::uint32_t __fastcall show_repeat_button_005ff570(void* control, void*) {
    pump_detail::field<std::uint8_t>(control, 0x8F) = 1;
    return apply_repeat_button_bitmap_005ff590(control, nullptr);
}

// Main 005FF580 hides the repeat button and updates its bitmap.
std::uint32_t __fastcall hide_repeat_button_005ff580(void* control, void*) {
    pump_detail::field<std::uint8_t>(control, 0x8F) = 0;
    return apply_repeat_button_bitmap_005ff590(control, nullptr);
}

// Main 005FF610 ticks the held repeat button countdown and steps the value.
std::uint32_t __fastcall tick_repeat_button_005ff610(void* control, void*) {
    using pump_detail::field;
    if (!field<std::uint8_t>(control, 0x8) || !field<std::uint8_t>(control, 0x1C6)) {
        return 0;
    }
    const auto countdown = field<std::uint32_t>(control, 0x1C7);
    field<std::uint32_t>(control, 0x1C7) = countdown - 1u;
    if (countdown != 0) return 0;
    field<std::uint32_t>(control, 0x1C7) = 2;
    auto* table = field<const volatile std::uintptr_t*>(control, 0);
    reinterpret_cast<std::uint32_t(__thiscall*)(void*, std::uint32_t)>(table[0x78 / 4])(
        control, field<std::uint32_t>(control, 0x1BA));
    notify_multiline_selection_005fdc00(control, nullptr, field<std::uint32_t>(control, 0x1B6));
    return 0;
}

// Main 005FFB00 scalar deleting destructor for repeat button sprite.
void* __fastcall destroy_repeat_button_sprite_005ffb00(void* sprite, void*, std::uint32_t flags) {
    dispose_view_resource_base_00615080(sprite, nullptr);
    if ((flags & 1u) && sprite) mem_free_005cfccc(sprite);
    return sprite;
}

// Main 005FFB30 returns the current repeat button value.
std::uint32_t __fastcall repeat_button_value_005ffb30(void* control, void*) {
    return pump_detail::field<std::uint32_t>(control, 0x1B6);
}

// Main 005FFB40 writes [min, max] to the output pair.
std::uint32_t __fastcall repeat_button_range_005ffb40(void* control, void*, std::uint32_t* out) {
    out[0] = pump_detail::field<std::uint32_t>(control, 0x1BE);
    out[1] = pump_detail::field<std::uint32_t>(control, 0x1C2);
    return nr::platform::ptr_to_u32(out);
}

// Main 005FFB60 returns 1 if value is within [min, max].
std::uint32_t __fastcall repeat_button_accepts_value_005ffb60(void* control, void*, std::uint32_t value) {
    const auto val = static_cast<std::int32_t>(value);
    if (val < pump_detail::field<std::int32_t>(control, 0x1BE) ||
        val > pump_detail::field<std::int32_t>(control, 0x1C2)) {
        return 0;
    }
    return 1;
}

// Main 005FFB90 scalar deleting destructor for repeat button.
void* __fastcall destroy_repeat_button_005ffb90(void* control, void*, std::uint32_t flags) {
    dispose_repeat_button_005ff3b0(control, nullptr);
    if ((flags & 1u) && control) mem_free_005cfccc(control);
    return control;
}
}

// === src/menus/layout_repeat_button_tables.cpp ===
namespace nr2003::menus {
void* const layout_repeat_button_sprite_table_006f9238[26] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_repeat_button_sprite_005ffb00),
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
    reinterpret_cast<void*>(draw_repeat_button_sprite_005fed60),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
void* const layout_repeat_button_table_006f92a0[36] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_repeat_button_005ffb90),
    reinterpret_cast<void*>(dispatch_repeat_button_event_005ff660),
    reinterpret_cast<void*>(enter_repeat_button_005ff530),
    reinterpret_cast<void*>(leave_repeat_button_005ff550),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_repeat_button_event_005ff450),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(forward_multiline_selection_005fdac0),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(read_multiline_selection_005fdad0),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(show_repeat_button_005ff570),
    reinterpret_cast<void*>(hide_repeat_button_005ff580),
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
    reinterpret_cast<void*>(set_repeat_button_value_005ff470),
    reinterpret_cast<void*>(add_repeat_button_value_005ff4b0),
    reinterpret_cast<void*>(set_repeat_button_range_005ff4d0),
    reinterpret_cast<void*>(repeat_button_value_005ffb30),
    reinterpret_cast<void*>(repeat_button_range_005ffb40),
    reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(repeat_button_accepts_value_005ffb60),
};
}
