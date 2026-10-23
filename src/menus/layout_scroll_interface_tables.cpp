#include "audio_backend_two.h"
#include "layout_button_shared.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "layout_scroll_group.h"
#include "layout_scroll_interface.h"
#include "window_dialog_commands.h"
namespace nr2003::menus {
void* const layout_scroll_group_table_006f9880[37] = {
    reinterpret_cast<void*>(&layout_control_ready_005fdab0),
    reinterpret_cast<void*>(&destroy_scroll_group_00607360),
    reinterpret_cast<void*>(&unhandled_layout_group_event_005ff930),
    reinterpret_cast<void*>(&enter_layout_group_005fd960),
    reinterpret_cast<void*>(&leave_layout_group_005fd970),
    reinterpret_cast<void*>(&acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(&release_layout_focus_00609ce0),
    reinterpret_cast<void*>(&layout_control_false_005fd980),
    reinterpret_cast<void*>(&layout_control_false_005fd990),
    reinterpret_cast<void*>(&bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(&configure_scroll_group_child_006072a0),
    reinterpret_cast<void*>(&forward_scroll_group_selection_00607350),
    reinterpret_cast<void*>(&dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(&read_scroll_group_selection_00607160),
    reinterpret_cast<void*>(&default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(&set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(&layout_selection_005fd9d0),
    reinterpret_cast<void*>(&enable_layout_group_0060a1a0),
    reinterpret_cast<void*>(&disable_layout_group_0060a1d0),
    reinterpret_cast<void*>(&clear_scroll_group_if_enabled_00607210),
    reinterpret_cast<void*>(&enable_scroll_group_if_enabled_00607250),
    reinterpret_cast<void*>(&multiline_state_005fda00),
    reinterpret_cast<void*>(&layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(&layout_group_has_focus_children_0060a430),
    reinterpret_cast<void*>(&dispatch_layout_group_focus_0060a440),
    reinterpret_cast<void*>(&layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(&layout_group_bounds_0060a200),
    reinterpret_cast<void*>(&offset_layout_group_0060a350),
    reinterpret_cast<void*>(&invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(&layout_group_views_bound_0060a390),
    reinterpret_cast<void*>(&forward_scroll_group_event_00607120),
    reinterpret_cast<void*>(&ignore_scroll_group_word_00607340),
    reinterpret_cast<void*>(&bind_multiline_group_child_005fddc0),
    reinterpret_cast<void*>(&multiline_group_selection_005ff970),
    reinterpret_cast<void*>(&clamp_multiline_group_selection_005ff980),
    reinterpret_cast<void*>(&compare_multiline_group_selection_005ff9b0),
    reinterpret_cast<void*>(&propagate_scroll_group_range_00607170),
};
void* const layout_scroll_group_link_base_table_006f9914[2] = {
    reinterpret_cast<void*>(&pure_call_006c4ac0),
    reinterpret_cast<void*>(&pure_call_006c4ac0),
};
}
