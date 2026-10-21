#include "window_dialog_virtual.h"
#include "resource_objects.h"

namespace nr2003::menus {
// Main 006EE8D0..006EE8D7; the next word is a float constant.
void* const dialog_listener_base_table_006ee8d0[2] = {
    reinterpret_cast<void*>(destroy_dialog_listener_base_00438c20),
    reinterpret_cast<void*>(pure_call_006c4ac0)
};

// Main 006F9608..006F962B.
void* const window_dialog_base_table_006f9608[9] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_window_dialog_006046a0),
    reinterpret_cast<void*>(window_dialog_ready_00604690)
};

// Main 006F962C..006F964F.
void* const file_dialog_table_006f962c[9] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_file_dialog_00604720),
    reinterpret_cast<void*>(file_dialog_ready_00604700)
};

// Main 006F9650..006F9663.
void* const file_dialog_listener_table_006f9650[5] = {
    reinterpret_cast<void*>(destroy_dialog_listener_006046e0),
    reinterpret_cast<void*>(cancel_dialog_listener_00602f60),
    reinterpret_cast<void*>(bind_dialog_listener_006046d0),
    reinterpret_cast<void*>(equal_dialog_listener_00604750),
    reinterpret_cast<void*>(less_dialog_listener_00604770)
};

// Main 006F9664..006F968B.
void* const error_dialog_table_006f9664[10] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_error_dialog_00604800),
    reinterpret_cast<void*>(error_dialog_ready_006047e0),
    reinterpret_cast<void*>(show_message_dialog_006039f0)
};

// Main 006F968C..006F96B3.
void* const message_dialog_table_006f968c[10] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_message_dialog_006047b0),
    reinterpret_cast<void*>(message_dialog_ready_00604790),
    reinterpret_cast<void*>(show_message_dialog_006039f0)
};

// Main 006F96B4..006F96DB.
void* const ok_cancel_dialog_table_006f96b4[10] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_ok_cancel_dialog_00604850),
    reinterpret_cast<void*>(ok_cancel_dialog_ready_00604830),
    reinterpret_cast<void*>(show_message_dialog_006039f0)
};

// Main 006F96DC..006F9703.
void* const yes_no_cancel_dialog_table_006f96dc[10] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_yes_no_cancel_dialog_006048a0),
    reinterpret_cast<void*>(yes_no_cancel_dialog_ready_00604880),
    reinterpret_cast<void*>(show_message_dialog_006039f0)
};

// Main 006F9704..006F972B.
void* const yes_no_delete_dialog_table_006f9704[10] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_yes_no_delete_dialog_006048f0),
    reinterpret_cast<void*>(yes_no_delete_dialog_ready_006048d0),
    reinterpret_cast<void*>(show_message_dialog_006039f0)
};

// Main 006F972C..006F9753.
void* const cancel_dialog_table_006f972c[10] = {
    reinterpret_cast<void*>(dialog_noop_005fae40),
    reinterpret_cast<void*>(dialog_noop_005fb700),
    reinterpret_cast<void*>(dialog_noop_005fb710),
    reinterpret_cast<void*>(dialog_noop_00436e40),
    reinterpret_cast<void*>(dialog_noop_00436e50),
    reinterpret_cast<void*>(dialog_false_005fb720),
    reinterpret_cast<void*>(dialog_false_00436e60),
    reinterpret_cast<void*>(destroy_cancel_dialog_00604940),
    reinterpret_cast<void*>(cancel_dialog_ready_00604920),
    reinterpret_cast<void*>(show_message_dialog_006039f0)
};

}
