#pragma once
#include "layout_file_list_lifecycle.h"
namespace nr2003::menus {
std::uint32_t __fastcall dispatch_file_list_input_006060b0(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall tick_file_list_rows_00604ef0(void*, void*);
std::uint32_t __fastcall offset_file_list_rows_00605080(void*, void*, std::uint32_t);
std::uint32_t __fastcall select_file_list_popup_00605b80(void*, void*, std::uint32_t);
std::uint32_t __fastcall notify_file_list_range_observers_00605f80(void*, void*);
std::uint32_t __fastcall offset_file_list_child_rows_00606940(void*, void*, std::uint32_t);
}
