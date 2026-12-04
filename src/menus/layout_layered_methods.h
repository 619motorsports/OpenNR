#pragma once

#include "layout_layered_state.h"
#include "layout_text_methods.h"
#include "view_tables.h"

namespace nr2003::menus {
void __fastcall dispose_layered_text_00616a60(void*, void*);
void* __fastcall destroy_layered_text_006170f0(void*, void*, std::uint32_t);
void __fastcall draw_layered_text_00616d20(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall replace_layered_text_00616dd0(void*, void*, const std::uint16_t*);
std::uint32_t __fastcall set_layered_catalog_text_00616ea0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_layered_byte_text_00616ef0(void*, void*, const std::uint8_t*);
std::uint32_t __fastcall move_layered_anchor_006170d0(void*, void*, std::uint32_t, std::uint32_t);
}
