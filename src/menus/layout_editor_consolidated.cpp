#include "../platform/msvc_alias.h"
#include "layout_editor_internal.h"
#include "application_profile.h"
#include "layout_bitmap_observer.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_controls.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "layout_slider.h"
#include "view_manager_pump.h"
#include "view_tables.h"
#include "window_dialog_commands.h"
#include "../core/car_resources.h"
#include "../core/crt_locale.h"
#include "../core/profile_series.h"
#include "../graphics/main_bitmap.h"
#include "bff_draw.h"
#include "bff_input.h"
#include "bff_metrics.h"
#include "core/crt_curve_math.h"
#include "core/crt_heap_startup.h"
#include "layout_text_methods.h"
#include "layout_tiled_button.h"
#include "view_manager.h"

// === src/menus/layout_editor_control.cpp ===
namespace nr2003::menus {
extern void* const layout_editor_control_table_006fa7e8[39];

// This is the selector-26 literal, not the observer's separate 0075667C copy.
#pragma section(".data$layout_editor_path", read, write)
__declspec(allocate(".data$layout_editor_path")) alignas(4) const char layout_editor_directory_0075664c[] = "LAYOUT";

// NR2003.exe [006189A0, 00618B96).
void* __fastcall initialize_layout_control_006189a0(void* control, void*, LayoutCursor* cursor) {
    using pump_detail::field;
    initialize_multiline_base_cursor_005fdbb0(control, nullptr, cursor);

    field<std::uint32_t>(control, 0x1CF) = 0;
    field<std::uint32_t>(control, 0x1D3) = 4;
    field<std::uint32_t>(control, 0x1D7) = 4;
    auto** first_vec = reinterpret_cast<void**>(static_cast<std::uint8_t*>(control) + 0x1DB);
    if (!mem_allocate_005cfce4(first_vec, 16)) *first_vec = nullptr;

    field<std::uint32_t>(control, 0x1DF) = 0;
    field<std::uint32_t>(control, 0x1E3) = 4;
    field<std::uint32_t>(control, 0x1E7) = 4;
    auto** second_vec = reinterpret_cast<void**>(static_cast<std::uint8_t*>(control) + 0x1EB);
    if (!mem_allocate_005cfce4(second_vec, 16)) *second_vec = nullptr;

    auto* record = field<void*>(cursor, 4);
    field<std::uint8_t>(control, 0x1EF) = 0;
    field<void* const*>(control, 0) = layout_editor_control_table_006fa7e8;

    const auto left = field<std::uint32_t>(record, 0x104);
    const auto top = field<std::uint32_t>(record, 0x108);
    const std::uint32_t rect[4] = {
        left,
        top,
        left + field<std::uint32_t>(record, 0x10C),
        top + field<std::uint32_t>(record, 0x110),
    };

    auto** bitmap_slot = reinterpret_cast<void**>(static_cast<std::uint8_t*>(control) + 0x1B6);
    *bitmap_slot = nullptr;

    const auto* bitmap_name = static_cast<const char*>(record) + 0x32F;
    if (*bitmap_name != '\0') {
        if (core::file_change_directory_005cfd14(core::file_home_directory_005cfd1a())
            && core::file_change_directory_005cfd14(layout_editor_directory_0075664c)) {
            core::PapyFile* file = nullptr;
            if (core::file_open_read_005cfd0e(&file, bitmap_name) == 1) {
                load_bitmap_observer_surface_0061aa60(bitmap_slot, file);
                core::file_close_005cfd08(file);
            }
        }
    }

    std::uint32_t color = 0;
    parse_layout_color_005fa970(&color, static_cast<const char*>(record) + 0x1ED);

    void* text = nullptr;
    if (mem_allocate_005cfce4(&text, 0x8D) && text) {
        std::uint32_t color_copy = 0;
        reinterpret_cast<BitmapColorView*>(&color_copy)->copy_bitmap_color_00446e70(&color);
        text = initialize_layout_editor_text_00617900(
            text, nullptr,
            rect,
            field<std::uint32_t>(record, 0x435),
            static_cast<const char*>(record) + 0x305,
            field<std::uint32_t>(record, 0x43D),
            field<std::uint32_t>(record, 0x431),
            color_copy,
            *bitmap_slot);
    } else {
        text = nullptr;
    }

    field<void*>(control, 0x1B2) = text;
    field<void*>(control, 0x12) = text;
    if (text) {
        field<const char*>(control, 0x1BE) = static_cast<const char*>(record) + 0x1ED;
        field<const char*>(control, 0x1C2) = static_cast<const char*>(record) + 0x20E;
        field<const char*>(control, 0x1C6) = static_cast<const char*>(record) + 0x22F;
        const auto* normal_color = static_cast<const char*>(record) + 0x1CC;
        field<const char*>(control, 0x1BA) = normal_color;
        field<const char*>(text, 0x5C) = normal_color;
        pump_detail::invoke(text, 8);
        field<std::uint32_t>(control, 0x1CB) = 9;
        field<std::uint8_t>(control, 0x1CA) = field<std::uint32_t>(record, 0x441) == 0 ? 1 : 0;
        field<std::uint8_t>(control, 0x1EF) = 1;
    }
    return control;
}

// NR2003.exe [00618BA0, 00618C2A). Do not clear either collection's stride.
void __fastcall dispose_layout_editor_control_00618ba0(void* control, void*) {
    using pump_detail::field;
    const auto initialized = field<std::uint8_t>(control, 0x1EF);
    field<void* const*>(control, 0) = layout_editor_control_table_006fa7e8;
    if (initialized != 0) {
        if (auto* child = field<void*>(control, 0x12)) {
            profile_detail::invoke<void*>(child, 4, std::uint32_t{1});
        }
        if (auto* bitmap = field<void*>(control, 0x1B6)) {
            release_profile_bitmap_0061aa50(bitmap);
        }
    }
    if (auto* second = field<void*>(control, 0x1EB)) {
        mem_free_005cfccc(second);
        field<void*>(control, 0x1EB) = nullptr;
        field<std::uint32_t>(control, 0x1DF) = 0;
        field<std::uint32_t>(control, 0x1E3) = 0;
    }
    if (auto* first = field<void*>(control, 0x1DB)) {
        mem_free_005cfccc(first);
        field<void*>(control, 0x1DB) = nullptr;
        field<std::uint32_t>(control, 0x1CF) = 0;
        field<std::uint32_t>(control, 0x1D3) = 0;
    }
    dispose_multiline_base_005fdbe0(control, nullptr);
}

// NR2003.exe [006195B0, 006195D2).
void* __fastcall destroy_layout_editor_control_006195b0(void* control, void*, std::uint32_t flags) {
    dispose_layout_editor_control_00618ba0(control, nullptr);
    if ((flags & 1u) && control) mem_free_005cfccc(control);
    return control;
}

void __fastcall set_layout_editor_top_line_006188f0(void*, void*, std::int32_t);
std::int32_t __fastcall layout_editor_top_line_006188d0(void*, void*);

// NR2003.exe 00618C30.
std::uint32_t __fastcall bind_layout_editor_view_00618c30(void* control, void*, std::uint32_t view) {
    bind_layout_event_view_00609d10(control, nullptr, view);
    return register_layout_allocation_00609e60(control, nullptr);
}

// NR2003.exe 00618FF0.
std::uint32_t __fastcall acquire_layout_editor_focus_00618ff0(void* control, void*) {
    using pump_detail::field;
    acquire_layout_focus_00609cb0(control, nullptr);
    if (field<std::uint8_t>(control, 0x1CA) != 0) {
        auto* text = field<void*>(control, 0x1B2);
        field<const char*>(text, 0x5C) = field<const char*>(control, 0x1C2);
        pump_detail::invoke(text, 8);
    }
    auto* text = field<void*>(control, 0x1B2);
    field<std::uint8_t>(text, 0x4F) = 1;
    pump_detail::invoke(text, 8);
    auto* owner = field<void*>(control, 0x0A);
    field<std::uint32_t>(control, 0x1CB) = 9;
    return profile_detail::invoke<std::uint32_t>(owner, 0x40, control, std::uint32_t{0x0AAA5000u}, std::uint32_t{0});
}

// NR2003.exe 00619050.
std::uint32_t __fastcall release_layout_editor_focus_00619050(void* control, void*, void* next) {
    using pump_detail::field;
    release_layout_focus_00609ce0(control, nullptr, next);
    if (field<std::uint8_t>(control, 0x1CA) != 0) {
        auto* text = field<void*>(control, 0x1B2);
        field<const char*>(text, 0x5C) = field<const char*>(control, 0x1BA);
        pump_detail::invoke(text, 8);
    }
    auto* text = field<void*>(control, 0x1B2);
    field<std::uint8_t>(text, 0x4F) = 0;
    pump_detail::invoke(text, 8);
    auto* owner = field<void*>(control, 0x0A);
    return profile_detail::invoke<std::uint32_t>(owner, 0x40, control, std::uint32_t{0x0AAA5001u}, std::uint32_t{0});
}

// NR2003.exe 006190E0.
void __fastcall set_layout_editor_control_top_line_006190e0(void* control, void*, std::int32_t line) {
    set_layout_editor_top_line_006188f0(pump_detail::field<void*>(control, 0x1B2), nullptr, line);
}

// NR2003.exe 006190F0.
void __fastcall move_layout_editor_control_top_line_006190f0(void* control, void*, std::int32_t delta) {
    move_layout_editor_top_line_00618910(pump_detail::field<void*>(control, 0x1B2), nullptr, delta);
}

// NR2003.exe 00619100.
void __fastcall ignore_layout_editor_range_00619100(void*, void*, std::uint32_t, std::uint32_t) {}

// NR2003.exe 00619110.
std::int32_t __fastcall layout_editor_control_top_line_00619110(void* control, void*) {
    return layout_editor_top_line_006188d0(pump_detail::field<void*>(control, 0x1B2), nullptr);
}

// NR2003.exe 00619120.
std::uint32_t* __fastcall layout_editor_control_range_00619120(void* control, void*, std::uint32_t* out) {
    using pump_detail::field;
    auto* text = field<void*>(control, 0x1B2);
    const auto diff = field<std::int32_t>(text, 0x70) - field<std::int32_t>(text, 0x74);
    out[0] = 0;
    out[1] = diff > 0 ? static_cast<std::uint32_t>(diff) : 0u;
    return out;
}

// NR2003.exe 00619150.
std::uint8_t __fastcall layout_editor_compare_false_00619150(void*, void*, const void*) {
    return 0;
}

// NR2003.exe 00619590.
void __fastcall enable_layout_editor_editing_00619590(void* control, void*) {
    pump_detail::field<std::uint8_t>(control, 0x1CA) = 1;
}

// NR2003.exe 006195A0.
void __fastcall disable_layout_editor_editing_006195a0(void* control, void*) {
    pump_detail::field<std::uint8_t>(control, 0x1CA) = 0;
}

// NR2003.exe 00619160.
void __fastcall notify_layout_editor_range_and_top_line_00619160(void* control, void*) {
    if (!pump_detail::field<void*>(control, 0x0A)) return;
    std::uint32_t range[2];
    auto* resolved = profile_detail::invoke<std::uint32_t*>(control, 0x84, range);
    notify_multiline_range_005fdc20(control, nullptr, resolved[0], resolved[1]);
    const auto top = profile_detail::invoke<std::uint32_t>(control, 0x80);
    notify_multiline_selection_005fdc00(control, nullptr, top);
}

// NR2003.exe 006188D0.
std::int32_t __fastcall layout_editor_top_line_006188d0(void* text, void*) {
    using pump_detail::field;
    auto* node = field<void*>(text, 0x60);
    auto* target = field<void*>(text, 0x68);
    std::int32_t line = 0;
    while (node != target) {
        node = field<void*>(node, 0x0C);
        ++line;
    }
    return line;
}

// NR2003.exe 006188F0.
void __fastcall set_layout_editor_top_line_006188f0(void* text, void*, std::int32_t target_line) {
    const auto current = layout_editor_top_line_006188d0(text, nullptr);
    move_layout_editor_top_line_00618910(text, nullptr, target_line - current);
}

// Main 00618C50..00618FEA, selector-26 event virtual at +08.
namespace {
using pump_detail::field;
using pump_detail::invoke;
constexpr std::uint32_t handled = 0xF00D;
constexpr std::uint32_t pass_through = 0xF00E;

void notify_edit(void* control) {
    invoke(control, 0x98);
    auto* owner = field<void*>(control, 0x0A);
    auto* table = field<const volatile std::uintptr_t*>(owner, 0);
    // ECX=owner, [ESP+4]=control, [ESP+8]=0AAA5002h, [ESP+0Ch]=zero word.
    // Native PUSH ECX reserves the last word, then MOV [saved ESP],0 replaces it.
    // No pointer to that word is passed; the callee consumes all three stack words.
    using Notify = void (__thiscall*)(void*, void*, std::uint32_t, std::uint32_t);
    reinterpret_cast<Notify>(table[0x40 / 4])(owner, control, 0x0AAA5002u, 0);
}

void invoke_actions(void* control, std::size_t count_offset, std::size_t list_offset) {
    const auto count = field<std::int32_t>(control, count_offset);
    if (count <= 0) return;
    auto current = reinterpret_cast<std::uintptr_t>(field<void*>(control, list_offset));
    const auto end = current + 4u * static_cast<std::uint32_t>(count);
    while (current != end) {
        invoke(*reinterpret_cast<void* volatile*>(current), 4);
        current += 4;
    }
}

bool printable_byte(std::uint8_t byte) {
    return core::multibyte_width_0075d45c > 1
        ? core::classify_character_006cbb7b(byte, 0x157) != 0
        : (core::ctype_table_0075d250[byte] & 0x157) != 0;
}
}

std::uint32_t __fastcall dispatch_layout_editor_event_00618c50(void* control, void*, void* packet) {
    switch (field<std::uint32_t>(packet, 0)) {
    case 0x0B0E: {
        if (field<std::uint8_t>(control, 9) == 0) return handled;
        const auto ticks = field<std::uint32_t>(control, 0x1CB) - 1;
        field<std::uint32_t>(control, 0x1CB) = ticks;
        if (ticks != 0) return handled;
        auto* text = field<void*>(control, 0x1B2);
        field<std::uint8_t>(text, 0x4F) = field<std::uint8_t>(text, 0x4F) == 0;
        invoke(text, 8);
        field<std::uint32_t>(control, 0x1CB) = 9;
        return pass_through;
    }
    case 0x0B0C: {
        if (field<std::uint8_t>(control, 9) == 0 || !(field<std::uint8_t>(packet, 0x10) & 2)) return handled;
        const auto y = field<std::int32_t>(packet, 8);
        const auto x = field<std::int32_t>(packet, 4);
        auto* text = field<void*>(control, 0x1B2);
        place_layout_editor_caret_00617fb0(text, nullptr, x, y);
        field<std::uint8_t>(text, 0x4F) = 1;
        invoke(text, 8);
        field<std::uint32_t>(control, 0x1CB) = 9;
        return handled;
    }
    case 0x0B0B:
        break;
    default:
        return handled;
    }

    if (field<std::uint8_t>(control, 9) == 0) return pass_through;
    auto* text = field<void*>(control, 0x1B2);
    field<std::uint8_t>(text, 0x4F) = 1;
    invoke(text, 8);
    const auto key = field<std::int32_t>(packet, 4);
    field<std::uint32_t>(control, 0x1CB) = 9;
    switch (key) {
    case 0x2100: layout_editor_caret_page_up_00617d10(text, nullptr); break;
    case 0x2200: layout_editor_caret_page_down_00617dc0(text, nullptr); break;
    case 0x2300: layout_editor_caret_line_end_00617c00(text, nullptr); break;
    case 0x2400: layout_editor_caret_line_start_00617bc0(text, nullptr); break;
    case 0x2500: layout_editor_caret_left_00617b10(text, nullptr); break;
    case 0x2600: layout_editor_caret_up_00617c50(text, nullptr); break;
    case 0x2700: layout_editor_caret_right_00617b60(text, nullptr); break;
    case 0x2800: layout_editor_caret_down_00617cb0(text, nullptr); break;
    case 9:
        invoke_actions(control, 0x1CF, 0x1DB);
        return handled;
    case 0xBF00:
        invoke_actions(control, 0x1DF, 0x1EB);
        return handled;
    case 8:
    case 0x2E00:
        if (field<std::uint8_t>(control, 0x1CA) == 0) return pass_through;
        if (delete_layout_editor_byte_00618080(text, nullptr, key == 0x2E00)) notify_edit(control);
        return handled;
    default: {
        if (field<std::uint8_t>(control, 0x1CA) == 0) return pass_through;
        const auto byte = field<std::uint8_t>(packet, 4);
        if (!printable_byte(byte) && key != '\n' && key != '\r') return pass_through;
        // CR first attempts LF. Only a failed LF attempt falls through to CR.
        if ((key == '\r' && insert_layout_editor_byte_00618030(text, nullptr, '\n')) ||
            insert_layout_editor_byte_00618030(text, nullptr, byte)) notify_edit(control);
        return handled;
    }
    }
    invoke(control, 0x98); // Direction keys notify even if the caret did not move.
    return handled;
}

void* const layout_editor_control_table_006fa7e8[39] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_editor_control_006195b0),
    reinterpret_cast<void*>(dispatch_layout_editor_event_00618c50),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_editor_focus_00618ff0),
    reinterpret_cast<void*>(release_layout_editor_focus_00619050),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_editor_view_00618c30),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(forward_multiline_selection_005fdac0),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(read_multiline_selection_005fdad0),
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
    reinterpret_cast<void*>(set_layout_editor_control_top_line_006190e0),
    reinterpret_cast<void*>(move_layout_editor_control_top_line_006190f0),
    reinterpret_cast<void*>(ignore_layout_editor_range_00619100),
    reinterpret_cast<void*>(layout_editor_control_top_line_00619110),
    reinterpret_cast<void*>(layout_editor_control_range_00619120),
    reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(layout_editor_compare_false_00619150),
    reinterpret_cast<void*>(enable_layout_editor_editing_00619590),
    reinterpret_cast<void*>(disable_layout_editor_editing_006195a0),
    reinterpret_cast<void*>(notify_layout_editor_range_and_top_line_00619160),
};
NR_ASSERT_LAYOUT_32((sizeof(layout_editor_control_table_006fa7e8) == 0x9C), "");
}

