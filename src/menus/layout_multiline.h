#pragma once

#include "layout_text_methods.h"

namespace nr2003::menus {
extern void* const layout_multiline_control_table_006f8f78[];
extern void* const layout_multiline_sprite_table_006f8f10[];
extern void* const layout_multiline_base_table_006f9010[];
void* __fastcall initialize_layout_values_00609af0(void*, void*, const char*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall initialize_multiline_base_005fdb60(void*, void*, const char*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall initialize_multiline_sprite_005fc9b0(void*, void*, const std::uint32_t*, const char*, std::uint32_t, std::uint32_t, std::uint32_t);
void* __fastcall initialize_layout_control_005fcac0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall normalize_multiline_scroll_005fcca0(void*, void*);
std::uint32_t __fastcall multiline_row_count_005fccc0(void*, void*);
std::uint32_t __fastcall multiline_scroll_row_005fccd0(void*, void*);
std::uint16_t* __fastcall split_multiline_text_005fcde0(void*, void*, std::uint16_t*, std::uint16_t*, std::int32_t);
std::uint16_t* __fastcall restore_multiline_break_005fce60(void*, void*, std::uint16_t*, std::uint32_t);
std::uint32_t __fastcall clear_multiline_rows_005fcee0(void*, void*);
std::uint32_t __fastcall set_layout_text_005fcf60(void*, void*, const std::uint16_t*);
std::uint32_t __fastcall append_multiline_text_005fd1f0(void*, void*, std::uint16_t*);
std::uint32_t __fastcall insert_multiline_text_005fd220(void*, void*, std::uint16_t*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl multiline_kind_005fdc50(std::uint32_t);
void* __cdecl multiline_child_005fdc90(void*);
std::uint32_t __fastcall select_multiline_row_005fdd50(void*, void*, std::uint32_t);
std::uint32_t __fastcall layout_control_kind_00609e80(void*, void*);
std::uint32_t __fastcall layout_control_identifier_00609ea0(void*, void*);
void __fastcall invalidate_layout_child_00609e70(void*, void*);
void __fastcall draw_multiline_text_005fd470(void*, void*, std::uint32_t, std::uint32_t);
void __fastcall dispose_multiline_sprite_005fca70(void*, void*);
void* __fastcall destroy_multiline_sprite_005fd930(void*, void*, std::uint32_t);
}
