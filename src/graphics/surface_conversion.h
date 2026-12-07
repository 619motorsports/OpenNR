#pragma once
#include "../platform/msvc_alias.h"

#include "surface_allocation.h"

namespace nr::graphics {

PixelSurface* __fastcall convert_format_12(const PixelSurface* source);
PixelSurface* __fastcall convert_format_13(const PixelSurface* source);
PixelSurface* __fastcall convert_format_14(const PixelSurface* source);
PixelSurface* __fastcall convert_format_15(const PixelSurface* source);
PixelSurface* __fastcall convert_format_16(const PixelSurface* source);
PixelSurface* __fastcall convert_format_17(const PixelSurface* source);

struct SurfaceSet {
    std::uint8_t unknown_00[0x28];
    std::int32_t count;
    std::uint32_t unknown_2c;
    PixelSurface** surfaces;

    void upload(std::uint32_t flags);
};

NR_ASSERT_LAYOUT_32((offsetof(SurfaceSet, count) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceSet, surfaces) == 0x30), "");

extern void* renderer_10079e88;
void __fastcall release_surface_set(SurfaceSet* owner);
std::int32_t __fastcall convert_surface_set(SurfaceSet* owner);

}
