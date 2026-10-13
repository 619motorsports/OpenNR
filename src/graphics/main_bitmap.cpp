#include "main_image.h"
#include "runtime/rts.h"

__declspec(dllimport) unsigned long __cdecl fileGetCurrentPosition(::PapyFile*);
__declspec(dllimport) success __cdecl fileSeekFromStart(::PapyFile*, long);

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
static_assert(sizeof(BitmapFileHeader) == 14);
static_assert(offsetof(BitmapFileHeader, pixel_offset) == 10);
static_assert(sizeof(BitmapInfo) == 40);
static_assert(offsetof(BitmapInfo, bits) == 14);
static_assert(offsetof(BitmapInfo, compression) == 16);

bool __cdecl read_bitmap_header_005d5af0(PapyFile*, BitmapFileHeader*);
bool __cdecl read_bitmap_info_005d5b60(PapyFile*, BitmapInfo*);
std::int32_t __cdecl read_bitmap_palette_005d5e40(PapyFile*, void*, std::int32_t, std::uint32_t);
std::int32_t __cdecl decode_bitmap_1_005d5e90(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_4_005d6220(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_8_005d65b0(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_24_005d68a0(PapyFile*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_rle4_005d6b70(PapyFile*, void*, void*, std::int32_t);
std::int32_t __cdecl decode_bitmap_rle8_005d7100(PapyFile*, void*, void*, std::int32_t);

// NR2003.exe 0x005d58e0. See docs/graphics.md.
std::int32_t __cdecl read_bitmap_surface_005d58e0(PapyFile* file, void** output) {
    *output = nullptr;
    auto native_file = reinterpret_cast<::PapyFile*>(file);
    const auto position = ::fileGetCurrentPosition(native_file);
    BitmapFileHeader header;
    if (!read_bitmap_header_005d5af0(file, &header) || header.signature != 0x4d42) return 0;
    BitmapInfo info;
    if (!read_bitmap_info_005d5b60(file, &info)) return 0;
    if (info.compression != 0 && info.compression != 1 && info.compression != 2) return 0;
    if (info.bits != 1 && info.bits != 4 && info.bits != 8 && info.bits != 24) return 0;
    std::uint8_t palette[1024];
    if (info.bits <= 8 && read_bitmap_palette_005d5e40(file, palette, 1 << (info.bits & 31),
        info.size < 13 ? 3 : 4) == 0) return 0;
    const auto bottom_up = info.height >= 0;
    if (info.height < 0) info.height = static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(info.height));
    if (create_main_surface_005eaa10(output, 6, info.width, info.height) == 0) return 0;
    if (static_cast<int>(::fileSeekFromStart(native_file, static_cast<long>(header.pixel_offset + position))) != 0) {
        std::int32_t decoded = 0;
        switch (info.bits) {
        case 1:
            decoded = decode_bitmap_1_005d5e90(file, *output, palette, bottom_up);
            break;
        case 4:
            decoded = info.compression == 0
                ? decode_bitmap_4_005d6220(file, *output, palette, bottom_up)
                : decode_bitmap_rle4_005d6b70(file, *output, palette, bottom_up);
            break;
        case 8:
            decoded = info.compression == 0
                ? decode_bitmap_8_005d65b0(file, *output, palette, bottom_up)
                : decode_bitmap_rle8_005d7100(file, *output, palette, bottom_up);
            break;
        case 24:
            decoded = decode_bitmap_24_005d68a0(file, *output, bottom_up);
            break;
        }
        if (decoded != 0) return 1;
    }
    release_main_surface_005eba40(*output);
    *output = nullptr;
    return 0;
}

}
