#pragma once

#include "ogl_named_resource_destroy.h"
#include "ogl_first_context.h"

namespace nr::graphics {

extern std::uint8_t ogl_named_resource_bgra_10075dc7[];
void __fastcall draw_ogl_split_resource_10030fc0(void*, void*, std::uint32_t, float, float, std::uint32_t, float, float,
    std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t);
std::uint32_t __fastcall update_ogl_compact_pixels_1002ff80(void*, void*, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, std::int32_t, void*);
std::int64_t __fastcall width_ogl_compact_region_100302b0(void*, void*, std::uint32_t);
std::int64_t __fastcall height_ogl_compact_region_100302d0(void*, void*, std::uint32_t);
std::int64_t __fastcall width_ogl_tiled_region_10030680(void*, void*, std::uint32_t);
std::int64_t __fastcall height_ogl_tiled_region_100306a0(void*, void*, std::uint32_t);
std::uint32_t __fastcall width_ogl_split_region_10031100(void*, void*, std::uint32_t);
std::uint32_t __fastcall height_ogl_split_region_10031120(void*, void*, std::uint32_t);
std::uint32_t __fastcall count_ogl_named_regions_1002eef0(void*);
std::uint32_t __fastcall reject_ogl_named_update_10031280(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall retain_ogl_named_secondary_100317b0(void*);
std::uint32_t __fastcall release_ogl_named_secondary_10057d00(void*);
void* __fastcall delete_ogl_named_base_10006110(void*, void*, std::uint8_t);

}
