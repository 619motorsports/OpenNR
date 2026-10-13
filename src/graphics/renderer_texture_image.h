#pragma once

#include "renderer_texture_cache.h"
#include "main_image.h"

namespace nr2003::menus {

void __fastcall prepare_texture_names_005e9850(void*, void*, PapyFile*, const char*);
std::uint32_t __fastcall read_texture_surfaces_005ea270(void*, void*, PapyFile*, std::uint32_t);
std::uint32_t __stdcall skip_texture_surfaces_005ea460(PapyFile*);

// Original chunk validation remains a source dependency.
std::int32_t __cdecl skip_main_surface_005eb9c0(PapyFile*);

}

