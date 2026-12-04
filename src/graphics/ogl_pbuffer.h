#pragma once
#include "ogl_texture_upload.h"

namespace nr::graphics {
extern const void* const ogl_pbuffer_table_100659e4[5];
extern const void* const ogl_pbuffer_base_table_100659d0[5];

void __fastcall initialize_ogl_pbuffer_10012040(void*);
void __fastcall acquire_ogl_renderer_pbuffer_10014bfe(OglRendererStorage*);
void* __fastcall construct_ogl_pbuffer_10015bb0(void*);
void __fastcall retain_ogl_renderer_pbuffer_10014c7f(OglRendererStorage*);
void __fastcall destroy_ogl_pbuffer_10012020(void*);
void __fastcall release_ogl_pbuffer_10012450(void*);
void* __fastcall delete_ogl_pbuffer_10015700(void*, void*, std::uint8_t);
std::uint32_t __fastcall read_ogl_pbuffer_texture_100126d0(void*);
bool __fastcall enter_ogl_pbuffer_capture_100124b0(void*);
bool __fastcall leave_ogl_pbuffer_capture_100125b0(void*);
bool __fastcall release_ogl_pbuffer_texture_100126a0(void*);
}
