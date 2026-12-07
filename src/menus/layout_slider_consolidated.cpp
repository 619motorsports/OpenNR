#include "../platform/ptr32.h"
#include "layout_slider.h"
#include <intrin.h>
#include "application_profile.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "resource_objects.h"
#include "window_dialog_commands.h"

// === src/menus/layout_slider.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;
__declspec(noinline) void* __fastcall initialize_multiline_base_cursor_005fdbb0(void* control, void*, LayoutCursor* cursor) {
    auto* original = control;
    initialize_layout_button_base_0061abf0(original, nullptr, cursor);
    field<std::uint32_t>(original, 0x1ae) = 0;
    field<void* const*>(original, 0) = layout_multiline_base_table_006f9010;
    return original;
}
__declspec(noinline) void* __fastcall initialize_layout_control_005fe3f0(void* control, void*, LayoutCursor*) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = control;
    auto* cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
    initialize_multiline_base_cursor_005fdbb0(original, nullptr, cursor);
    auto* record = field<char*>(cursor, 4);
    field<std::uint32_t>(original, 0x1bc) = 0;
    const auto orientation = field<std::uint32_t>(record, 0x441);
    const auto upper = field<std::uint32_t>(record, 0x439);
    field<std::uint32_t>(original, 0x1c0) = 0;
    field<void*>(original, 0x1d0) = static_cast<char*>(original) + 0x12;
    const auto lower = field<std::uint32_t>(record, 0x435);
    field<void* const*>(original, 0) = layout_slider_table_006f91a0;
    field<std::uint32_t>(original, 0x1bc) = lower;
    field<std::uint32_t>(original, 0x1c8) = lower;
    field<std::uint32_t>(original, 0x1c4) = lower;
    const auto step = field<std::uint32_t>(record, 0x43d);
    field<std::uint8_t>(original, 0x16) = 0;
    field<std::uint8_t>(original, 0x1b2) = 0;
    field<std::uint8_t>(original, 0x1b3) = 0;
    field<std::uint32_t>(original, 0x1b4) = orientation;
    field<std::uint32_t>(original, 0x1c0) = upper;
    field<std::uint32_t>(original, 0x1cc) = step ? step : 1;
    void* child = nullptr;
    if (mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<std::uint32_t*>(incoming)), 0x69) && incoming[0]) {
        child = initialize_slider_sprite_005fdf70(reinterpret_cast<void*>(incoming[0]), nullptr,
            field<std::uint32_t>(record, 0x104), field<std::uint32_t>(record, 0x108),
            field<std::uint32_t>(record, 0x10c), field<std::uint32_t>(record, 0x110),
            reinterpret_cast<std::uintptr_t>(record + 0x1cc), reinterpret_cast<std::uintptr_t>(record + 0x250),
            reinterpret_cast<std::uintptr_t>(record + 0x20e), orientation);
    }
    field<void*>(original, 0x12) = child;
    if (child) {
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        if (static_cast<std::uint8_t>(reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[10])(child))) {
            field<std::uint8_t>(original, 0x16) = 1;
            return original;
        }
        table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        field<void*>(original, 0x12) = nullptr;
    }
    return original;
}
__declspec(noinline) void __fastcall dispose_layout_slider_005fe630(void* control, void*) {
    auto* original = control;
    const auto owned = field<std::uint8_t>(original, 0x16);
    field<void* const*>(original, 0) = layout_slider_table_006f91a0;
    if (owned) {
        auto* child = field<void*>(original, 0x12);
        if (child) {
            auto* table = field<const volatile std::uintptr_t*>(child, 0);
            reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(table[1])(child, 1);
        }
        field<void*>(original, 0x12) = nullptr;
    }
    dispose_multiline_base_005fdbe0(original, nullptr);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/menus/layout_slider_abi.cpp ===
namespace nr2003::menus {
// Main 005FE130..005FE1AF.
std::uint32_t __fastcall resize_slider_sprite_005fe130(void* sprite, void*, std::uint32_t width, std::uint32_t height) {
    resize_view_resource_00615140(sprite, nullptr, width, height);
    void* const track_resource = pump_detail::field<void*>(sprite, 0x61);
    void* const bitmap = pump_detail::field<void*>(track_resource, 0x0c);
    std::int32_t tile_w = static_cast<std::int32_t>(bitmap_width_0061a8c0(bitmap));
    std::int32_t tile_h = static_cast<std::int32_t>(bitmap_height_0061a8d0(bitmap));
    std::int32_t span;
    if (pump_detail::field<std::uint32_t>(sprite, 0x55) == 0) {
        span = static_cast<std::int32_t>(height);
        tile_h = span % tile_h;
        if (tile_h == 0) tile_h = 1;
    } else {
        span = static_cast<std::int32_t>(width);
        tile_w = span % tile_w;
        if (tile_w == 0) tile_w = 1;
    }
    const std::int32_t thumb_extent = pump_detail::field<std::int32_t>(sprite, 0x4f);
    pump_detail::field<std::int32_t>(sprite, 0x4b) = span - thumb_extent;
    resize_slider_bitmap_0061aa00(
        pump_detail::field<std::uint32_t>(sprite, 0x65),
        nr::platform::ptr_to_u32(bitmap),
        0, 0,
        static_cast<std::uint32_t>(tile_w),
        static_cast<std::uint32_t>(tile_h));
    return 0;
}

// Main 005FE210..005FE3E3.
std::uint32_t __fastcall draw_slider_sprite_005fe210(void* sprite, void*, std::uint32_t origin_x, std::uint32_t origin_y) {
    void* const track_bitmap = pump_detail::field<void*>(pump_detail::field<void*>(sprite, 0x61), 0x0c);
    if (pump_detail::field<std::uint32_t>(sprite, 0x55) == 0) {
        const std::int32_t step = static_cast<std::int32_t>(bitmap_height_0061a8d0(track_bitmap));
        const std::int32_t top = pump_detail::field<std::int32_t>(sprite, 0x0c);
        const std::int32_t total = pump_detail::field<std::int32_t>(sprite, 0x14) - top + 1;
        if (total > 0) {
            const std::int32_t draw_x = pump_detail::field<std::int32_t>(sprite, 0x08) + static_cast<std::int32_t>(origin_x);
            std::int32_t draw_y = top + static_cast<std::int32_t>(origin_y);
            std::int32_t pos = 0;
            do {
                const std::int32_t next_pos = pos + step;
                void* const bmp = (next_pos <= total) ? track_bitmap : pump_detail::field<void*>(sprite, 0x65);
                draw_scaled_tiled_bitmap_0061a920(
                    static_cast<std::uint32_t>(draw_x), static_cast<std::uint32_t>(draw_y),
                    bmp, 0, 0, 0, 0, 0);
                pos = next_pos;
                draw_y += step;
            } while (pos < total);
        }
        if (pump_detail::field<std::uint8_t>(sprite, 0x54) != 0) {
            void* const thumb_res = pump_detail::field<void*>(
                sprite, pump_detail::field<std::uint8_t>(sprite, 0x53) != 0 ? 0x5d : 0x59);
            void* const thumb_bitmap = pump_detail::field<void*>(thumb_res, 0x0c);
            const std::int32_t thumb_x = pump_detail::field<std::int32_t>(sprite, 0x08) + static_cast<std::int32_t>(origin_x);
            const std::int32_t thumb_y = pump_detail::field<std::int32_t>(sprite, 0x47) +
                                         pump_detail::field<std::int32_t>(sprite, 0x0c) +
                                         static_cast<std::int32_t>(origin_y);
            draw_scaled_tiled_bitmap_0061a920(
                static_cast<std::uint32_t>(thumb_x), static_cast<std::uint32_t>(thumb_y),
                thumb_bitmap, 0, 0, 0, 0, 0);
        }
    } else {
        const std::int32_t step = static_cast<std::int32_t>(bitmap_width_0061a8c0(track_bitmap));
        const std::int32_t left = pump_detail::field<std::int32_t>(sprite, 0x08);
        const std::int32_t total = pump_detail::field<std::int32_t>(sprite, 0x10) - left + 1;
        if (total > 0) {
            const std::int32_t draw_y = pump_detail::field<std::int32_t>(sprite, 0x0c) + static_cast<std::int32_t>(origin_y);
            std::int32_t draw_x = left + static_cast<std::int32_t>(origin_x);
            std::int32_t pos = 0;
            do {
                const std::int32_t next_pos = pos + step;
                void* const bmp = (next_pos <= total) ? track_bitmap : pump_detail::field<void*>(sprite, 0x65);
                draw_scaled_tiled_bitmap_0061a920(
                    static_cast<std::uint32_t>(draw_x), static_cast<std::uint32_t>(draw_y),
                    bmp, 0, 0, 0, 0, 0);
                pos = next_pos;
                draw_x += step;
            } while (pos < total);
        }
        if (pump_detail::field<std::uint8_t>(sprite, 0x54) != 0) {
            void* const thumb_res = pump_detail::field<void*>(
                sprite, pump_detail::field<std::uint8_t>(sprite, 0x53) != 0 ? 0x5d : 0x59);
            void* const thumb_bitmap = pump_detail::field<void*>(thumb_res, 0x0c);
            const std::int32_t thumb_x = pump_detail::field<std::int32_t>(sprite, 0x47) +
                                         pump_detail::field<std::int32_t>(sprite, 0x08) +
                                         static_cast<std::int32_t>(origin_x);
            const std::int32_t thumb_y = pump_detail::field<std::int32_t>(sprite, 0x0c) + static_cast<std::int32_t>(origin_y);
            draw_scaled_tiled_bitmap_0061a920(
                static_cast<std::uint32_t>(thumb_x), static_cast<std::uint32_t>(thumb_y),
                thumb_bitmap, 0, 0, 0, 0, 0);
        }
    }
    return 0;
}

// Main 005FE660..005FE699.
std::uint32_t __fastcall set_slider_value_005fe660(void* slider, void*, std::uint32_t value) {
    pump_detail::field<std::uint32_t>(slider, 0x1c4) = value;
    pump_detail::field<std::uint32_t>(slider, 0x1c8) = value;
    void* const sprite_slot = pump_detail::field<void*>(slider, 0x1d0);
    if (pump_detail::field<void*>(sprite_slot, 0) != nullptr) {
        const std::uint32_t pos = slider_position_from_value_005fec60(slider, nullptr, value);
        void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
        pump_detail::field<std::uint32_t>(sprite, 0x47) = pos;
        auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
        using Invalidate = std::uint32_t (__thiscall*)(void*);
        return reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
    }
    return value;
}

// Main 005FE6A0..005FE707.
std::uint32_t __fastcall adjust_slider_value_005fe6a0(void* slider, void*, std::uint32_t delta) {
    std::int32_t value = pump_detail::field<std::int32_t>(slider, 0x1c4) + static_cast<std::int32_t>(delta);
    const std::int32_t lower = pump_detail::field<std::int32_t>(slider, 0x1bc);
    if (value < lower) value = lower;
    const std::int32_t upper = pump_detail::field<std::int32_t>(slider, 0x1c0);
    if (value > upper) value = upper;
    pump_detail::field<std::int32_t>(slider, 0x1c4) = value;
    void* const sprite_slot = pump_detail::field<void*>(slider, 0x1d0);
    if (pump_detail::field<void*>(sprite_slot, 0) != nullptr) {
        void* const sprite = pump_detail::field<void*>(sprite_slot, 0);
        std::uint32_t display_value = static_cast<std::uint32_t>(value);
        // Preserve the live drag thumb position if a value-change callback re-enters
        // set_slider_range_005ffa40 -> adjust_slider_value_005fe6a0(0) during an active drag.
        if (pump_detail::field<std::uint8_t>(slider, 0x1b2) != 0 &&
            pump_detail::field<std::uint8_t>(sprite, 0x53) != 0) {
            std::int32_t drag_value = pump_detail::field<std::int32_t>(slider, 0x1c8);
            if (drag_value < lower) drag_value = lower;
            if (drag_value > upper) drag_value = upper;
            pump_detail::field<std::int32_t>(slider, 0x1c8) = drag_value;
            display_value = static_cast<std::uint32_t>(drag_value);
        }
        const std::uint32_t pos = slider_position_from_value_005fec60(
            slider, nullptr, display_value);
        pump_detail::field<std::uint32_t>(sprite, 0x47) = pos;
        auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
        using Invalidate = std::uint32_t (__thiscall*)(void*);
        return reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
    }
    return static_cast<std::uint32_t>(upper);
}

// Main 005FE710..005FE728.
std::uint32_t __fastcall focus_slider_005fe710(void* slider, void* edx) {
    acquire_layout_focus_00609cb0(slider, edx);
    pump_detail::field<std::uint8_t>(slider, 0x09) = 1;
    auto* const vtable = pump_detail::field<void* const*>(slider, 0);
    using Invalidate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(vtable[0x70 / 4])(slider);
}

// Main 005FE730..005FE74B.
std::uint32_t __fastcall blur_slider_005fe730(void* slider, void*, std::uint32_t arg) {
    release_layout_focus_00609ce0(slider, nullptr, reinterpret_cast<void*>(static_cast<std::uintptr_t>(arg)));
    pump_detail::field<std::uint8_t>(slider, 0x09) = 0;
    auto* const vtable = pump_detail::field<void* const*>(slider, 0);
    using Invalidate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(vtable[0x70 / 4])(slider);
}

// Main 005FE750..005FE75B.
std::uint32_t __fastcall enable_slider_005fe750(void* slider, void*) {
    const auto enabled = pump_detail::field<std::uint8_t>(slider, 0x08);
    if (enabled == 0) {
        pump_detail::field<std::uint8_t>(slider, 0x08) = 1;
    }
    return enabled;
}

// Main 005FE760..005FE76B.
std::uint32_t __fastcall disable_slider_005fe760(void* slider, void*) {
    const auto enabled = pump_detail::field<std::uint8_t>(slider, 0x08);
    if (enabled != 0) {
        pump_detail::field<std::uint8_t>(slider, 0x08) = 0;
    }
    return enabled;
}

// Main 005FE770..005FE78B.
std::uint32_t __fastcall show_slider_005fe770(void* slider, void*) {
    pump_detail::field<std::uint8_t>(slider, 0x8f) = 1;
    void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    pump_detail::field<std::uint8_t>(sprite, 0x54) = 1;
    auto* const vtable = pump_detail::field<void* const*>(slider, 0);
    using Invalidate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(vtable[0x70 / 4])(slider);
}

// Main 005FE790..005FE7AB.
std::uint32_t __fastcall hide_slider_005fe790(void* slider, void*) {
    pump_detail::field<std::uint8_t>(slider, 0x8f) = 0;
    void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    pump_detail::field<std::uint8_t>(sprite, 0x54) = 0;
    auto* const vtable = pump_detail::field<void* const*>(slider, 0);
    using Invalidate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(vtable[0x70 / 4])(slider);
}

// Main 005FE7B0..005FE7C6.
std::uint32_t __fastcall begin_slider_drag_005fe7b0(void* slider, void* edx) {
    const auto dragging = pump_detail::field<std::uint8_t>(slider, 0x1b2);
    if (dragging != 0) return dragging;
    pump_detail::field<std::uint8_t>(slider, 0x1b2) = 1;
    return arm_slider_drag_005fe9c0(slider, edx);
}

// Main 005FE7D0..005FE8D7.
std::uint32_t __fastcall move_slider_drag_005fe7d0(void* slider, void*, std::uint32_t x, std::uint32_t y) {
    if (pump_detail::field<std::uint8_t>(slider, 0x1b2) == 0) return 0;
    const bool inside = static_cast<std::uint8_t>(slider_drag_contains_005fe8e0(slider, nullptr, x, y)) != 0;
    void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    if (inside) {
        if (pump_detail::field<std::uint8_t>(sprite, 0x53) == 0) {
            pump_detail::field<std::uint8_t>(sprite, 0x53) = 1;
            auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
            using Invalidate = std::uint32_t (__thiscall*)(void*);
            reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
        }
        const std::int32_t half_thumb = pump_detail::field<std::int32_t>(sprite, 0x4f) / 2;
        std::int32_t rel_pos;
        if (pump_detail::field<std::uint32_t>(slider, 0x1b4) == 0) {
            rel_pos = static_cast<std::int32_t>(y) - half_thumb - pump_detail::field<std::int32_t>(sprite, 0x0c);
        } else {
            rel_pos = static_cast<std::int32_t>(x) - half_thumb - pump_detail::field<std::int32_t>(sprite, 0x08);
        }
        std::int32_t value = static_cast<std::int32_t>(
            slider_value_from_position_005fec00(slider, nullptr, static_cast<std::uint32_t>(rel_pos)));
        const std::int32_t lower = pump_detail::field<std::int32_t>(slider, 0x1bc);
        if (value < lower) value = lower;
        const std::int32_t upper = pump_detail::field<std::int32_t>(slider, 0x1c0);
        if (value >= upper) value = upper;
        pump_detail::field<std::int32_t>(slider, 0x1c8) = value;
        notify_slider_value_005feca0(slider, nullptr, static_cast<std::uint32_t>(value));
        return notify_multiline_selection_005fdc00(slider, nullptr, pump_detail::field<std::uint32_t>(slider, 0x1c8));
    }
    if (pump_detail::field<std::uint8_t>(sprite, 0x53) != 0) {
        pump_detail::field<std::uint8_t>(sprite, 0x53) = 0;
        auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
        using Invalidate = std::uint32_t (__thiscall*)(void*);
        reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
    }
    notify_slider_value_005feca0(slider, nullptr, pump_detail::field<std::uint32_t>(slider, 0x1c4));
    return notify_multiline_selection_005fdc00(slider, nullptr, pump_detail::field<std::uint32_t>(slider, 0x1c4));
}

// Main 005FE8E0..005FE92F.
std::uint32_t __fastcall slider_drag_contains_005fe8e0(void* slider, void*, std::uint32_t x, std::uint32_t y) {
    void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    const std::int32_t left = pump_detail::field<std::int32_t>(sprite, 0x08) - 30;
    const std::int32_t top = pump_detail::field<std::int32_t>(sprite, 0x0c) - 30;
    const std::int32_t right = pump_detail::field<std::int32_t>(sprite, 0x10) + 30;
    const std::int32_t bottom = pump_detail::field<std::int32_t>(sprite, 0x14) + 30;
    const auto px = static_cast<std::int32_t>(x);
    const auto py = static_cast<std::int32_t>(y);
    return (px >= left && py >= top && px <= right && py <= bottom) ? 1u : 0u;
}

// Main 005FE930..005FE956.
std::uint32_t __fastcall slider_drag_accepts_005fe930(void* slider, void*, std::uint32_t x, std::uint32_t y) {
    if (pump_detail::field<std::uint8_t>(slider, 0x08) != 0) return 1u;
    return static_cast<std::uint8_t>(slider_drag_contains_005fe8e0(slider, nullptr, x, y)) != 0 ? 1u : 0u;
}

// Main 005FE960..005FE9B4.
std::uint32_t __fastcall end_slider_drag_005fe960(void* slider, void*, std::uint32_t x, std::uint32_t y) {
    if (pump_detail::field<std::uint8_t>(slider, 0x1b2) == 0) return 0;
    pump_detail::field<std::uint8_t>(slider, 0x1b2) = 0;
    if (static_cast<std::uint8_t>(slider_drag_accepts_005fe930(slider, nullptr, x, y)) != 0) {
        pump_detail::field<std::uint32_t>(slider, 0x1c4) = pump_detail::field<std::uint32_t>(slider, 0x1c8);
        activate_button_control_0061ac40(slider, nullptr);
    }
    disarm_slider_drag_005fea10(slider, nullptr);
    return notify_multiline_selection_005fdc00(slider, nullptr, pump_detail::field<std::uint32_t>(slider, 0x1c4));
}
// Main 005FE9C0..005FEA0D.
std::uint32_t __fastcall arm_slider_drag_005fe9c0(void* slider, void*) {
    pump_detail::field<std::uint8_t>(slider, 0x1b3) = 1;
    void* sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    if (pump_detail::field<std::uint8_t>(sprite, 0x53) == 0) {
        pump_detail::field<std::uint8_t>(sprite, 0x53) = 1;
        auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
        using Invalidate = std::uint32_t (__thiscall*)(void*);
        reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
    }
    const std::uint32_t pos = slider_position_from_value_005fec60(
        slider, nullptr, pump_detail::field<std::uint32_t>(slider, 0x1c8));
    sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    pump_detail::field<std::uint32_t>(sprite, 0x47) = pos;
    auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
    using Invalidate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
}

// Main 005FEA10..005FEA58.
std::uint32_t __fastcall disarm_slider_drag_005fea10(void* slider, void*) {
    if (pump_detail::field<std::uint8_t>(slider, 0x1b3) == 0) return 0;
    pump_detail::field<std::uint8_t>(slider, 0x1b3) = 0;
    void* sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    if (pump_detail::field<std::uint8_t>(sprite, 0x53) != 0) {
        pump_detail::field<std::uint8_t>(sprite, 0x53) = 0;
        auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
        using Invalidate = std::uint32_t (__thiscall*)(void*);
        reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
    }
    const std::uint32_t pos = slider_position_from_value_005fec60(
        slider, nullptr, pump_detail::field<std::uint32_t>(slider, 0x1c4));
    sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    pump_detail::field<std::uint32_t>(sprite, 0x47) = pos;
    auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
    using Invalidate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
}

// Main 005FEC00..005FEC5A.
std::uint32_t __fastcall slider_value_from_position_005fec00(void* slider, void*, std::uint32_t position) {
    const std::int32_t lower = pump_detail::field<std::int32_t>(slider, 0x1bc);
    const std::int32_t upper = pump_detail::field<std::int32_t>(slider, 0x1c0);
    const std::int32_t range = upper - lower;
    const std::int32_t denom = (range > 0) ? range : 1;
    void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    const std::int32_t track_span = pump_detail::field<std::int32_t>(sprite, 0x4b);
    const std::int32_t half_tick = (track_span / denom) / 2;
    const std::int32_t adjusted = static_cast<std::int32_t>(position) + half_tick;
    std::int32_t value = (adjusted * range) / track_span + lower;
    const std::int32_t step = pump_detail::field<std::int32_t>(slider, 0x1cc);
    if (step > 0) {
        value = (value / step) * step;
    }
    return static_cast<std::uint32_t>(value);
}

// Main 005FEC60..005FEC94.
std::uint32_t __fastcall slider_position_from_value_005fec60(void* slider, void*, std::uint32_t value) {
    const std::int32_t lower = pump_detail::field<std::int32_t>(slider, 0x1bc);
    std::int32_t range = pump_detail::field<std::int32_t>(slider, 0x1c0) - lower;
    if (range == 0) range = 1;
    void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    const std::int32_t track_span = pump_detail::field<std::int32_t>(sprite, 0x4b);
    const std::int32_t offset = static_cast<std::int32_t>(value) - lower;
    return static_cast<std::uint32_t>((track_span * offset) / range);
}

// Main 005FECA0..005FECDD.
std::uint32_t __fastcall notify_slider_value_005feca0(void* slider, void*, std::uint32_t value) {
    std::uint32_t result = 0;
    void* const sprite = pump_detail::field<void*>(pump_detail::field<void*>(slider, 0x1d0), 0);
    if (sprite != nullptr) {
        const std::uint32_t pos = slider_position_from_value_005fec60(slider, nullptr, value);
        pump_detail::field<std::uint32_t>(sprite, 0x47) = pos;
        auto* const vtable = pump_detail::field<void* const*>(sprite, 0);
        using Invalidate = std::uint32_t (__thiscall*)(void*);
        result = reinterpret_cast<Invalidate>(vtable[0x08 / 4])(sprite);
    }
    void* const parent = pump_detail::field<void*>(slider, 0x0a);
    if (parent != nullptr) {
        auto* const vtable = pump_detail::field<void* const*>(parent, 0);
        using Notify = std::uint32_t (__thiscall*)(void*, void*, std::uint32_t, std::uint32_t);
        result = reinterpret_cast<Notify>(vtable[0x40 / 4])(parent, slider, 0x0aaa2000u, value);
    }
    return result;
}

// Main 005FFA10..005FFA31.
void* __fastcall destroy_slider_sprite_005ffa10(void* sprite, void* edx, std::uint32_t flags) {
    dispose_slider_sprite_005fe1b0(sprite, edx);
    if ((flags & 1u) != 0 && sprite != nullptr) {
        mem_free_005cfccc(sprite);
    }
    return sprite;
}

// Main 005FFA40..005FFA5A.
std::uint32_t __fastcall set_slider_range_005ffa40(void* slider, void*, std::uint32_t lower, std::uint32_t upper) {
    pump_detail::field<std::uint32_t>(slider, 0x1bc) = lower;
    pump_detail::field<std::uint32_t>(slider, 0x1c0) = upper;
    auto* const vtable = pump_detail::field<void* const*>(slider, 0);
    using Adjust = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Adjust>(vtable[0x78 / 4])(slider, 0);
}

// Main 005FFA60..005FFA66.
std::uint32_t __fastcall slider_value_005ffa60(void* slider, void*) {
    return pump_detail::field<std::uint32_t>(slider, 0x1c4);
}

// Main 005FFA70..005FFA87.
std::uint32_t __fastcall slider_range_005ffa70(void* slider, void*, std::uint32_t* out_range) {
    out_range[0] = pump_detail::field<std::uint32_t>(slider, 0x1bc);
    out_range[1] = pump_detail::field<std::uint32_t>(slider, 0x1c0);
    return nr::platform::ptr_to_u32(out_range);
}

// Main 005FFA90..005FFA96.
std::uint32_t __fastcall slider_dragging_005ffa90(void* slider, void*) {
    return pump_detail::field<std::uint8_t>(slider, 0x1b2);
}

// Main 005FFAA0..005FFAC2.
std::uint32_t __fastcall slider_accepts_value_005ffaa0(void* slider, void*, std::uint32_t value) {
    const auto v = static_cast<std::int32_t>(value);
    return (v >= pump_detail::field<std::int32_t>(slider, 0x1bc) &&
            v <= pump_detail::field<std::int32_t>(slider, 0x1c0))
               ? 1u
               : 0u;
}

// Main 005FFAD0..005FFAF1.
void* __fastcall destroy_layout_slider_005ffad0(void* slider, void* edx, std::uint32_t flags) {
    dispose_layout_slider_005fe630(slider, edx);
    if ((flags & 1u) != 0 && slider != nullptr) {
        mem_free_005cfccc(slider);
    }
    return slider;
}

// Main 005FDBE0..005FDBF5.
void __fastcall dispose_multiline_base_005fdbe0(void* control, void* edx) {
    pump_detail::field<void* const*>(control, 0) = layout_multiline_base_table_006f9010;
    pump_detail::field<std::uint32_t>(control, 0x1ae) = 0;
    dispose_layout_button_base_0061ac20(control, edx);
}

// Main 0061AA00 (empty stub in original binary).
void __cdecl resize_slider_bitmap_0061aa00(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
}

// Main 0061AA10 (empty stub in original binary).
void __cdecl release_slider_bitmap_0061aa10(std::uint32_t) {
}
}

// === src/menus/layout_slider_tables.cpp ===
namespace nr2003::menus {
void* const layout_slider_sprite_table_006f9138[26] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_slider_sprite_005ffa10),
    reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(set_view_resource_order_006151b0),
    reinterpret_cast<void*>(view_resource_order_005fc7d0),
    reinterpret_cast<void*>(hide_view_resource_006151e0),
    reinterpret_cast<void*>(show_view_resource_00615200),
    reinterpret_cast<void*>(move_view_resource_006150d0),
    reinterpret_cast<void*>(view_resource_notify_005fc7e0),
    reinterpret_cast<void*>(resize_slider_sprite_005fe130),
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
    reinterpret_cast<void*>(draw_slider_sprite_005fe210),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
void* const layout_slider_table_006f91a0[37] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_slider_005ffad0),
    reinterpret_cast<void*>(dispatch_slider_event_005fea60),
    reinterpret_cast<void*>(enable_slider_005fe750),
    reinterpret_cast<void*>(disable_slider_005fe760),
    reinterpret_cast<void*>(focus_slider_005fe710),
    reinterpret_cast<void*>(blur_slider_005fe730),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(forward_multiline_selection_005fdac0),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(read_multiline_selection_005fdad0),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(show_slider_005fe770),
    reinterpret_cast<void*>(hide_slider_005fe790),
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
    reinterpret_cast<void*>(set_slider_value_005fe660),
    reinterpret_cast<void*>(adjust_slider_value_005fe6a0),
    reinterpret_cast<void*>(set_slider_range_005ffa40),
    reinterpret_cast<void*>(slider_value_005ffa60),
    reinterpret_cast<void*>(slider_range_005ffa70),
    reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(slider_accepts_value_005ffaa0),
    reinterpret_cast<void*>(slider_dragging_005ffa90),
};
}
