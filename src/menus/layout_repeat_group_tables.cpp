#include "layout_repeat_group.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "resource_objects.h"
#include "view_tables.h"
#include "window_dialog_commands.h"

namespace nr2003::menus {
void* const layout_repeat_group_table_006f9330[37] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_repeat_group_005ffbd0),
    reinterpret_cast<void*>(unhandled_layout_group_event_005ff930),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(forward_multiline_group_selection_005ff950),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(read_multiline_group_selection_005ff960),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_layout_group_0060a1a0), // 005FF7D0 jumps here.
    reinterpret_cast<void*>(disable_layout_group_0060a1d0), // 005FF7C0 jumps here.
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
    reinterpret_cast<void*>(ignore_repeat_group_geometry_005ffbc0),
    reinterpret_cast<void*>(bind_repeat_group_label_005ff850),
    reinterpret_cast<void*>(bind_repeat_group_child_005ff880),
    reinterpret_cast<void*>(multiline_group_selection_005ff970),
    reinterpret_cast<void*>(refresh_repeat_group_label_005ff7e0),
    reinterpret_cast<void*>(compare_multiline_group_selection_005ff9b0),
    reinterpret_cast<void*>(propagate_multiline_range_005fdf00),
};

namespace {
__declspec(naked) void* __fastcall destroy_multiline_group_005ff9e0(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_layout_group_0060a0b0
        test byte ptr [esp+8], 1
        je return_group
        test esi, esi
        je return_group
        push esi
        call mem_free_005cfccc
        add esp, 4
    return_group:
        mov eax, esi
        pop esi
        ret 4
    }
}

__declspec(naked) void __fastcall ignore_multiline_group_label_005ff940(void*, void*, void*) {
    __asm { ret 4 }
}
}

void* const layout_multiline_group_table_006f90a0[37] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_multiline_group_005ff9e0),
    reinterpret_cast<void*>(unhandled_layout_group_event_005ff930),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(forward_multiline_group_selection_005ff950),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(read_multiline_group_selection_005ff960),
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
    reinterpret_cast<void*>(ignore_multiline_group_label_005ff940),
    reinterpret_cast<void*>(bind_multiline_group_child_005fddc0),
    reinterpret_cast<void*>(multiline_group_selection_005ff970),
    reinterpret_cast<void*>(clamp_multiline_group_selection_005ff980),
    reinterpret_cast<void*>(compare_multiline_group_selection_005ff9b0),
    reinterpret_cast<void*>(propagate_multiline_range_005fdf00),
};
}
