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
__declspec(noinline) void __fastcall dispose_multiline_sprite_005fca70(void* sprite, void*) {
    struct Capture { void* sprite; void* font; } volatile saved;
    saved.sprite = sprite;
    field<void* const*>(saved.sprite, 0) = layout_multiline_sprite_table_006f8f10;
    clear_multiline_rows_005fcee0(saved.sprite, nullptr);
    saved.font = field<void*>(saved.sprite, 0x6F);
    if (saved.font) {
        __asm {
            push saved.font
            call resource_manager_00611db0
            mov ecx, eax
            call ResourceManager::release_00612950
        }
    }
    const auto rows = field<void*>(saved.sprite, 0x53);
    if (rows) {
        mem_free_005cfccc(rows);
        field<void*>(saved.sprite, 0x53) = nullptr;
        field<std::uint32_t>(saved.sprite, 0x47) = 0;
        field<std::uint32_t>(saved.sprite, 0x4B) = 0;
    }
    dispose_view_resource_base_00615080(saved.sprite, nullptr);
}

// NR2003.exe 005FD930..005FD951.
__declspec(noinline) void* __fastcall destroy_multiline_sprite_005fd930(void* sprite, void*, std::uint32_t) {
    struct Capture { void* sprite; std::uint32_t flags; } volatile saved;
    saved.sprite = sprite;
    dispose_multiline_sprite_005fca70(saved.sprite, nullptr);
    __asm {
        movzx eax, byte ptr [ebp + 8]
        mov saved.flags, eax
    }
    if ((saved.flags & 1u) && saved.sprite) mem_free_005cfccc(saved.sprite);
    return saved.sprite;
}

// NR2003.exe 005FCB50..005FCB84. Keep EDX untouched between native calls
// and restore the caller's frame before tail-jumping to the base disposal.
__declspec(naked) void __fastcall dispose_multiline_control_005fcb50(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        push edi
        mov dword ptr [esi], offset layout_multiline_control_table_006f8f78
        mov byte ptr [esi + 16h], 0
        call clear_dialog_message_005fce80

        mov edi, dword ptr [esi + 1B2h]
        mov ecx, dword ptr [edi]
        test ecx, ecx
        je clear_holder
        mov eax, dword ptr [ecx]
        push 1
        call dword ptr [eax + 4]
    clear_holder:
        mov dword ptr [edi], 0
        mov ecx, esi
        pop edi
        pop esi
        jmp dispose_multiline_base_005fdbe0
    }
}

// Separate stock entries: both return without changing registers or popping an argument.
__declspec(naked) void __fastcall multiline_control_noop_005fdb00(void*, void*) {
    __asm { _emit 0xC3 }
}

__declspec(naked) void __fastcall multiline_control_noop_005fdb10(void*, void*) {
    __asm { _emit 0xC3 }
}

// NR2003.exe 005FDB20..005FDB41. Read the first stack-home byte after disposal.
__declspec(naked) void* __fastcall destroy_multiline_control_005fdb20(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_multiline_control_005fcb50
        test byte ptr [esp + 8], 1
        je return_receiver
        test esi, esi
        je return_receiver
        push esi
        call mem_free_005cfccc
        add esp, 4
    return_receiver:
        mov eax, esi
        pop esi
        ret 4
    }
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
