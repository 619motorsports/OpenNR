#pragma once
#include "ogl_framebuffer.h"

namespace nr::graphics {
extern volatile float ogl_lod_value_10070ff8;
extern volatile float ogl_lod_detail_10070ffc;
extern volatile float ogl_lod_bias_10071000;
extern const double ogl_lod_bias_scale_10066168;
extern const double ogl_lod_detail_scale_10066170;

void __fastcall set_ogl_lod_1001a580(void*, void*, volatile double);
double __fastcall query_ogl_lod_1001a5c0(void*);
std::uint32_t __fastcall analyze_ogl_display_1001a5f0(void*, void*, void* volatile, void* volatile, std::uint32_t volatile);

// Actual full benchmark remains a separate source dependency.
std::uint32_t __fastcall benchmark_ogl_display_1001b0e0(void*, void*, void*);
}
