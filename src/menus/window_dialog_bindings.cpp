#include "window_dialog_events.h"
#include "window_dialog_virtual.h"

namespace nr2003::menus {
const char dialog_binding_name_00755e80[9] = "okbutton";
const char dialog_binding_name_00755e8c[13] = "cancelbutton";
const char dialog_binding_name_00755e9c[12] = "sclFileList";
const char dialog_binding_name_00755ea8[13] = "txtFileInput";
const char dialog_binding_name_00755eb8[13] = "txtFileInput";
const char dialog_binding_name_00755fc0[9] = "okbutton";
const char dialog_binding_name_00755fcc[13] = "cancelbutton";
const char dialog_binding_name_00756098[9] = "okbutton";
const char dialog_binding_name_007560a4[13] = "cancelbutton";
const char dialog_binding_name_00756178[10] = "yesbutton";
const char dialog_binding_name_00756184[13] = "cancelbutton";
const char dialog_binding_name_00756194[9] = "nobutton";
const char dialog_binding_name_0075623c[10] = "yesbutton";
const char dialog_binding_name_00756248[13] = "deletebutton";
const char dialog_binding_name_00756258[9] = "nobutton";
const char dialog_binding_name_007562fc[13] = "cancelbutton";

// Main 00755EC8..00755F57, including the full zero sentinel.
WindowDialogBinding file_dialog_bindings_00755ec8[6] = {
    {dialog_binding_name_00755e80, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABE},
    {dialog_binding_name_00755e8c, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABC},
    {dialog_binding_name_00755e9c, 0xAAA4000, 4, nullptr, reinterpret_cast<void*>(copy_file_dialog_selection_006030c0), 0x0},
    {dialog_binding_name_00755ea8, 0xAAA0002, 6, nullptr, reinterpret_cast<void*>(enable_file_dialog_action_00603160), 0x0},
    {dialog_binding_name_00755eb8, 0xAAA0001, 6, nullptr, reinterpret_cast<void*>(disable_file_dialog_action_006031c0), 0x0},
    {},
};

// Main 00755FE0..00756027, including the full zero sentinel.
WindowDialogBinding error_dialog_bindings_00755fe0[3] = {
    {dialog_binding_name_00755fc0, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABE},
    {dialog_binding_name_00755fcc, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABC},
    {},
};

// Main 007560B8..007560FF, including the full zero sentinel.
WindowDialogBinding ok_cancel_dialog_bindings_007560b8[3] = {
    {dialog_binding_name_00756098, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABE},
    {dialog_binding_name_007560a4, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABC},
    {},
};

// Main 007561A0..007561FF, including the full zero sentinel.
WindowDialogBinding yes_no_cancel_dialog_bindings_007561a0[4] = {
    {dialog_binding_name_00756178, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABE},
    {dialog_binding_name_00756184, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABC},
    {dialog_binding_name_00756194, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABD},
    {},
};

// Main 00756268..007562C7, including the full zero sentinel.
WindowDialogBinding yes_no_delete_dialog_bindings_00756268[4] = {
    {dialog_binding_name_0075623c, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABE},
    {dialog_binding_name_00756248, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xAC0},
    {dialog_binding_name_00756258, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABC},
    {},
};

// Main 0075630C..0075633B, including the full zero sentinel.
WindowDialogBinding cancel_dialog_bindings_0075630c[2] = {
    {dialog_binding_name_007562fc, 0xAAA0000, 3, nullptr, reinterpret_cast<void*>(set_dialog_result_00603de0), 0xABC},
    {},
};
}
