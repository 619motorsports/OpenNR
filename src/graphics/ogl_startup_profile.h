#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_framebuffer.h"

namespace nr::graphics {
extern char ogl_startup_profile_text_10071018[13];
extern char ogl_startup_profile_text_10071028[14];
extern char ogl_startup_profile_text_10071038[24];
extern char ogl_startup_profile_text_10071050[10];
extern char ogl_startup_profile_text_1007105c[24];
extern char ogl_startup_profile_text_10071074[21];
extern char ogl_startup_profile_text_1007108c[24];
extern char ogl_startup_profile_text_100710a4[2];
extern char ogl_startup_profile_text_100710a8[7];
extern char ogl_startup_profile_text_100710b0[24];
extern char ogl_startup_profile_text_100710c8[2];
extern char ogl_startup_profile_text_100710cc[8];
extern char ogl_startup_profile_text_100710d4[24];
extern char ogl_startup_profile_text_100710ec[2];
extern char ogl_startup_profile_text_100710f0[9];
extern char ogl_startup_profile_text_100710fc[24];
extern char ogl_startup_profile_text_10071114[10];
extern char ogl_startup_profile_text_10071120[24];
extern char ogl_startup_profile_text_10071138[10];
extern char ogl_startup_profile_text_10071144[24];
extern char ogl_startup_profile_text_1007115c[17];
extern char ogl_startup_profile_text_10071170[24];
extern char ogl_startup_profile_text_10071188[17];
extern char ogl_startup_profile_text_1007119c[24];
extern char ogl_startup_profile_text_100711b4[9];
extern char ogl_startup_profile_text_100711c0[24];
extern char ogl_startup_profile_text_100712c8[13];
extern char ogl_startup_profile_text_100712d8[7];
extern char ogl_startup_profile_text_100712e0[24];
extern char ogl_startup_profile_text_100712f8[8];
extern char ogl_startup_profile_text_10071300[24];
extern char ogl_startup_profile_text_10071318[9];
extern char ogl_startup_profile_text_10071324[24];
extern char ogl_startup_profile_text_1007133c[10];
extern char ogl_startup_profile_text_10071348[24];
extern char ogl_startup_profile_text_10071360[10];
extern char ogl_startup_profile_text_1007136c[24];
extern char ogl_startup_profile_text_10071384[17];
extern char ogl_startup_profile_text_10071398[24];
extern char ogl_startup_profile_text_100713b0[17];
extern char ogl_startup_profile_text_100713c4[24];
extern char ogl_startup_profile_defaults_1007a520[0x10];

std::uint32_t __fastcall read_ogl_startup_profile_1001a700(void*);
std::uint32_t __fastcall write_ogl_startup_profile_1001acc0(void*);
struct OglProfileNumber { std::uint32_t status, consumed, untouched[2]; double value; };
NR_ASSERT_LAYOUT_32((sizeof(OglProfileNumber)==24 && offsetof(OglProfileNumber, value)==16), "");
OglProfileNumber* __cdecl convert_ogl_profile_number_1005ec6b(OglProfileNumber*, const char*, std::uint32_t, std::uint32_t, std::uint32_t);
double __cdecl parse_ogl_profile_number_1005a33b(const char*);
}
