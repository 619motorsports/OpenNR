#include "audio_backend_two.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_file_list_animation.h"
#include "layout_file_list_input.h"
#include "layout_file_list_interface.h"
#include "layout_file_list_construction.h"
#include "layout_file_list_lifecycle.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "layout_row_drawing.h"
#include "layout_row_list_construction.h"
#include "layout_row_pointer_events.h"
#include "layout_row_visibility.h"
#include "layout_scroll_notifications.h"
#include "layout_scroll_group.h"
#include "view_object_initialize.h"
#include "view_tables.h"
#include "window_dialog_commands.h"
namespace nr2003::menus {
void* const layout_row_list_table_006f9768[28] = {
    reinterpret_cast<void*>(&view_resource_ready_005fc800),
    reinterpret_cast<void*>(&destroy_row_list_006072c0),
    reinterpret_cast<void*>(&invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(&set_view_resource_order_006151b0),
    reinterpret_cast<void*>(&view_resource_order_005fc7d0),
    reinterpret_cast<void*>(&hide_row_list_00604fd0),
    reinterpret_cast<void*>(&show_row_list_00605000),
    reinterpret_cast<void*>(&move_view_resource_006150d0),
    reinterpret_cast<void*>(&view_resource_notify_005fc7e0),
    reinterpret_cast<void*>(&resize_view_resource_00615140),
    reinterpret_cast<void*>(&view_resource_live_005fc7f0),
    reinterpret_cast<void*>(&view_resource_entry_11_005fc820),
    reinterpret_cast<void*>(&view_resource_entry_12_005fc810),
    reinterpret_cast<void*>(&view_resource_entry_13_005fc830),
    reinterpret_cast<void*>(&view_resource_entry_14_005fc850),
    reinterpret_cast<void*>(&view_resource_entry_15_005fc840),
    reinterpret_cast<void*>(&view_resource_entry_16_005fc860),
    reinterpret_cast<void*>(&view_resource_entry_17_005fc870),
    reinterpret_cast<void*>(&view_resource_entry_18_005fc880),
    reinterpret_cast<void*>(&view_resource_entry_19_005fc890),
    reinterpret_cast<void*>(&view_resource_entry_20_005fc8a0),
    reinterpret_cast<void*>(&draw_row_list_006050d0),
    reinterpret_cast<void*>(&view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(&attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(&view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(&view_resource_entry_25_005fc900),
    reinterpret_cast<void*>(&hit_row_list_00605a80),
    reinterpret_cast<void*>(&hover_row_list_00605c30),
};
void* const layout_file_list_link_table_006f97dc[1] = {
    reinterpret_cast<void*>(&mark_file_list_link_00607300),
};
void* const layout_file_list_table_006f97e0[36] = {
    reinterpret_cast<void*>(&layout_control_ready_005fdab0),
    reinterpret_cast<void*>(&destroy_file_list_00607310),
    reinterpret_cast<void*>(&dispatch_file_list_input_006060b0),
    reinterpret_cast<void*>(&enter_layout_group_005fd960),
    reinterpret_cast<void*>(&leave_layout_group_005fd970),
    reinterpret_cast<void*>(&acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(&release_layout_focus_00609ce0),
    reinterpret_cast<void*>(&layout_control_false_005fd980),
    reinterpret_cast<void*>(&layout_control_false_005fd990),
    reinterpret_cast<void*>(&bind_file_list_view_00606070),
    reinterpret_cast<void*>(&apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(&forward_multiline_selection_005fdac0),
    reinterpret_cast<void*>(&dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(&read_multiline_selection_005fdad0),
    reinterpret_cast<void*>(&default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(&set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(&layout_selection_005fd9d0),
    reinterpret_cast<void*>(&enable_multiline_control_005fd9e0),
    reinterpret_cast<void*>(&disable_multiline_control_005fd9f0),
    reinterpret_cast<void*>(&clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(&set_layout_control_state_00609e40),
    reinterpret_cast<void*>(&multiline_state_005fda00),
    reinterpret_cast<void*>(&layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(&get_file_list_state_006072f0),
    reinterpret_cast<void*>(&advance_file_list_visibility_00606a30),
    reinterpret_cast<void*>(&layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(&layout_child_bounds_00609f30),
    reinterpret_cast<void*>(&offset_multiline_control_005fda40),
    reinterpret_cast<void*>(&invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(&set_file_list_first_row_00606920),
    reinterpret_cast<void*>(&offset_file_list_child_rows_00606940),
    reinterpret_cast<void*>(&file_list_unused_00606950),
    reinterpret_cast<void*>(&get_file_list_first_row_00606960),
    reinterpret_cast<void*>(&get_file_list_row_range_00606970),
    reinterpret_cast<void*>(&fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(&reject_file_list_action_00605f70),
};
void* const layout_file_list_link_base_table_006f9870[1] = {
    reinterpret_cast<void*>(&pure_call_006c4ac0),
};
void* const layout_scroll_group_link_table_006f9874[2] = {
    reinterpret_cast<void*>(&enable_scroll_link_00606ca0),
    reinterpret_cast<void*>(&disable_scroll_link_00606cf0),
};
extern const float row_scrollbar_width_006f97d8 = 17.0f;
}
