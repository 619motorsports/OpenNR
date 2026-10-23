#pragma once
#include "layout_file_list_lifecycle.h"
#include "view_object_initialize.h"
namespace nr2003::menus {
extern void* const layout_row_list_table_006f9768[];
extern const char row_list_up_name_00756468[];
extern const char row_list_down_name_00756480[];
void* __fastcall initialize_row_list_00604b10(void*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const std::uint32_t*, std::uint32_t, void*);
std::uint32_t __fastcall dispose_row_list_00604ca0(void*, void*);
void* __fastcall destroy_row_list_006072c0(void*, void*, std::uint32_t);
}
