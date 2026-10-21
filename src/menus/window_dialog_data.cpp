#include "window_dialog_data.h"

namespace nr2003::menus {
// Main zero-filled pointer words; 00F727C8 remains outside these owners.
void* volatile active_window_dialog_00f727c0[1]{};
void* volatile file_window_dialog_00f727c4[1]{};
void* volatile error_window_dialog_00f727cc[1]{};
void* volatile ok_cancel_window_dialog_00f727d0[1]{};
void* volatile yes_no_cancel_window_dialog_00f727d4[1]{};
void* volatile yes_no_delete_window_dialog_00f727d8[1]{};
void* volatile cancel_window_dialog_00f727dc[1]{};

// Main 00755F88..00755FA3, 00756060..0075607B, 00756140..0075615B.
WindowDialogCache file_dialog_cache_00755f88[1] = {{file_dialog_window_name_00755f58, nullptr,
    file_dialog_bindings_00755ec8, file_dialog_layout_name_00755f64, nullptr, nullptr, nullptr}};
WindowDialogCache error_dialog_cache_00756060[1] = {{error_dialog_window_name_00756028, nullptr,
    error_dialog_bindings_00755fe0, error_dialog_layout_name_00756034, nullptr, nullptr, nullptr}};
WindowDialogCache ok_cancel_dialog_cache_00756140[1] = {{ok_cancel_dialog_window_name_00756100, nullptr,
    ok_cancel_dialog_bindings_007560b8, ok_cancel_dialog_layout_name_00756110, nullptr, nullptr, nullptr}};
// Main 00756220..0075623B, 007562E0..007562FB, 00756354..0075636F.
WindowDialogCache yes_no_cancel_dialog_cache_00756220[1] = {{yes_no_cancel_dialog_window_name_00756200, nullptr,
    yes_no_cancel_dialog_bindings_007561a0, yes_no_cancel_dialog_layout_name_00756210, nullptr, nullptr, nullptr}};
WindowDialogCache yes_no_delete_dialog_cache_007562e0[1] = {{yes_no_delete_dialog_window_name_007562c8, nullptr,
    yes_no_delete_dialog_bindings_00756268, yes_no_delete_dialog_layout_name_007562d4, nullptr, nullptr, nullptr}};
WindowDialogCache cancel_dialog_cache_00756354[1] = {{cancel_dialog_window_name_0075633c, nullptr,
    cancel_dialog_bindings_0075630c, cancel_dialog_layout_name_00756348, nullptr, nullptr, nullptr}};

// Native string owners include their NUL terminators and exclude alignment padding.
const char file_dialog_window_name_00755f58[11] = "wufile.win";
const char file_dialog_layout_name_00755f64[11] = "wufile.lyt";
const char error_dialog_window_name_00756028[12] = "wuerror.win";
const char error_dialog_layout_name_00756034[12] = "wuerror.lyt";
const char ok_cancel_dialog_window_name_00756100[13] = "wuokcanc.win";
const char ok_cancel_dialog_layout_name_00756110[13] = "wuokcanc.lyt";
const char yes_no_cancel_dialog_window_name_00756200[13] = "wuyncanc.win";
const char yes_no_cancel_dialog_layout_name_00756210[13] = "wuyncanc.lyt";
const char yes_no_delete_dialog_window_name_007562c8[12] = "wuyndel.win";
const char yes_no_delete_dialog_layout_name_007562d4[12] = "wuyndel.lyt";
const char cancel_dialog_window_name_0075633c[11] = "wucanc.win";
const char cancel_dialog_layout_name_00756348[11] = "wucanc.lyt";
const char dialog_title_name_007563f4[12] = "txtWinTitle";
const char dialog_input_name_00756400[13] = "txtFileInput";
const char dialog_cancel_name_00756410[13] = "cancelbutton";
const char dialog_ok_name_00756420[9] = "okbutton";
const char dialog_file_list_name_0075642c[12] = "sclFileList";
const char dialog_message_name_00756438[8] = "msgtext";
const char dialog_no_name_00756440[9] = "nobutton";
const char dialog_yes_name_0075644c[10] = "yesbutton";
const char dialog_delete_name_00756458[13] = "deletebutton";
}
