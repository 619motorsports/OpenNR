#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::menus {

struct PapyFile;

struct MainImage {
    void** table;
    std::uint32_t references;
    void* frames;
    void* surface;
    char* name;
    std::int32_t frame_count;

    std::int32_t decode_stp_005d7b40(const char* path, PapyFile* file);
    std::int32_t adopt_surface_005d7da0(void* pixels, std::int32_t count, void* descriptors);
};

NR_ASSERT_LAYOUT_32((sizeof(MainImage) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(MainImage, references) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(MainImage, frames) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(MainImage, surface) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(MainImage, name) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(MainImage, frame_count) == 20), "");

extern std::uint32_t main_surface_bytes_00f6e884;
extern std::uint32_t image_id_counter_00f5e878;
extern void* image_table_006f380c[1];
std::int32_t __cdecl load_stp_005d3ad0(PapyFile*, void**);
std::uint32_t __cdecl load_named_stp_005d3a80(const char*, void**);
std::int32_t __cdecl load_bitmap_005d5670(PapyFile*, void**);
bool __cdecl bind_bitmap_005d3930(void*, void**);
void __cdecl release_main_surface_005eba40(void* surface);
std::int32_t __cdecl create_main_surface_005eaa10(void** output, std::uint32_t format,
    std::int32_t width, std::int32_t height);
std::int32_t __cdecl read_main_surface_005eb930(void** output, PapyFile* file);
void __fastcall clear_image_005d7be0(MainImage* image);
MainImage* __fastcall destroy_image_004e8de0(MainImage* image, void*, std::uint32_t flags);

}
