#pragma once
#include "ogl_texture_upload.h"

namespace nr::graphics {
extern const std::uint8_t ogl_pbuffer_table_100659e4[];
extern const std::uint8_t ogl_pbuffer_base_table_100659d0[];

void __fastcall initialize_ogl_pbuffer_10012040(void*);
void __fastcall acquire_ogl_renderer_pbuffer_10014bfe(OglRendererStorage*);
void* __fastcall construct_ogl_pbuffer_10015bb0(void*);
void __fastcall retain_ogl_renderer_pbuffer_10014c7f(OglRendererStorage*);
void __fastcall destroy_ogl_pbuffer_10012020(void*);
void __fastcall release_ogl_pbuffer_10012450(void*);
void* __fastcall delete_ogl_pbuffer_10015700(void*, void*, std::uint8_t);
}
