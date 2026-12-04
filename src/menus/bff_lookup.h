#pragma once

#include "bff_input.h"

namespace nr2003::menus {

ResourceNodeBase** __fastcall find_bff_glyph_005fab80(ResourceTree*, void*, ResourceNodeBase**, const BffKeyGlyph*);
BffGlyph* __fastcall copy_bff_glyph_005fa1a0(BffResource*, void*, BffGlyph*, std::uint32_t);
std::uint32_t __fastcall bff_glyph_index_005fa180(BffResource*, void*, std::uint32_t);
void check_bff_lookup();

}
