#pragma once
#include "ogl_texture_upload.h"

namespace nr::graphics {
std::uint8_t* __fastcall construct_ogl_upload_color_100039d0(std::uint8_t*, void*, std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t);
std::uint8_t* __fastcall read_ogl_upload_argb4444_10003b00(PixelSurface*, void*, std::uint8_t*, std::int32_t, std::int32_t);
std::uint8_t* __fastcall copy_ogl_upload_color_10003ba0(std::uint8_t*, void*, const std::uint8_t*);
std::uint8_t* __fastcall average_ogl_surface_color_10001830(PixelSurface*, void*, std::uint8_t*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t, std::uint8_t);
void __cdecl decode_ogl_upload_block_10008ea0(const void*, PixelSurface*, std::int32_t, std::int32_t);
void __cdecl decode_ogl_upload_alpha_block_10009340(const void*, PixelSurface*, std::int32_t, std::int32_t);

inline void copy_ogl_tile_row(std::uintptr_t destination, std::uintptr_t source, std::uint32_t byte_count) {
    __asm {
        MOV EDI, destination
        MOV ESI, source
        MOV ECX, byte_count
        SHR ECX, 2
        REP MOVSD
        MOV ECX, byte_count
        AND ECX, 3
        REP MOVSB
    }
}
}
