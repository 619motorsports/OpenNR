#pragma once

#include <cstdint>

namespace nr2003::menus {
void* __fastcall initialize_layout_editor_text_00617900(
    void*, void*, const std::uint32_t*, std::uint32_t, const char*,
    std::uint32_t, std::uint32_t, std::uint32_t, void*);
void __fastcall move_layout_editor_top_line_00618910(void*, void*, std::int32_t);
void __fastcall draw_layout_editor_text_006180d0(void*, void*, std::uint32_t, std::uint32_t);

void __fastcall place_layout_editor_caret_00617fb0(void*, void*, std::int32_t, std::int32_t);
bool __fastcall layout_editor_caret_left_00617b10(void*, void*);
bool __fastcall layout_editor_caret_right_00617b60(void*, void*);
bool __fastcall layout_editor_caret_line_start_00617bc0(void*, void*);
bool __fastcall layout_editor_caret_line_end_00617c00(void*, void*);
bool __fastcall layout_editor_caret_up_00617c50(void*, void*);
bool __fastcall layout_editor_caret_down_00617cb0(void*, void*);
bool __fastcall layout_editor_caret_page_up_00617d10(void*, void*);
bool __fastcall layout_editor_caret_page_down_00617dc0(void*, void*);
bool __fastcall insert_layout_editor_byte_00618030(void*, void*, std::uint32_t);
bool __fastcall delete_layout_editor_byte_00618080(void*, void*, std::uint32_t);
}
