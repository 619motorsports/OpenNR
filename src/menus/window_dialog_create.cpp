#include "window_dialogs.h"
#include "application_profile.h"
#include "view_object_initialize.h"
#include "profile_workflow.h"
#include "core/crt_locale.h"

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
