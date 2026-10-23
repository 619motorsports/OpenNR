#include "button_audio_input.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "resource_objects.h"
#include "window_dialog_commands.h"

#include "layout_selection_group.h"

namespace nr2003::menus {
void* const layout_selection_group_table_006fa9f0[32] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_selection_group_0061b630),
    reinterpret_cast<void*>(selection_group_reply_0061b530),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(selection_group_noop_0061b620),
    reinterpret_cast<void*>(close_selection_group_word_0061b500),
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
    reinterpret_cast<void*>(handle_selection_group_event_0061b540),
    reinterpret_cast<void*>(append_selection_group_child_0061b510),
};
}
