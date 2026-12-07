#include "../platform/ptr32.h"
#include "window_dialogs.h"
#include "profile_workflow.h"
#include "application_profile.h"
#include "view_object_initialize.h"
#include "core/crt_locale.h"
#include "window_dialog_virtual.h"
#include "resource_objects.h"
#include "window_dialog_data.h"
#include "window_dialog_events.h"

// === src/menus/window_dialog_lifecycle.cpp ===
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

// === src/menus/window_dialog_create.cpp ===
namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// Main 00602FA0..00602FED uses only the low character byte.
std::uint8_t __cdecl file_dialog_character_filter_00602fa0(std::uint32_t position, std::uint32_t character) {
    const auto byte = static_cast<std::uint8_t>(character);
    if (position == 0 && byte == ' ') return 0;
    return core::is_alpha_006c4bfe(byte) || core::is_digit_006c4c7c(byte) || byte == '_' || byte == ' ';
}

// Main 00602E80..00602ECE.
void* __fastcall initialize_window_dialog_00602e80(void* dialog, void*, void* cache) {
    field<void* const*>(dialog, 0) = window_dialog_base_table_006f9608;
    field<void*>(dialog, 0xC) = nullptr;
    field<void*>(dialog, 4) = nullptr;
    if (load_profile_cache_005fc5a0(cache)) {
        field<void*>(dialog, 0xC) = cache;
        auto* session = create_profile_session_00619cf0(cache);
        field<void*>(dialog, 4) = session;
        if (session) {
            field<void*>(session, 0x3D) = dialog;
            attach_dialog_session_0060ea40(session);
        }
    }
    return dialog;
}

// Main 00603A30..00603ACA.
void* __cdecl create_error_dialog_00603a30() {
    void* allocation;
    void* action;
    if (!mem_allocate_005cfce4(&allocation, 0x15) || !allocation) return nullptr;
    void* const dialog = allocation;
    initialize_window_dialog_00602e80(dialog, nullptr, error_dialog_cache_00756060);
    auto* session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = message_dialog_table_006f968c;
    if (session) find_dialog_message_005fc020(session, nullptr,
        reinterpret_cast<void**>(static_cast<std::uint8_t*>(dialog) + 0x10), dialog_message_name_00756438);
    session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = error_dialog_table_006f9664;
    field<std::uint8_t>(dialog, 0x14) = session ? find_dialog_action_005fbec0(session, nullptr, &action, dialog_ok_name_00756420) : 0;
    if (!invoke<std::uint8_t>(dialog, 0x20)) {
        invoke<void>(dialog, 0x1C, 1u);
        return nullptr;
    }
    if (auto* current = field<void*>(dialog, 4)) invoke<void>(current, 0x54, 0u);
    return dialog;
}

// Main 00603AD0..00603B89.
void* __cdecl create_ok_cancel_dialog_00603ad0() {
    void* allocation;
    void* action;
    if (!mem_allocate_005cfce4(&allocation, 0x19) || !allocation) return nullptr;
    void* const dialog = allocation;
    initialize_window_dialog_00602e80(dialog, nullptr, ok_cancel_dialog_cache_00756140);
    auto* session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = message_dialog_table_006f968c;
    if (session) find_dialog_message_005fc020(session, nullptr,
        reinterpret_cast<void**>(static_cast<std::uint8_t*>(dialog) + 0x10), dialog_message_name_00756438);
    session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = ok_cancel_dialog_table_006f96b4;
    field<std::uint8_t>(dialog, 0x14) = session &&
        find_dialog_button_005fbdd0(session, nullptr, reinterpret_cast<void**>(static_cast<std::uint8_t*>(dialog) + 0x15), dialog_ok_name_00756420) &&
        find_dialog_action_005fbec0(field<void*>(dialog, 4), nullptr, &action, dialog_cancel_name_00756410);
    if (invoke<std::uint8_t>(dialog, 0x20)) return dialog;
    invoke<void>(dialog, 0x1C, 1u);
    return nullptr;
}

// Main 00603B90..00603C62.
void* __cdecl create_yes_no_cancel_dialog_00603b90() {
    void* allocation;
    void* action;
    if (!mem_allocate_005cfce4(&allocation, 0x15) || !allocation) return nullptr;
    void* const dialog = allocation;
    initialize_window_dialog_00602e80(dialog, nullptr, yes_no_cancel_dialog_cache_00756220);
    auto* session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = message_dialog_table_006f968c;
    if (session) find_dialog_message_005fc020(session, nullptr,
        reinterpret_cast<void**>(static_cast<std::uint8_t*>(dialog) + 0x10), dialog_message_name_00756438);
    session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = yes_no_cancel_dialog_table_006f96dc;
    field<std::uint8_t>(dialog, 0x14) = session &&
        find_dialog_action_005fbec0(session, nullptr, &action, dialog_yes_name_0075644c) &&
        find_dialog_action_005fbec0(session, nullptr, &action, dialog_cancel_name_00756410) &&
        find_dialog_action_005fbec0(session, nullptr, &action, dialog_no_name_00756440);
    if (invoke<std::uint8_t>(dialog, 0x20)) return dialog;
    invoke<void>(dialog, 0x1C, 1u);
    return nullptr;
}

