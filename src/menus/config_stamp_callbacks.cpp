#include "../platform/msvc_alias.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr2003::menus::config {
struct TextureSurface;
std::uint32_t __cdecl read_texture_surface_0041a110(TextureSurface**, ::PapyFile*);
void __cdecl free_texture_surface_0041a220(TextureSurface*);

using StampDeletingFunction = void* (__fastcall*)(void*, void*, std::uint32_t);
extern StampDeletingFunction const stamp_loader_table_0042f2dc[3];

struct StampParseEntry {
    unsigned long tag;
    std::int32_t (__cdecl* callback)(void*, unsigned long, unsigned long, long, ::PapyFile*);
};
NR_ASSERT_LAYOUT_32((sizeof(StampParseEntry) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(StampParseEntry, callback) == 4), "");

namespace {
template<class T> __forceinline T& field(void* object, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(object) + offset);
}

// The caller packs the loader pointer at byte six.
void* stamp_loader(void* packet) {
    void* loader;
    std::memcpy(&loader, static_cast<std::uint8_t*>(packet) + 6, sizeof(loader));
    return loader;
}

bool read_matching_chunk(unsigned long tag, unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_tag, actual_version;
    long actual_size;
    return ::piffReadChunkHeader(&actual_tag, &actual_version, &actual_size, file) != 0 &&
        actual_tag == tag && actual_version == version && actual_size == size;
}

// config.exe 004065B0: STHD stores the signed count and allocates twelve bytes per record.
__declspec(noinline) std::int32_t __cdecl read_stamp_header_004065b0(
    void* packet, unsigned long tag, unsigned long version, long size, ::PapyFile* file) {
    if (!read_matching_chunk(tag, version, size, file) ||
        ::_fileReadInt32(file, static_cast<long*>(packet)) == 0) return 0;
    void* records;
    const auto allocated = ::_memAlloc(&records, static_cast<unsigned long>(field<long>(packet, 0)) * 12u);
    auto* loader = stamp_loader(packet);
    auto& stored_records = field<void*>(loader, 8);
    stored_records = allocated != 0 ? records : nullptr;
    if (stored_records == nullptr) return 0;
    field<std::uint32_t>(loader, 0x14) = static_cast<std::uint32_t>(field<long>(packet, 0));
    field<std::uint8_t>(packet, 4) = 1;
    return 1;
}

// config.exe 00406660: DATA uses the count from STHD, not the chunk size.
__declspec(noinline) std::int32_t __cdecl read_stamp_data_00406660(
    void* packet, unsigned long tag, unsigned long version, long size, ::PapyFile* file) {
    if (!read_matching_chunk(tag, version, size, file) || field<std::uint8_t>(packet, 4) == 0) return 0;
    auto* loader = stamp_loader(packet);
    if (::_fileReadExact(file, field<void*>(loader, 8),
        static_cast<unsigned long>(field<long>(packet, 0)) * 12u) == 0) return 0;
    field<std::uint8_t>(packet, 5) = 1;
    return 1;
}

// config.exe 004066F0: the bitmap reader consumes its own chunk header.
__declspec(noinline) std::int32_t __cdecl read_stamp_bitmap_004066f0(
    void* packet, unsigned long, unsigned long, long, ::PapyFile* file) {
    if (field<std::uint8_t>(packet, 4) == 0) return 0;
    auto& surface = field<TextureSurface*>(stamp_loader(packet), 0x0c);
    if (surface != nullptr) return 0;
    return read_texture_surface_0041a110(&surface, file) == 1 ? 1 : 0;
}

// config.exe 00406560.
__declspec(noinline) void __fastcall destroy_stamp_loader_00406560(void* loader) {
    auto* records = field<void*>(loader, 8);
    field<StampDeletingFunction const*>(loader, 0) = stamp_loader_table_0042f2dc;
    if (records != nullptr) ::_memFree(records);
    auto* surface = field<TextureSurface*>(loader, 0x0c);
    field<void*>(loader, 8) = nullptr;
    if (surface != nullptr) free_texture_surface_0041a220(surface);
    auto* path = field<void*>(loader, 0x10);
    field<TextureSurface*>(loader, 0x0c) = nullptr;
    if (path != nullptr) ::_memFree(path);
    field<void*>(loader, 0x10) = nullptr;
    field<std::uint32_t>(loader, 0x14) = 0;
}

// config.exe 00403F10.
__declspec(noinline) void __fastcall destroy_copyright_dib_00403f10(void* bitmap) {
    if (auto dc = field<HDC>(bitmap, 8)) {
        SelectObject(dc, field<HGDIOBJ>(bitmap, 0x14));
        DeleteDC(field<HDC>(bitmap, 8));
        field<HDC>(bitmap, 8) = nullptr;
    }
    if (auto handle = field<HBITMAP>(bitmap, 0x18)) {
        DeleteObject(handle);
        field<void*>(bitmap, 0x10) = nullptr;
        field<HBITMAP>(bitmap, 0x18) = nullptr;
    }
}

// config.exe 00402780 and 004027B0: EDX is unused; flags is the stack word.
__declspec(noinline) void* __fastcall delete_stamp_loader_00402780(void* loader, void*, std::uint32_t flags) {
    destroy_stamp_loader_00406560(loader);
    if ((flags & 1u) != 0 && loader != nullptr) ::_memFree(loader);
    return loader;
}

__declspec(noinline) void* __fastcall delete_copyright_dib_004027b0(void* bitmap, void*, std::uint32_t flags) {
    field<StampDeletingFunction const*>(bitmap, 0) = stamp_loader_table_0042f2dc + 1;
    destroy_copyright_dib_00403f10(bitmap);
    if ((flags & 1u) != 0) ::_memFree(bitmap);
    return bitmap;
}
}

// 0042F2E0 is the second entry, not a separate table.
StampDeletingFunction const stamp_loader_table_0042f2dc[3] = {
    delete_stamp_loader_00402780, delete_copyright_dib_004027b0, nullptr,
};

StampParseEntry stamp_parse_list_bytes_00432484[3] = {
    {0x53544844, read_stamp_header_004065b0},
    {0x44415441, read_stamp_data_00406660},
    {0x424d4150, read_stamp_bitmap_004066f0},
};
}
