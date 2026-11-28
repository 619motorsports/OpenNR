#pragma once
#include "ogl_texture_pressure.h"
#include "ogl_texture_convert.h"
#include "ogl_crt_error.h"
#include "surface_load.h"

namespace nr::graphics {
extern void* const ogl_image_table_10065830[];
extern std::uint8_t ogl_image_cache_10079e40[0x15];
extern std::uint8_t ogl_image_allocator_1018efe0[0x116];
inline constexpr unsigned ogl_image_allocator_guard_offset = 0x115;
extern const float ogl_image_zero_10065820;
extern char ogl_image_slash_10070d3c[2];
extern char ogl_image_slash_10070d3e[2];

std::uint32_t __fastcall load_ogl_image_100114e0(void*, void*, const char*, PapyFile*, std::uint8_t, std::uint8_t, std::uint8_t);
std::uint32_t __fastcall upload_ogl_image_surfaces_100113e0(void*, void*, const char*, std::int32_t, PixelSurface**, std::uint32_t, std::uint8_t);
std::uint32_t __fastcall acquire_ogl_image_10010d70(void*, void*, PapyFile*, const char*, std::uint32_t);
std::uint32_t __fastcall read_ogl_image_stream_100115c0(void*, void*, PapyFile*, std::uint8_t);
char* __cdecl make_ogl_image_name_10010ab0(PapyFile*, const char*, const char*);
void __fastcall set_ogl_image_paths_10010bc0(void*, void*, PapyFile*, const char*);
void* __fastcall delete_ogl_image_1000cd10(void*, void*, std::uint8_t);
void __fastcall destroy_ogl_image_10010510(void*);
void** __fastcall find_ogl_image_cache_100313d0(void*, void*, void**, const char*);
void** __fastcall erase_ogl_image_cache_10011c00(void*, void*, void**, void*);
char* __cdecl find_ogl_image_last_10059e80(const char*, int);
int __cdecl compare_ogl_image_bytes_10059db0(const char*, const char*, std::uint32_t);

inline std::uint32_t scan_ogl_image_text(const char* text) {
    const volatile char* current = text;
    std::uint32_t bytes = 1;
    while (*current++ != '\0') ++bytes;
    return bytes;
}
inline void copy_ogl_image_text(char* destination, const char* source) {
    std::uint8_t byte;
    do {
        byte = *reinterpret_cast<const volatile std::uint8_t*>(source);
        *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
        source = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(source) + 1u);
        destination = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(destination) + 1u);
    } while (byte);
}
}
