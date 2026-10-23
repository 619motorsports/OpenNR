#pragma once
#include "layout_file_list_observers.h"
#include "layout_slider.h"
#include "profile_workflow.h"
#include "bff_metrics.h"
namespace nr2003::menus {
extern void* const layout_file_list_table_006f97e0[];
extern void* const layout_file_list_link_table_006f97dc[];
std::uint32_t __fastcall resize_file_list_rows_00604dd0(void*, void*);
std::uint32_t __fastcall clear_file_list_rows_00605510(void*, void*);
std::uint32_t __fastcall resize_file_list_scrollbar_005fecf0(void*, void*, std::uint32_t);
std::uint32_t __fastcall dispose_file_list_00606320(void*, void*);
std::uint32_t __fastcall clear_file_list_control_006063b0(void*, void*);
std::uint32_t __fastcall clear_scroll_list_control_00607040(void*, void*);
void* __fastcall destroy_file_list_00607310(void*, void*, std::uint32_t);
}
