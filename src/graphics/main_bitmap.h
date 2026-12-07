#pragma once
#include "../platform/msvc_alias.h"

#include "main_image.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct BitmapFileHeader {
    std::uint16_t signature;
    std::uint32_t size;
    std::uint16_t reserved_06;
    std::uint16_t reserved_08;
    std::uint32_t pixel_offset;
};
struct BitmapInfo {
    std::uint32_t size;
    std::int32_t width;
    std::int32_t height;
    std::uint16_t planes;
    std::uint16_t bits;
    std::uint32_t compression;
    std::uint8_t unknown_14[20];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(BitmapFileHeader) == 14), "");
NR_ASSERT_LAYOUT_32((offsetof(BitmapFileHeader, pixel_offset) == 10), "");
NR_ASSERT_LAYOUT_32((sizeof(BitmapInfo) == 40), "");
NR_ASSERT_LAYOUT_32((offsetof(BitmapInfo, bits) == 14), "");
NR_ASSERT_LAYOUT_32((offsetof(BitmapInfo, compression) == 16), "");

std::uint32_t __cdecl read_bitmap_header_005d5af0(PapyFile*, BitmapFileHeader*);
std::uint32_t __cdecl read_bitmap_info_005d5b60(PapyFile*, BitmapInfo*);
std::int32_t __cdecl read_bitmap_palette_005d5e40(PapyFile*, void*, std::int32_t, std::uint32_t);
std::int32_t __cdecl decode_bitmap_1_005d5e90(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_4_005d6220(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_8_005d65b0(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_24_005d68a0(PapyFile*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_rle4_005d6b70(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_rle8_005d7100(PapyFile*, void*, void*, std::int32_t);

std::uint32_t __cdecl read_bitmap_color_005d5da0(PapyFile*, void*, std::int32_t);
// Method-only receiver view; no object extent is declared.
struct BitmapColorView {
    void* __thiscall copy_bitmap_color_00446e70(const void*);
};
void __fastcall write_bitmap_bgra_005d54c0(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void __fastcall write_bitmap_rgb565_005d54f0(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void __fastcall write_bitmap_argb1555_005d5540(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void __fastcall write_bitmap_argb4444_005d55a0(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void __fastcall write_bitmap_alpha_005d5600(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void __fastcall write_bitmap_intensity_005d74e0(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void __fastcall write_bitmap_color_005d7500(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void __fastcall write_bitmap_rgb_005d7720(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
void check_main_bitmap_pixels();

}

