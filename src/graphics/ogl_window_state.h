#pragma once

#include <cstdint>

namespace nr::graphics {
extern const float ogl_renderer_constant_10065820;
extern const float ogl_renderer_constant_10065e28;
extern const float ogl_renderer_constant_10065e2c;

float __cdecl read_ogl_renderer_float_10015730();
float __cdecl read_ogl_renderer_float_10015740();
float __cdecl read_ogl_renderer_float_10015750();
std::uint8_t __fastcall read_ogl_window_flag_100157b0(const void*);
std::uint32_t __fastcall read_ogl_renderer_atlas_100157c0(const void*);
std::uint8_t __fastcall read_ogl_renderer_byte_10015820(const void*);
std::uint8_t __fastcall set_ogl_renderer_byte_10015830(void*, void*, std::uint8_t);
std::uint8_t __fastcall set_ogl_renderer_byte_10015840(void*, void*, std::uint8_t);
std::uint8_t __fastcall set_ogl_renderer_byte_10015850(void*, void*, std::uint8_t);
std::uint32_t __fastcall set_ogl_renderer_word_10015860(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_renderer_word_10015870(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_renderer_word_10015880(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_renderer_word_100158a0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_renderer_word_100158b0(void*, void*, std::uint32_t);
std::uint8_t __fastcall set_ogl_renderer_byte_100158c0(void*, void*, std::uint8_t);
std::uint32_t __fastcall set_ogl_renderer_word_100158d0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_renderer_word_100158e0(void*, void*, std::uint32_t);
std::uint32_t __fastcall set_ogl_renderer_word_100158f0(void*, void*, std::uint32_t);



void __fastcall set_ogl_window_callbacks_10015770(void*, void*, void*, void*, void*);
void __fastcall set_ogl_window_flag_100157a0(void*, void*, std::uint32_t);
void __fastcall set_ogl_texture_priority_100341b0(void*, void*, std::uint32_t, std::uint32_t);

}