// === src/menus/layout_editor_text_draw.cpp ===
namespace nr2003::menus {

// NR2003.exe [005D4280, 005D42A8).
void __cdecl draw_registry_renderer_line_005d4280(
    std::int32_t x0, std::int32_t y0, std::int32_t x1, std::int32_t y1, const void* color) {
    profile_detail::invoke<void>(renderer_00f5e874, 0x80, x0, y0, x1, y1, color);
}

// NR2003.exe [006180D0, 00618378). Slot +54 of the nested table 006FA780.
void __fastcall draw_layout_editor_text_006180d0(
    void* text, void*, std::uint32_t origin_x, std::uint32_t origin_y) {
    using pump_detail::field;
    // draw_bff_text_005fa340 takes (font, edx, x, y, color, text) at the ABI level
    // even though bff_draw.h declares the last two parameters swapped.
    using DrawBffTextFn = void (__fastcall*)(
        BffResource*, void*, std::int32_t, std::int32_t, std::uint32_t, const std::uint16_t*);

    char row[256];
    std::uint16_t wide_row[4096];

    auto* line = field<void*>(text, 0x68);
    auto row_y = field<std::int32_t>(text, 0x0C) + field<std::int32_t>(text, 0x88);
    std::int32_t caret_x = 0;
    std::int32_t caret_y = 0;
    bool drew_extra = false;

    if (auto* bitmap = field<void*>(text, 0x54)) {
        draw_scaled_tiled_bitmap_0061a920(
            static_cast<std::uint32_t>(static_cast<std::int32_t>(origin_x) + field<std::int32_t>(text, 8)),
            static_cast<std::uint32_t>(static_cast<std::int32_t>(origin_y) + row_y),
            bitmap, 0, 0, 0, 0, 0);
    }

    const bool show_caret = field<std::uint8_t>(text, 0x4F) != 0;
    for (;;) {
        auto* next_line = field<void*>(line, 0x0C);
        const auto end_index = next_line
            ? field<std::int32_t>(next_line, 0)
            : field<std::int32_t>(field<void*>(text, 0x47), 0x0C);
        const auto start_index = field<std::int32_t>(line, 0);

        char* out = row;
        if (start_index < end_index) {
            auto* buffer = field<void*>(text, 0x47);
            const auto gap_begin = field<std::int32_t>(buffer, 0x1E);
            const auto* data = field<const std::uint8_t*>(buffer, 4);
            for (std::int32_t idx = start_index; idx < end_index; ++idx) {
                std::int32_t phys = idx;
                if (idx >= gap_begin) phys += field<std::int32_t>(field<void*>(text, 0x47), 0x26);
                char ch = 0;
                if (data && phys < field<std::int32_t>(field<void*>(text, 0x47), 0x11)) {
                    ch = static_cast<char>(data[phys]);
                }
                *out = ch;
                if (ch != '\n' && ch != '\r') ++out;
            }
        }
        *out = '\0';

        // 1: right; 2: signed truncation toward zero of half the remaining width.
        const auto align_mode = field<std::int32_t>(text, 0x84);
        const auto left = field<std::int32_t>(text, 8);
        const auto line_width = field<std::int32_t>(line, 4);
        std::int32_t draw_x = left;
        if (align_mode == 1) {
            draw_x = left + (field<std::int32_t>(text, 0x4B) - line_width);
        } else if (align_mode == 2) {
            draw_x = left + (field<std::int32_t>(text, 0x4B) - line_width) / 2;
        }

        widen_font_bytes_005faa60(wide_row, reinterpret_cast<const std::uint8_t*>(row));
        std::uint32_t parsed_color = 0;
        parse_layout_color_005fa970(&parsed_color, field<const char*>(text, 0x5C));
        auto* font_resource = field<BffResource*>(text, 0x58);
        const auto font_top = static_cast<std::int32_t>(layout_font_top_006029c0(font_resource, nullptr));
        reinterpret_cast<DrawBffTextFn>(draw_bff_text_005fa340)(
            font_resource, nullptr,
            draw_x + static_cast<std::int32_t>(origin_x),
            font_top + static_cast<std::int32_t>(origin_y) + row_y,
            parsed_color,
            wide_row);

        if (show_caret && line == field<void*>(text, 0x64)) {
            // Translate the gap cursor with a strict > comparison, temporarily
            // terminate the byte row at that logical column, and restore the byte.
            auto* buffer = field<void*>(text, 0x47);
            auto caret_pos = field<std::int32_t>(buffer, 8);
            if (caret_pos > field<std::int32_t>(buffer, 0x1E)) {
                caret_pos -= field<std::int32_t>(buffer, 0x26);
            }
            const auto col = caret_pos - start_index;
            const char saved_char = row[col];
            row[col] = '\0';
            caret_x = byte_text_width_005fa7b0(font_resource, nullptr, row, 0, 0) + draw_x;
            row[col] = saved_char;
            caret_y = row_y;
        }

        row_y += field<std::int32_t>(text, 0x7C);
        if (line == field<void*>(text, 0x6C)) {
            // The inclusive visible tail admits just one extra row if displaced by a partial scroll.
            if (field<std::int32_t>(text, 0x88) == 0) break;
            auto* extra = field<void*>(line, 0x0C);
            if (!extra) break;
            drew_extra = true;
            line = extra;
        } else {
            if (drew_extra) break;
            line = field<void*>(line, 0x0C);
        }
    }

    if (show_caret) {
        auto* vm_x = get_view_manager_0060ebc0();
        auto* vm_y = get_view_manager_0060ebc0();
        const float scale_x = vm_x->scale_x;
        const float scale_y = vm_y->scale_y;

        const auto x_in = static_cast<std::int32_t>(origin_x) + caret_x;
        const auto x = static_cast<std::int32_t>(core::crt_ftol_double(
            core::crt_ceil_006c510e(static_cast<double>(x_in) * static_cast<double>(scale_x))));

        auto* font_resource = field<BffResource*>(text, 0x58);
        const auto font_height = field<std::int32_t>(font_resource, 0x10) + field<std::int32_t>(font_resource, 0x0C);
        const auto y1_in = font_height + static_cast<std::int32_t>(origin_y) + caret_y;
        const auto y1 = static_cast<std::int32_t>(core::crt_ftol_double(
            core::crt_ceil_006c510e(static_cast<double>(y1_in) * static_cast<double>(scale_y))));

        const auto y0_in = static_cast<std::int32_t>(origin_y) + caret_y;
        const auto y0 = static_cast<std::int32_t>(core::crt_ftol_double(
            static_cast<double>(y0_in) * static_cast<double>(scale_y)));

        draw_registry_renderer_line_005d4280(x, y0, x, y1, static_cast<const std::uint8_t*>(text) + 0x50);
    }
}
} // namespace nr2003::menus
