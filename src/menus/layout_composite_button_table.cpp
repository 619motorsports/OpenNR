#include "layout_composite_button.h"
#include "layout_button_shared.h"
#include "button_audio_input.h"
#include "layout_control_state.h"
#include "layout_control_list.h"
#include "layout_multiline_events.h"
#include "window_dialog_commands.h"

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
