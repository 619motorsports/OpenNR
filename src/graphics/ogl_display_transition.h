#pragma once
#include "ogl_display_modes.h"
#include "ogl_window_display_state.h"

namespace nr::graphics {
void* __fastcall transition_ogl_display_10009fd0(void*,void*,void*);
std::uint32_t __fastcall request_ogl_display_reset_1000a180(void*);
std::uint32_t __fastcall select_ogl_display_mode_1000a1e0(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t,void*);
std::uint32_t __fastcall query_ogl_gamma_100148db(void*);
std::uint32_t __fastcall capture_ogl_gamma_10014934(void*);
std::uint32_t __fastcall restore_ogl_gamma_10014ad5(void*);
}
