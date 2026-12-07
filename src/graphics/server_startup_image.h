#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

class PapyFile;
namespace nr::graphics { struct PixelSurface; }

namespace nr2003::server {
struct StartupImage;
using DestroyStartupImage = StartupImage* (__fastcall*)(StartupImage*, void*, std::uint32_t);
struct StartupImage {
    const DestroyStartupImage* methods;
    std::int32_t references;
    void* frames;
    nr::graphics::PixelSurface* surface;
    char* name;
    std::int32_t frame_count;
};
NR_ASSERT_LAYOUT_32((sizeof(StartupImage) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupImage, references) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupImage, frames) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupImage, surface) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupImage, name) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(StartupImage, frame_count) == 0x14), "");

std::int32_t __fastcall decode_startup_stp_005d7650(StartupImage*, void*, const char*, PapyFile*);
std::uint32_t __cdecl load_startup_image_path_005d3590(const char*, StartupImage* volatile*);
std::uint32_t __cdecl load_startup_image_file_005d35e0(PapyFile*, StartupImage* volatile*);
std::int32_t __cdecl read_startup_surface_005eb440(nr::graphics::PixelSurface**, PapyFile*);
void __cdecl release_startup_surface_005eb550(nr::graphics::PixelSurface*);
extern std::uint32_t startup_surface_bytes_00f6d8f4;
}
