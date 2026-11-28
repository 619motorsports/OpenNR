#pragma once

#include "renderer_texture_cache.h"
#include "main_image.h"
#include "main_surface_validation.h"

namespace nr2003::menus {

std::uint32_t __fastcall prepare_texture_names_005e9850(void*, void*, PapyFile*, const char*);
std::uint32_t __fastcall read_texture_surfaces_005ea270(void*, void*, PapyFile*, std::uint32_t);
std::uint32_t __stdcall skip_texture_surfaces_005ea460(PapyFile*);

}

namespace nr2003::server {
std::uint32_t __fastcall prepare_texture_names_005e9360(void*, void*, PapyFile*, const char*);
char* __cdecl read_texture_header_005e9250(PapyFile*, const char*, std::uint32_t);
std::uint32_t __fastcall read_texture_image_005e9510(void*, void*, PapyFile*, const char*, std::uint32_t);
std::uint32_t __fastcall load_texture_image_005e9ca0(
    void*, void*, const char*, PapyFile*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall read_texture_surfaces_005e9d80(void*, void*, PapyFile*, std::uint32_t);
std::uint32_t __stdcall skip_texture_surfaces_005e9f70(PapyFile*);
}

