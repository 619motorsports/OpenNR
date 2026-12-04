#pragma once
#include "layout_radio_group.h"
#include "button_audio_input.h"
#include "window_dialog_events.h"
#include "view_manager_pump.h"

namespace nr2003::menus {
extern void* const layout_selection_group_table_006fa9f0[32];
void* __fastcall initialize_layout_control_0061b270(void*, void*, LayoutCursor*);
std::uint32_t __fastcall close_selection_group_0061b460(void*, void*);
std::uint32_t __fastcall open_selection_group_0061b4b0(void*, void*);
std::uint32_t __fastcall close_selection_group_word_0061b500(void*, void*, std::uint32_t);
std::uint32_t __fastcall append_selection_group_child_0061b510(void*, void*, void*);
std::uint32_t __fastcall selection_group_reply_0061b530(void*, void*, std::uint32_t);
std::uint32_t __fastcall handle_selection_group_event_0061b540(void*, void*, void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall selection_group_noop_0061b620(void*, void*);
void* __fastcall destroy_selection_group_0061b630(void*, void*, std::uint32_t);
std::uint32_t __fastcall bind_file_list_text_control_00606400(void*, void*, void*);
std::int32_t __fastcall file_list_child_selection_00606840(void*, void*);
std::int32_t __fastcall file_list_selection_006070a0(void*, void*);
std::uint32_t __fastcall focus_file_list_control_006070c0(void*, void*);
std::uint32_t __fastcall clear_file_list_group_state_00607200(void*, void*);
std::uint32_t __fastcall refresh_file_list_parent_00607280(void*, void*);
}
