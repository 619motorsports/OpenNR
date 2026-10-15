#pragma once
#include "ogl_drawable.h"
#include "ogl_compiled_state.h"
#include "ogl_heap_selector.h"
#include <GL/gl.h>

namespace nr::graphics {
extern char ogl_initial_text_1006e5a0[10];
extern char ogl_initial_text_1006e5ac[10];
extern char ogl_initial_text_1006e5b8[10];
extern char ogl_initial_text_1006e5c4[8];
extern char ogl_initial_text_1006e5cc[8];
extern char ogl_initial_text_1006e5d4[8];
extern char ogl_initial_text_1006e5dc[7];
extern char ogl_initial_text_1006e5e4[7];
extern char ogl_initial_text_1006e5ec[7];
extern char ogl_initial_text_1006e5f4[26];
extern char ogl_initial_text_1006e610[12];
extern char ogl_initial_text_1006e61c[12];
extern char ogl_initial_text_1006e628[26];
extern char ogl_initial_text_1006e644[29];
extern char ogl_initial_text_1006e664[16];
extern char ogl_initial_text_1006e674[18];
extern char ogl_initial_text_1006e688[20];
extern char ogl_initial_text_1006e69c[22];
extern char ogl_initial_text_1006e6b4[25];
extern char ogl_initial_text_1006e6d0[19];
extern char ogl_initial_text_1006e6e4[20];
extern char ogl_initial_text_1006e6f8[22];
extern char ogl_initial_text_1006e710[27];
extern char ogl_initial_text_1006e72c[19];
extern char ogl_initial_text_1006e740[21];
extern char ogl_initial_text_1006e758[23];
extern char ogl_initial_text_1006e770[28];
extern char ogl_initial_text_1006e78c[20];
extern char ogl_initial_text_1006e7a0[24];
extern char ogl_initial_text_1006e7b8[24];
extern char ogl_initial_text_1006e7d0[24];
extern char ogl_initial_text_1006e7e8[21];
extern char ogl_initial_text_1006e800[66];
extern char ogl_initial_text_1006e848[66];
extern char ogl_initial_text_1006e88c[27];
extern char ogl_initial_text_1006e8a8[22];
extern char ogl_initial_text_1006e8c0[66];
extern char ogl_initial_text_1006e904[24];
extern char ogl_initial_text_1006e91c[27];
extern char ogl_initial_text_1006e938[25];
extern char ogl_initial_text_1006e954[21];
extern char ogl_initial_text_1006e96c[23];
extern char ogl_initial_text_1006e984[24];
extern char ogl_initial_text_1006e99c[23];
extern char ogl_initial_text_1006e9b4[23];
extern char ogl_initial_text_1006e9cc[24];
extern char ogl_initial_text_1006e9e4[23];
extern char ogl_initial_text_1006e9fc[16];
extern char ogl_initial_text_1006ea0c[21];
extern char ogl_initial_text_1006ea24[23];
extern char ogl_initial_text_1006ea3c[24];
extern char ogl_initial_text_1006ea54[20];
extern char ogl_initial_text_1006ea68[19];
extern char ogl_initial_text_1006ea7c[19];
extern char ogl_initial_text_1006ea90[23];
extern char ogl_initial_text_1006eaa8[21];
extern char ogl_initial_text_1006eac0[22];
extern char ogl_initial_text_1006ead8[19];
extern char ogl_initial_text_1006eaec[16];
extern char ogl_initial_text_1006eafc[21];
extern char ogl_initial_text_1006eb14[23];
extern char ogl_initial_text_1006eb2c[34];
extern char ogl_initial_text_1006eb50[27];
extern char ogl_initial_text_1006eb6c[32];
extern char ogl_initial_text_1006eb8c[26];
extern char ogl_initial_text_1006eba8[27];
extern char ogl_initial_text_1006ebc8[66];
extern char ogl_initial_text_1006ec10[66];
extern char ogl_initial_text_1006ec52[2];
extern char ogl_initial_text_10070e18[66];
extern char ogl_initial_text_10070e60[66];
extern const double ogl_initial_math_10065560;
extern const double ogl_initial_math_10065e30;
extern const double ogl_initial_math_10065e48;
extern const double ogl_initial_math_100673d8;
extern const double ogl_initial_math_100673e0;
extern const double ogl_initial_math_100673e8;
extern const double ogl_initial_math_100673f0;
extern const double ogl_initial_math_100673f8;

// These native storage and table extents remain unresolved.
extern std::uint8_t ogl_alpha_pixels_1006a4d0[];
extern volatile std::uint32_t ogl_texture_names_1016d9d0[];
extern char ogl_extension_empty_10075de4[];
extern void* ogl_white_table_10065ecc[];
extern void* ogl_white_table_10065e88[];
extern void* ogl_white_table_10065e7c[];
extern void* ogl_white_table_10065e78[];
extern void* ogl_white_table_10065e50[];

struct OglWhiteTextureStorage { std::uint8_t bytes[0xBD]; };
static_assert(sizeof(OglWhiteTextureStorage) == 0xBD);
std::uint32_t __cdecl next_ogl_random_10059400(std::uint32_t);
double __cdecl uniform_ogl_random_10059440(std::uint32_t);
double __cdecl normal_ogl_random_10059470(std::uint32_t);
std::int64_t __cdecl truncate_ogl_x87_10059614();
void __stdcall ortho_ogl_100594f0(double, double, double, double);
std::uint32_t __cdecl span_ogl_extension_10059df0(const char*, const char*);
bool __stdcall has_ogl_extension_1000b2d0(const char*, const char*);
void __fastcall load_ogl_multitexture_1000b1f0(void*, void*, const char*, const char*, const char*, GLenum, GLenum);
}
