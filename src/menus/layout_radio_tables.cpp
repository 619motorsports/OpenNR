#include "button_audio_input.h"
#include "layout_button_shared.h"
#include "layout_control_lifetime.h"
#include "layout_control_state.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "resource_objects.h"
#include "window_dialog_commands.h"

namespace nr2003::menus {
namespace {
// Preserve incoming EDX and flags through the call to the disposer.
__declspec(naked) void* __fastcall destroy_layout_button_base_00602aa0(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_layout_button_base_0061ac20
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
}

// Stock 006F956C is padding before the separate 006F9570 table.
void* const layout_button_base_table_006f94f8[29] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_button_base_00602aa0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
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

void* const layout_control_table_006f9a30[29] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_control_00609fe0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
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
void* const layout_group_table_006f9aa8[31] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_group_0060a6d0),
    reinterpret_cast<void*>(unhandled_layout_group_event_005ff930),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_layout_group_0060a1a0),
    reinterpret_cast<void*>(disable_layout_group_0060a1d0),
    reinterpret_cast<void*>(clear_layout_group_state_0060a140),
    reinterpret_cast<void*>(set_layout_group_state_0060a170),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(layout_group_has_focus_children_0060a430),
    reinterpret_cast<void*>(dispatch_layout_group_focus_0060a440),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_group_bounds_0060a200),
    reinterpret_cast<void*>(offset_layout_group_0060a350),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(layout_group_views_bound_0060a390),
    reinterpret_cast<void*>(pure_call_006c4ac0),
};
void* const layout_record_group_table_006f9b28[31] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_record_group_0060a700),
    reinterpret_cast<void*>(unhandled_layout_group_event_005ff930),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_layout_group_0060a1a0),
    reinterpret_cast<void*>(disable_layout_group_0060a1d0),
    reinterpret_cast<void*>(clear_layout_group_state_0060a140),
    reinterpret_cast<void*>(set_layout_group_state_0060a170),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(layout_group_has_focus_children_0060a430),
    reinterpret_cast<void*>(dispatch_layout_group_focus_0060a440),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_group_bounds_0060a200),
    reinterpret_cast<void*>(offset_layout_group_0060a350),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(layout_group_views_bound_0060a390),
    reinterpret_cast<void*>(ignore_layout_group_event_0060a510),
};
void* const layout_radio_group_table_006f9ba8[32] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_radio_group_0060a730),
    reinterpret_cast<void*>(unhandled_layout_group_event_005ff930),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_layout_group_0060a1a0),
    reinterpret_cast<void*>(disable_layout_group_0060a1d0),
    reinterpret_cast<void*>(clear_layout_group_state_0060a140),
    reinterpret_cast<void*>(set_layout_group_state_0060a170),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(layout_group_has_focus_children_0060a430),
    reinterpret_cast<void*>(dispatch_layout_group_focus_0060a440),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_group_bounds_0060a200),
    reinterpret_cast<void*>(offset_layout_group_0060a350),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(layout_group_views_bound_0060a390),
    reinterpret_cast<void*>(handle_radio_group_event_0060a5f0),
    reinterpret_cast<void*>(append_radio_group_child_0060a5d0),
};
}
