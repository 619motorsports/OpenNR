#pragma once
#include "menus/layout_multiline.h"
#include "menus/bff_metrics.h"

namespace nr2003::menus {
std::uint32_t __fastcall handle_multiline_key_005fcbb0(void*, void*, const std::uint32_t*);
std::uint32_t __fastcall multiline_max_scroll_005fcce0(void*, void*);
std::uint32_t __fastcall set_multiline_scroll_005fccf0(void*, void*, std::uint32_t);
std::uint32_t __fastcall scroll_multiline_backward_005fcd30(void*, void*, std::uint32_t);
std::uint32_t __fastcall scroll_multiline_forward_005fcd90(void*, void*, std::uint32_t);
std::uint32_t* __fastcall multiline_content_rectangle_005fd600(void*, void*, std::uint32_t*);
void __fastcall draw_multiline_child_005fd6a0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t* __fastcall measure_multiline_text_005fd6c0(void*, void*, std::uint32_t*);
std::uint32_t __fastcall set_multiline_child_scroll_005fd810(void*, void*, std::uint32_t);
std::uint32_t __fastcall offset_multiline_child_scroll_005fd830(void*, void*, std::uint32_t);
std::uint32_t __fastcall multiline_child_selection_005fd890(void*, void*);
std::uint32_t* __fastcall multiline_scroll_range_005fd8a0(void*, void*, std::uint32_t*);
std::uint32_t __fastcall compare_multiline_row_005fd8c0(void*, void*, std::uint32_t);
std::uint32_t __fastcall notify_multiline_scroll_005fd8e0(void*, void*);
std::uint32_t __fastcall multiline_state_005fda00(void*, void*);
std::uint32_t __fastcall offset_multiline_control_005fda40(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall notify_multiline_selection_005fdc00(void*, void*, std::uint32_t);
std::uint32_t __fastcall notify_multiline_range_005fdc20(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall propagate_multiline_selection_005fde70(void*, void*, void*, std::uint32_t);
std::uint32_t* __fastcall layout_control_rectangle_00609eb0(void*, void*, std::uint32_t*);
}
