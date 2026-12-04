#pragma once

#include "bff_lookup.h"

namespace nr2003::menus {

std::int32_t __fastcall glyph_advance_005fa480(BffResource*, void*, std::uint32_t);
std::int32_t __fastcall byte_advance_005fa4c0(BffResource*, void*, std::int8_t);
// Width modes retain all four bytes of the native stack arguments.
std::int32_t __fastcall text_width_005fa4d0(BffResource*, void*, const std::uint16_t*, std::int32_t, std::uint32_t);
std::int32_t __fastcall text_position_005fa620(BffResource*, void*, const std::uint16_t*, std::int32_t);
std::int32_t __fastcall byte_text_position_005fa760(BffResource*, void*, const char*, std::int32_t);
std::int32_t __fastcall byte_text_width_005fa7b0(BffResource*, void*, const char*, std::int32_t, std::uint32_t);
void __cdecl widen_font_bytes_005faa60(std::uint16_t*, const std::uint8_t*);
void check_bff_metrics();

}
