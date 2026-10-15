#pragma once

#include "ogl_named_resource_runtime.h"
#include "ogl_texture_convert.h"

namespace nr::graphics {

extern char ogl_named_resource_upload_path_10072068[];

void __stdcall convert_ogl_named_rgba_1002f380(PixelSurface*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
void __stdcall convert_ogl_named_rgb_1002f720(PixelSurface*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);
void __stdcall convert_ogl_named_alpha_1002fae0(PixelSurface*, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint32_t, std::int32_t, std::uint32_t);

inline void fill_ogl_named_pixels(std::uintptr_t destination, std::uint32_t bytes, std::uint32_t value) {
    __asm {
        mov edi, destination
        mov eax, value
        mov ecx, bytes
        shr ecx, 2
        rep stosd
        mov ecx, bytes
        and ecx, 3
        rep stosb
    }
}

}
