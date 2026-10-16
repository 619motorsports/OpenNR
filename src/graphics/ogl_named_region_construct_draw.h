#pragma once

#include "ogl_named_resource_runtime.h"

namespace nr::graphics {

extern const float ogl_region_extent_pad_10065f48;
extern const float ogl_region_offset_scale_10065558;
std::uint32_t __fastcall populate_ogl_region_resource_10030350(void*, void*, void*);
void __fastcall draw_ogl_region_resource_100300d0(void*, void*, std::uint32_t, float, float, std::uint32_t, float, float,
    std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t);

}
