#pragma once
#include "ogl_framebuffer.h"

namespace nr::graphics {
extern std::uint8_t ogl_frame_timing_10079f40[];
extern char ogl_present_text_10070db4[10];
extern char ogl_present_text_10070dc0[10];
extern const float ogl_region_offset_scale_10065558;
extern const float ogl_timing_bias_10065814;
extern const float ogl_timing_low_scale_10065818;
extern const float ogl_timing_epsilon_1006581c;
extern const float ogl_image_zero_10065820;
extern const float ogl_timing_high_scale_100661ac;
extern const float ogl_timing_window_100661b0;
extern const float ogl_timing_seconds_100661b4;

void* __fastcall construct_ogl_frame_timing_1001cca0(void*);
void __fastcall update_ogl_frame_timing_1001cce0(void*);
void* __cdecl construct_ogl_global_frame_timing_1001a370();
void* __cdecl initialize_ogl_frame_timing_1001a360();
void __fastcall present_ogl_frame_10012a30(void*, void*, std::uint32_t volatile, const std::uint8_t* volatile);
}
