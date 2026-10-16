#pragma once

#include "layout_controls.h"

namespace nr2003::menus {
extern const std::uint16_t layout_integer_format_00756618[];
std::uint32_t __cdecl layout_text_length_005fa9d0(const std::uint16_t*);
std::uint16_t* __cdecl copy_layout_text_005fa9f0(std::uint16_t*, const std::uint16_t*);
std::uint32_t __cdecl equal_layout_text_005faa90(const std::uint16_t*, const std::uint16_t*);
void* __fastcall layout_draw_origin_005fdb50(void*, void*);
std::uint32_t __fastcall layout_font_top_006029c0(void*, void*);
std::uint32_t __fastcall get_layout_text_origin_006029f0(void*, void*, std::uint32_t*, std::uint32_t*);
std::uint32_t __fastcall set_layout_text_origin_00602a10(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall move_layout_text_origin_00602a30(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall set_layout_text_width_00602a60(void*, void*, std::uint32_t);
std::uint32_t __fastcall layout_text_ready_00602a70(void*, void*);
void __fastcall dispose_layout_text_00615300(void*, void*);
void* __fastcall destroy_layout_text_00616f80(void*, void*, std::uint32_t);
void __fastcall draw_layout_text_00615340(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall set_layout_byte_text_00615400(void*, void*, const std::uint8_t*);
std::uint32_t __fastcall replace_layout_text_00615450(void*, void*, const std::uint16_t*);
std::uint32_t __fastcall set_layout_font_006154f0(void*, void*, void*);
std::uint32_t __fastcall layout_text_fits_006155d0(void*, void*, const std::uint16_t*);
std::uint32_t __fastcall layout_integer_fits_00615600(void*, void*, std::int32_t);
std::uint32_t __fastcall set_layout_text_color_00616f60(void*, void*, std::uint32_t);
}