// Main 00603C70..00603D42.
void* __cdecl create_yes_no_delete_dialog_00603c70() {
    void* allocation;
    void* action;
    if (!mem_allocate_005cfce4(&allocation, 0x15) || !allocation) return nullptr;
    void* const dialog = allocation;
    initialize_window_dialog_00602e80(dialog, nullptr, yes_no_delete_dialog_cache_007562e0);
    auto* session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = message_dialog_table_006f968c;
    if (session) find_dialog_message_005fc020(session, nullptr,
        reinterpret_cast<void**>(static_cast<std::uint8_t*>(dialog) + 0x10), dialog_message_name_00756438);
    session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = yes_no_delete_dialog_table_006f9704;
    field<std::uint8_t>(dialog, 0x14) = session &&
        find_dialog_action_005fbec0(session, nullptr, &action, dialog_yes_name_0075644c) &&
        find_dialog_action_005fbec0(session, nullptr, &action, dialog_delete_name_00756458) &&
        find_dialog_action_005fbec0(session, nullptr, &action, dialog_no_name_00756440);
    if (invoke<std::uint8_t>(dialog, 0x20)) return dialog;
    invoke<void>(dialog, 0x1C, 1u);
    return nullptr;
}

// Main 00603D50..00603DDC.
void* __cdecl create_cancel_dialog_00603d50() {
    void* allocation;
    void* action;
    if (!mem_allocate_005cfce4(&allocation, 0x15) || !allocation) return nullptr;
    void* const dialog = allocation;
    initialize_window_dialog_00602e80(dialog, nullptr, cancel_dialog_cache_00756354);
    auto* session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = message_dialog_table_006f968c;
    if (session) find_dialog_message_005fc020(session, nullptr,
        reinterpret_cast<void**>(static_cast<std::uint8_t*>(dialog) + 0x10), dialog_message_name_00756438);
    session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = cancel_dialog_table_006f972c;
    field<std::uint8_t>(dialog, 0x14) = session ? find_dialog_action_005fbec0(session, nullptr, &action, dialog_cancel_name_00756410) : 0;
    if (invoke<std::uint8_t>(dialog, 0x20)) return dialog;
    invoke<void>(dialog, 0x1C, 1u);
    return nullptr;
}

// Main 00603220..0060334C. Each lookup reloads the session pointer.
void* __cdecl create_file_dialog_00603220() {
    void* allocation;
    if (!mem_allocate_005cfce4(&allocation, 0x12F) || !allocation) return nullptr;
    void* const dialog = allocation;
    initialize_window_dialog_00602e80(dialog, nullptr, file_dialog_cache_00755f88);
    auto* bytes = static_cast<std::uint8_t*>(dialog);
    auto* listener = bytes + 0x127;
    field<std::uint32_t>(listener, 4) = 0;
    field<void* const*>(listener, 0) = file_dialog_listener_table_006f9650;
    auto* session = field<void*>(dialog, 4);
    field<void* const*>(dialog, 0) = file_dialog_table_006f962c;
    if (session) {
        field<std::uint8_t>(dialog, 0x124) =
            find_dialog_file_list_005fc260(session, nullptr, reinterpret_cast<void**>(bytes + 0x110), dialog_file_list_name_0075642c) &&
            find_dialog_button_005fbdd0(field<void*>(dialog, 4), nullptr, reinterpret_cast<void**>(bytes + 0x114), dialog_ok_name_00756420) &&
            find_dialog_button_005fbdd0(field<void*>(dialog, 4), nullptr, reinterpret_cast<void**>(bytes + 0x118), dialog_cancel_name_00756410) &&
            find_dialog_input_005fbf30(field<void*>(dialog, 4), nullptr, reinterpret_cast<void**>(bytes + 0x11C), dialog_input_name_00756400) &&
            find_dialog_title_005fbf80(field<void*>(dialog, 4), nullptr, reinterpret_cast<void**>(bytes + 0x120), dialog_title_name_007563f4);
        if (auto* input = field<void*>(dialog, 0x11C)) {
            auto* table = field<const volatile std::uintptr_t*>(listener, 0);
            field<void*>(input, 0x1D9) = reinterpret_cast<void*>(file_dialog_character_filter_00602fa0);
            reinterpret_cast<void(__thiscall*)(void*, void*)>(table[2])(listener, dialog);
            append_dialog_listener_00601ec0(field<void*>(dialog, 0x11C), nullptr, listener);
        }
    } else field<std::uint8_t>(dialog, 0x124) = 0;
    if (invoke<std::uint8_t>(dialog, 0x20)) return dialog;
    invoke<void>(dialog, 0x1C, 1u);
    return nullptr;
}
}

// === src/menus/window_dialog_tables.cpp ===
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

// === src/menus/window_dialog_data.cpp ===
namespace nr2003::menus {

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

// === src/menus/window_dialog_bindings.cpp ===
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

// === src/menus/window_dialog_state_setter.cpp ===
namespace nr2003::menus {

// Main 0060B1D0..0060B1F2 retains the caller home and virtual tail transfer.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) void __fastcall set_layout_child_state_0060b1d0(
    void* object, void*, std::uint32_t volatile argument) {
    using Word = std::uint32_t;
    using Apply = void (__fastcall*)(void*, void*, Word);
    const Word state = argument;
    const Word address = nr::platform::ptr_to_u32(object);
    if (*reinterpret_cast<const volatile Word*>(address + 0x1aeu) == state) return;
    const Word table = *reinterpret_cast<const volatile Word*>(address);
    *reinterpret_cast<volatile Word*>(address + 0x1aeu) = state;
    reinterpret_cast<Apply*>(table)[0x80u / 4u](object, reinterpret_cast<void*>(table), state);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)
