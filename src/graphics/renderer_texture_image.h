#pragma once

#include "renderer_texture_cache.h"
#include "main_image.h"
#include "main_surface_validation.h"

namespace nr2003::menus {

std::uint32_t __fastcall prepare_texture_names_005e9850(void*, void*, PapyFile*, const char*);
std::uint32_t __fastcall read_texture_surfaces_005ea270(void*, void*, PapyFile*, std::uint32_t);
std::uint32_t __stdcall skip_texture_surfaces_005ea460(PapyFile*);

}

