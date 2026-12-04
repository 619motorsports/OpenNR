#pragma once
#include "layout_row_list_construction.h"
#include "layout_text_methods.h"
namespace nr2003::menus {
std::int32_t __fastcall append_row_list_text_00605640(void*, void*, const std::uint16_t*);
void* __fastcall row_text_end_00607390(void*, void*, void**);
void* __fastcall row_child_end_006073b0(void*, void*, void**);
void __fastcall discard_row_elements_006073d0(void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall append_file_list_text_00606460(void*, void*, const std::uint16_t*);
void __fastcall refresh_cached_layout_005fbca0(void*, void*);
}
