#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "layout_slider.h"
#include "view_object_initialize.h"
#include "view_tables.h"
#include "window_dialog_commands.h"
#include "window_dialog_virtual.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCA70..005FCABE.
void __fastcall dispose_multiline_sprite_005fca70(void* sprite, void*) {
    field<void* const*>(sprite, 0) = layout_multiline_sprite_table_006f8f10;
    clear_multiline_rows_005fcee0(sprite, nullptr);

    void* const font = field<void*>(sprite, 0x6F);
    if (font != nullptr) {
        resource_manager_00611db0()->release_00612950(font);
    }

    void* const rows = field<void*>(sprite, 0x53);
    if (rows != nullptr) {
        mem_free_005cfccc(rows);
        field<void*>(sprite, 0x53) = nullptr;
        field<std::uint32_t>(sprite, 0x47) = 0;
        field<std::uint32_t>(sprite, 0x4B) = 0;
    }

    dispose_view_resource_base_00615080(sprite, nullptr);
}

// NR2003.exe 005FD930..005FD951.
void* __fastcall destroy_multiline_sprite_005fd930(void* sprite, void*, std::uint32_t flags) {
    dispose_multiline_sprite_005fca70(sprite, nullptr);
    if ((flags & 1u) != 0 && sprite != nullptr) {
        mem_free_005cfccc(sprite);
    }
    return sprite;
}

// NR2003.exe 005FCB50..005FCB84.
void __fastcall dispose_multiline_control_005fcb50(void* control, void*) {
    using DestroyChildFn = void* (__fastcall*)(void*, void*, std::uint32_t);

    field<void* const*>(control, 0) = layout_multiline_control_table_006f8f78;
    field<std::uint8_t>(control, 0x16) = 0;
    clear_dialog_message_005fce80(control, nullptr);

    auto** const holder = field<void**>(control, 0x1B2);
    if (void* const child = *holder) {
        auto* const vtable = *static_cast<void* const* const*>(child);
        reinterpret_cast<DestroyChildFn>(vtable[0x04 / 4])(child, nullptr, 1);
    }
    *holder = nullptr;

    dispose_multiline_base_005fdbe0(control, nullptr);
}

// NR2003.exe 005FDB00.
void __fastcall multiline_control_noop_005fdb00(void*, void*) {}

// NR2003.exe 005FDB10.
void __fastcall multiline_control_noop_005fdb10(void*, void*) {}

// NR2003.exe 005FDB20..005FDB41.
void* __fastcall destroy_multiline_control_005fdb20(void* control, void*, std::uint32_t flags) {
    dispose_multiline_control_005fcb50(control, nullptr);
    if ((flags & 1u) != 0 && control != nullptr) {
        mem_free_005cfccc(control);
    }
    return control;
}

void* const layout_multiline_sprite_table_006f8f10[26] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_multiline_sprite_005fd930),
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
    reinterpret_cast<void*>(draw_multiline_text_005fd470),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};

void* const layout_multiline_control_table_006f8f78[38] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_multiline_control_005fdb20),
    reinterpret_cast<void*>(handle_multiline_key_005fcbb0),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(multiline_control_noop_005fdb00),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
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
    reinterpret_cast<void*>(set_multiline_child_scroll_005fd810),
    reinterpret_cast<void*>(offset_multiline_child_scroll_005fd830),
    reinterpret_cast<void*>(ignore_multiline_range_005fd880),
    reinterpret_cast<void*>(multiline_child_selection_005fd890),
    reinterpret_cast<void*>(multiline_scroll_range_005fd8a0),
    reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(compare_multiline_row_005fd8c0),
    reinterpret_cast<void*>(multiline_control_noop_005fdb10),
    reinterpret_cast<void*>(multiline_content_rectangle_005fd600),
};
}
