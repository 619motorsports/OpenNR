#pragma once
#include "../platform/msvc_alias.h"

#include "window_services.h"
#include "view_manager.h"

namespace nr2003::menus {
// Exact native pointer-word owners.
extern void* volatile active_window_dialog_00f727c0[];
extern void* volatile file_window_dialog_00f727c4[];
extern void* volatile error_window_dialog_00f727cc[];
extern void* volatile ok_cancel_window_dialog_00f727d0[];
extern void* volatile yes_no_cancel_window_dialog_00f727d4[];
extern void* volatile yes_no_delete_window_dialog_00f727d8[];
extern void* volatile cancel_window_dialog_00f727dc[];
struct WindowDialogCache {
    const char* window_file;
    void* header;
    void* bindings;
    const char* layout_file;
    void* records;
    void* load_callback;
    void* unload_callback;
};
NR_ASSERT_LAYOUT_32((sizeof(WindowDialogCache) == 0x1C), "");
NR_ASSERT_LAYOUT_32((offsetof(WindowDialogCache, header) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(WindowDialogCache, unload_callback) == 0x18), "");
extern WindowDialogCache file_dialog_cache_00755f88[1], error_dialog_cache_00756060[1];
extern WindowDialogCache ok_cancel_dialog_cache_00756140[1], yes_no_cancel_dialog_cache_00756220[1];
extern WindowDialogCache yes_no_delete_dialog_cache_007562e0[1], cancel_dialog_cache_00756354[1];
// Source-owned native virtual tables; see window_dialog_tables.cpp.
extern void* const window_dialog_base_table_006f9608[];
extern void* const file_dialog_table_006f962c[];
extern void* const file_dialog_listener_table_006f9650[];
extern void* const error_dialog_table_006f9664[];
extern void* const message_dialog_table_006f968c[];
extern void* const ok_cancel_dialog_table_006f96b4[];
extern void* const yes_no_cancel_dialog_table_006f96dc[];
extern void* const yes_no_delete_dialog_table_006f9704[];
extern void* const cancel_dialog_table_006f972c[];
extern const char dialog_title_name_007563f4[], dialog_input_name_00756400[];
extern const char dialog_cancel_name_00756410[], dialog_ok_name_00756420[];
extern const char dialog_file_list_name_0075642c[], dialog_message_name_00756438[];
extern const char dialog_no_name_00756440[], dialog_yes_name_0075644c[], dialog_delete_name_00756458[];
std::uint8_t __cdecl file_dialog_character_filter_00602fa0(std::uint32_t, std::uint32_t);

void* __cdecl create_file_dialog_00603220();
void* __cdecl create_error_dialog_00603a30();
void* __cdecl create_ok_cancel_dialog_00603ad0();
void* __cdecl create_yes_no_cancel_dialog_00603b90();
void* __cdecl create_yes_no_delete_dialog_00603c70();
void* __cdecl create_cancel_dialog_00603d50();
void* __fastcall initialize_window_dialog_00602e80(void*, void*, void*);
void __cdecl attach_dialog_session_0060ea40(void*);
void __fastcall prepare_dialog_session_0060fc20(ViewManager*, void*, void*);
void* __fastcall next_dialog_session_0060f870(ViewManager*, void*, void*);
std::uint8_t __fastcall append_dialog_listener_00601ec0(void*, void*, void*);
std::uint8_t __fastcall find_dialog_button_005fbdd0(void*, void*, void**, const char*);
std::uint8_t __fastcall find_dialog_action_005fbec0(void*, void*, void**, const char*);
std::uint8_t __fastcall find_dialog_input_005fbf30(void*, void*, void**, const char*);
std::uint8_t __fastcall find_dialog_title_005fbf80(void*, void*, void**, const char*);
std::uint8_t __fastcall find_dialog_message_005fc020(void*, void*, void**, const char*);
std::uint8_t __fastcall find_dialog_file_list_005fc260(void*, void*, void**, const char*);
}
