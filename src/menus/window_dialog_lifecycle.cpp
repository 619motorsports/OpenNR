#include "window_dialogs.h"
#include "profile_workflow.h"

namespace nr2003::menus {
namespace {
void release_dialog(void* volatile* slot) {
    if (auto* dialog = *slot) {
        profile_detail::invoke<void>(dialog, 0x1C, 1u);
        *slot = nullptr;
    }
}
}

// Main 00603DF0..00603EC1. Failure cleanup has a distinct order.
std::uint8_t __cdecl begin_window_dialogs_00603df0() {
    auto* dialog = create_error_dialog_00603a30();
    *error_window_dialog_00f727cc = dialog;
    if (!dialog) goto failed;
    dialog = create_ok_cancel_dialog_00603ad0();
    *ok_cancel_window_dialog_00f727d0 = dialog;
    if (!dialog) goto failed;
    dialog = create_yes_no_cancel_dialog_00603b90();
    *yes_no_cancel_window_dialog_00f727d4 = dialog;
    if (!dialog) goto failed;
    dialog = create_yes_no_delete_dialog_00603c70();
    *yes_no_delete_window_dialog_00f727d8 = dialog;
    if (!dialog) goto failed;
    dialog = create_cancel_dialog_00603d50();
    *cancel_window_dialog_00f727dc = dialog;
    if (!dialog) goto release_remaining;
    dialog = create_file_dialog_00603220();
    *file_window_dialog_00f727c4 = dialog;
    if (dialog) return 1;
failed:
    release_dialog(cancel_window_dialog_00f727dc);
release_remaining:
    release_dialog(yes_no_cancel_window_dialog_00f727d4);
    release_dialog(yes_no_delete_window_dialog_00f727d8);
    release_dialog(ok_cancel_window_dialog_00f727d0);
    release_dialog(error_window_dialog_00f727cc);
    return 0;
}

// Main 00603ED0..00603F64. Clear each slot after its callback.
void __cdecl end_window_dialogs_00603ed0() {
    release_dialog(error_window_dialog_00f727cc);
    release_dialog(ok_cancel_window_dialog_00f727d0);
    release_dialog(yes_no_cancel_window_dialog_00f727d4);
    release_dialog(yes_no_delete_window_dialog_00f727d8);
    release_dialog(cancel_window_dialog_00f727dc);
    release_dialog(file_window_dialog_00f727c4);
    *active_window_dialog_00f727c0 = nullptr;
}
}
