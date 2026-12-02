#pragma once

#include "ogl_named_resource_runtime.h"
#include "ogl_texture_convert.h"

namespace nr::graphics {

extern char ogl_named_resource_upload_path_10072068[];

void __stdcall convert_ogl_named_rgba_1002f380(PixelSurface*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
void __stdcall convert_ogl_named_rgb_1002f720(PixelSurface*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
void __stdcall convert_ogl_named_alpha_1002fae0(PixelSurface*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);

inline void fill_ogl_named_pixels(std::uintptr_t destination, std::uint32_t bytes, std::uint32_t value) {
    auto* dst32 = reinterpret_cast<std::uint32_t*>(destination);
    const std::uint32_t dwords = bytes >> 2;
    for (std::uint32_t i = 0; i < dwords; ++i) dst32[i] = value;
    auto* dst8 = reinterpret_cast<std::uint8_t*>(dst32 + dwords);
    const std::uint8_t low = static_cast<std::uint8_t>(value);
    for (std::uint32_t i = 0; i < (bytes & 3u); ++i) dst8[i] = low;
}

}
