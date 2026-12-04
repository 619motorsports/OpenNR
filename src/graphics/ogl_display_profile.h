#pragma once
#include "ogl_framebuffer.h"

namespace nr::graphics {
extern char ogl_display_profile_text_100711d8[13];
extern char ogl_display_profile_text_100711e8[6];
extern char ogl_display_profile_text_100711f0[24];
extern char ogl_display_profile_text_10071208[7];
extern char ogl_display_profile_text_10071210[24];
extern char ogl_display_profile_text_10071228[13];
extern char ogl_display_profile_text_10071238[24];
extern char ogl_display_profile_text_10071250[15];
extern char ogl_display_profile_text_10071260[24];
extern char ogl_display_profile_text_10071278[17];
extern char ogl_display_profile_text_1007128c[24];
extern char ogl_display_profile_text_100712a4[9];
extern char ogl_display_profile_text_100712b0[24];
extern char ogl_display_profile_text_100713dc[13];
extern char ogl_display_profile_text_100713ec[6];
extern char ogl_display_profile_text_100713f4[24];
extern char ogl_display_profile_text_1007140c[7];
extern char ogl_display_profile_text_10071414[24];
extern char ogl_display_profile_text_1007142c[13];
extern char ogl_display_profile_text_1007143c[24];
extern char ogl_display_profile_text_10071454[15];
extern char ogl_display_profile_text_10071464[24];
extern char ogl_display_profile_text_1007147c[17];
extern char ogl_display_profile_text_10071490[24];
extern char ogl_display_profile_text_100714a8[5];
extern char ogl_display_profile_text_100714b0[9];
extern char ogl_display_profile_text_100714bc[24];

std::uint32_t query_ogl_available_texture_budget(const void* owner);
std::uint32_t __fastcall read_ogl_display_profile_1001aaa0(void*, void*, void* volatile);
std::uint32_t __fastcall write_ogl_display_profile_1001ae30(void*);
}
