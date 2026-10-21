#pragma once

#include "window_dialogs.h"

namespace nr2003::menus {
extern void* const dialog_listener_base_table_006ee8d0[2];

void __fastcall dialog_noop_005fae40(void*, void*);
void __fastcall dialog_noop_005fb700(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall dialog_noop_005fb710(void*, void*);
void __fastcall dialog_noop_00436e40(void*, void*);
void __fastcall dialog_noop_00436e50(void*, void*);
std::uint8_t __fastcall dialog_false_005fb720(void*, void*);
std::uint8_t __fastcall dialog_false_00436e60(void*, void*, std::uint32_t);

void __fastcall dispose_window_dialog_00602ed0(void*, void*);
void* __fastcall destroy_window_dialog_006046a0(void*, void*, std::uint32_t);
void* __fastcall destroy_file_dialog_00604720(void*, void*, std::uint32_t);
void* __fastcall destroy_message_dialog_006047b0(void*, void*, std::uint32_t);
void* __fastcall destroy_error_dialog_00604800(void*, void*, std::uint32_t);
void* __fastcall destroy_ok_cancel_dialog_00604850(void*, void*, std::uint32_t);
void* __fastcall destroy_yes_no_cancel_dialog_006048a0(void*, void*, std::uint32_t);
void* __fastcall destroy_yes_no_delete_dialog_006048f0(void*, void*, std::uint32_t);
void* __fastcall destroy_cancel_dialog_00604940(void*, void*, std::uint32_t);

std::uint32_t __fastcall window_dialog_ready_00604690(void*, void*);
std::uint32_t __fastcall file_dialog_ready_00604700(void*, void*);
std::uint32_t __fastcall message_dialog_ready_00604790(void*, void*);
std::uint32_t __fastcall error_dialog_ready_006047e0(void*, void*);
std::uint32_t __fastcall ok_cancel_dialog_ready_00604830(void*, void*);
std::uint32_t __fastcall yes_no_cancel_dialog_ready_00604880(void*, void*);
std::uint32_t __fastcall yes_no_delete_dialog_ready_006048d0(void*, void*);
std::uint32_t __fastcall cancel_dialog_ready_00604920(void*, void*);

void* __fastcall destroy_dialog_listener_base_00438c20(void*, void*, std::uint32_t);
void* __fastcall destroy_dialog_listener_006046e0(void*, void*, std::uint32_t);
void __fastcall cancel_dialog_listener_00602f60(void*, void*);
void __fastcall bind_dialog_listener_006046d0(void*, void*, void*);
std::uint32_t __fastcall equal_dialog_listener_00604750(void*, void*, const void*);
std::uint8_t __fastcall less_dialog_listener_00604770(void*, void*, const void*);

void __fastcall set_dialog_result_00603de0(void*, void*, std::uint32_t);
std::uint32_t __fastcall show_message_dialog_006039f0(void*, void*, const std::uint8_t*);
void __fastcall run_window_dialog_00602f10(void*, void*, std::uint32_t);
void __cdecl detach_dialog_session_0060ea20(void*);
void __fastcall notify_dialog_session_0060fc50(ViewManager*, void*, void*);
std::uint8_t __cdecl select_dialog_session_0060eb60(void*);
void __fastcall clear_dialog_message_005fce80(void*, void*);
std::uint32_t __fastcall set_dialog_message_005fd0a0(void*, void*, const std::uint8_t*);
}
