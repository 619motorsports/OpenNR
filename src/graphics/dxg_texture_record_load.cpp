#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "pixels.h"
#include "runtime/rts.h"

#include <cstring>

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr::graphics {

extern DxgRenderer* volatile dxg_bound_renderer_100b5aac;
extern std::uint32_t dxg_bitmap_bytes_100b5864;
void __cdecl free_dxg_bitmap_10001f90(void* bitmap);
void __fastcall finish_dxg_texture_upload_10017970(void* record);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

#pragma pack(push, 1)
struct TextureRecord {
    Byte prefix[8];
    char* cache_name;
    Word file_position;
    char* filename;
    char* directory;
    void* resource;
    Word width;
    Word height;
    std::uint16_t flag0;
    std::uint16_t flag1;
    Int count;
    Word extra;
    PixelSurface** bitmaps;
    Byte mode;
    Word priority_bits;
    Byte unknown39[4];
    Int skipped_levels;
    Byte mode_byte;
};

struct BitmapParseState {
    Byte format;
    Int width;
    Int height;
    Word stride;
    Byte compression;
    Byte header_read;
    Byte allocate;
    PixelSurface* bitmap;
};
#pragma pack(pop)

struct MipHeader {
    std::uint16_t version;
    Byte unused02;
    Byte flags;
    Int width_shift;
    Int height_shift;
    Word unused0c;
    Int count;
    Word extra;
    Word priority_bits;
    Byte mode;
    Byte mode_byte;
    Byte unused1e[2];
};

NR_ASSERT_LAYOUT_32((sizeof(TextureRecord) == 0x42 && offsetof(TextureRecord, resource) == 0x18 &&
              offsetof(TextureRecord, bitmaps) == 0x30 && offsetof(TextureRecord, skipped_levels) == 0x3d), "");
NR_ASSERT_LAYOUT_32((sizeof(MipHeader) == 32 && offsetof(MipHeader, count) == 0x10 &&
              offsetof(MipHeader, priority_bits) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(BitmapParseState) == 20 && offsetof(BitmapParseState, header_read) == 14 &&
              offsetof(BitmapParseState, bitmap) == 16 && sizeof(piffParseList) == 8), "");

void* allocate(Word size) {
    void* storage;
    return ::_memAlloc(&storage, size) != 0 ? storage : nullptr;
}

char* after_home_prefix(char* path) {
    const auto* home = ::fileGetHomeDir();
    while (*path && *home && *path == *home) {
        ++path;
        ++home;
    }
    return *path == '\\' ? path + 1 : path;
}
} // namespace

// 10017F20: replace the stored directory and original filename in that order.
void __fastcall set_dxg_texture_paths_10017f20(void* storage, void*, PapyFile* file, const char* name) {
    auto& record = *static_cast<TextureRecord*>(storage);
    if (record.filename) ::_memFree(record.filename);
    if (record.directory) ::_memFree(record.directory);
    record.filename = nullptr;
    record.directory = nullptr;

    char path[1028];
    const auto* full_name = ::fileName(file);
    const auto length = std::strlen(full_name);
    std::memcpy(path, full_name, length + 1);
    const char* directory = "\\";
    if (length > 1) {
        directory = after_home_prefix(path);
        const auto* suffix = std::strrchr(name, '|');
        const auto* name_end = suffix ? suffix : name + std::strlen(name);
        auto* path_end = path + length;
        while (path_end != path && name_end != name && path_end[-1] == name_end[-1]) {
            --path_end;
            --name_end;
        }
        if (path_end > path + 1 && path_end[-1] == '\\') path_end[-1] = '\0';
    }

    // Native copies even when RTS fails to supply storage.
    const auto directory_bytes = std::strlen(directory) + 1;
    record.directory = static_cast<char*>(allocate(static_cast<Word>(directory_bytes)));
    std::memcpy(record.directory, directory, directory_bytes);
    const auto name_bytes = std::strlen(name) + 1;
    record.filename = static_cast<char*>(allocate(static_cast<Word>(name_bytes)));
    std::memcpy(record.filename, name, name_bytes);
}

// 10017E10: build the cache key. The third stack argument is unused.
char* __cdecl make_dxg_texture_name_10017e10(PapyFile* file, const char* name, const char*) {
    char path[1028];
    const auto* full_name = ::fileName(file);
    const auto length = std::strlen(full_name);
    std::memcpy(path, full_name, length + 1);
    const auto* relative = length > 1 ? after_home_prefix(path) : "\\";
    const auto base_bytes = std::strlen(relative) + 1;
    auto* result = static_cast<char*>(allocate(static_cast<Word>(base_bytes) + 11u));
    if (result) {
        std::memcpy(result, relative, base_bytes);
        if (const auto* suffix = std::strrchr(name, '|'))
            std::memcpy(result + std::strlen(result), suffix, std::strlen(suffix) + 1);
    }
    return result;
}

// 10001290: allocate a bitmap and charge its pixel storage to the DXG counter.
Int __cdecl allocate_dxg_bitmap_10001290(PixelSurface** output, Word format, Int width, Int height) {
    auto* bitmap = static_cast<PixelSurface*>(allocate(sizeof(PixelSurface)));
    *output = bitmap;
    if (!bitmap) return 0;
    bitmap->allocation_size = 0;

    const auto columns = static_cast<Word>(width);
    auto rows = static_cast<Word>(height);
    switch (format) {
    case 3: case 4: case 5: case 12: case 13: case 17:
        bitmap->stride = (2u * columns + 2u) & ~3u;
        break;
    case 6: case 15:
        bitmap->stride = (3u * columns + 3u) & ~3u;
        break;
    case 7: case 14: case 16:
        bitmap->stride = 4u * columns;
        break;
    case 8: case 9:
        bitmap->stride = (columns + 3u) & ~3u;
        break;
    case 10: case 11:
        bitmap->stride = static_cast<Word>(width < 4 ? 4 : width);
        if (format == 10) bitmap->stride >>= 1;
        if (height < 4) rows = 4;
        break;
    default:
        // The native error path passes the output address, not the bitmap.
        ::_memFree(output);
        return 0;
    }
    bitmap->allocation_size = bitmap->stride * rows;
    auto* pixels = static_cast<Byte*>(allocate(bitmap->allocation_size));
    bitmap = *output;
    bitmap->pixels = pixels;
    if (!pixels) {
        if (bitmap) ::_memFree(bitmap);
        *output = nullptr;
        return 0;
    }
    bitmap->format = format;
    bitmap->width = width;
    bitmap->height = height;
    dxg_bitmap_bytes_100b5864 += bitmap->allocation_size;
    return 1;
}

namespace {
bool consume_matching_chunk(PapyFile* file, unsigned long id, unsigned long version, long size) {
    unsigned long actual_id;
    unsigned long actual_version;
    long actual_size;
    return ::piffReadChunkHeader(&actual_id, &actual_version, &actual_size, file) != 0 &&
           actual_id == id && actual_version == version && actual_size == size;
}

// 10002080: the skip parser reads the header but never allocates its bitmap.
Int __cdecl read_bitmap_header_for_skip(void* packet, unsigned long id, unsigned long version,
                                      long size, PapyFile* file) {
    if (!consume_matching_chunk(file, id, version, size) || size != 14 ||
        ::_fileReadExact(file, packet, 14) == 0) return 0;
    static_cast<BitmapParseState*>(packet)->header_read = 1;
    return 1;
}

// 10001FD0.
Int __cdecl read_bitmap_header(void* packet, unsigned long id, unsigned long version, long size, PapyFile* file) {
    if (!read_bitmap_header_for_skip(packet, id, version, size, file)) return 0;
    auto& state = *static_cast<BitmapParseState*>(packet);
    return !state.allocate || allocate_dxg_bitmap_10001290(&state.bitmap, state.format, state.width, state.height) != 0;
}

// 10002100: CMAP is rejected by both tables.
Int __cdecl reject_palette(void*, unsigned long, unsigned long, long, PapyFile*) { return 0; }

// 10002110.
Int __cdecl read_bitmap_data(void* packet, unsigned long id, unsigned long version, long size, PapyFile* file) {
    if (!consume_matching_chunk(file, id, version, size)) return 0;
    const auto& state = *static_cast<const BitmapParseState*>(packet);
    if (!state.header_read || !state.bitmap || state.compression > 1) return 0;
    const auto rows = (state.format == 10 || state.format == 11) && state.height < 4 ? 4 : state.height;
    const auto bytes = state.stride * static_cast<Word>(rows);
    if (state.compression == 0)
        return bytes == static_cast<Word>(size) && ::_fileReadExact(file, state.bitmap->pixels, bytes) != 0;
    return ::fileReadCompressed(file, reinterpret_cast<char*>(state.bitmap->pixels),
                                static_cast<Word>(size), bytes) != 0;
}

// 10002230: return the raw seek result to RTS.
Int __cdecl skip_bitmap_data(void*, unsigned long id, unsigned long version, long size, PapyFile* file) {
    if (!consume_matching_chunk(file, id, version, size)) return 0;
    return static_cast<Int>(::fileSeekFromCurrent(file, size));
}

piffParseList bitmap_read_chunks_100a3380[] = {
    {0x424d4844, read_bitmap_header}, {0x434d4150, reject_palette}, {0x44415441, read_bitmap_data},
};
piffParseList bitmap_skip_chunks_100a3398[] = {
    {0x424d4844, read_bitmap_header_for_skip}, {0x434d4150, reject_palette}, {0x44415441, skip_bitmap_data},
};

bool peek_bitmap(PapyFile* file) {
    unsigned long id;
    unsigned long version;
    long size;
    return ::piffPeekChunkHeader(&id, &version, &size, file) != 0 && id == 0x424d4150;
}
} // namespace

// 10001E80: publish only when RTS succeeds and it read a BMHD chunk.
Int __cdecl read_dxg_bitmap_10001e80(PixelSurface** output, PapyFile* file) {
    if (!peek_bitmap(file)) return 0;
    BitmapParseState state;
    state.header_read = 0;
    state.allocate = 1;
    state.bitmap = nullptr;
    if (::piffParseContainer(&state, bitmap_read_chunks_100a3380, 3, file) != 0 && state.header_read) {
        *output = state.bitmap;
        return 1;
    }
    if (state.bitmap) free_dxg_bitmap_10001f90(state.bitmap);
    return 0;
}

// 10001F10.
Int __cdecl skip_dxg_bitmap_10001f10(PapyFile* file) {
    if (!peek_bitmap(file)) return 0;
    BitmapParseState state;
    state.header_read = 0;
    state.allocate = 1;
    state.bitmap = nullptr;
    return ::piffParseContainer(&state, bitmap_skip_chunks_100a3398, 3, file) != 0 && state.header_read;
}

namespace {
bool read_mip_header(PapyFile* file, MipHeader& header) {
    if (::_fileReadExact(file, &header, 2) != 1) return false;
    if (header.version != 2 && header.version != 3 && header.version != 4) return false;
    return ::_fileReadExact(file, reinterpret_cast<Byte*>(&header) + 2, 30) == 1;
}

// 10018985..10018A0E: the renderer slot reads one float; the loop keeps the difference in x87.
void trim_mip_levels(TextureRecord* record, MipHeader* header, Byte adjust) {
    if (!adjust) return;
    auto* const renderer = dxg_bound_renderer_100b5aac;
    long double priority = 0.0L;
    if (renderer) {
        using GetPriority = float (__thiscall*)(DxgRenderer*);
        const Byte* table;
        std::memcpy(&table, renderer, sizeof table);
        GetPriority get_priority;
        std::memcpy(&get_priority, table + 0xf0, sizeof get_priority);
        priority = get_priority(renderer);
    }
    float bias;
    std::memcpy(&bias, &header->priority_bits, sizeof bias);
    auto remaining = priority - bias;
    record->skipped_levels = 0;
    while (remaining > 0.0L && header->count > 1 && header->width_shift > 2 && header->height_shift > 2) {
        remaining -= 1.0L;
        --header->count;
        --header->width_shift;
        --header->height_shift;
        ++record->skipped_levels;
    }
}
} // namespace

// 10018920: read retained levels in reverse order, then skip the trimmed tail.
Word __fastcall read_dxg_mip_stream_10018920(void* storage, void*, PapyFile* file, Byte adjust) {
    auto* record = static_cast<TextureRecord*>(storage);
    MipHeader header{};
    if (!read_mip_header(file, header)) return 0;
    trim_mip_levels(record, &header, adjust);

    auto** bitmaps = static_cast<PixelSurface**>(allocate(static_cast<Word>(header.count) * 4u));
    if (!bitmaps) return 0;
    for (Int i = 0; i < header.count; ++i) bitmaps[i] = nullptr;
    record->bitmaps = bitmaps;
    record->count = header.count;
    record->width = 1u << (static_cast<Word>(header.width_shift) & 31u);
    record->height = 1u << (static_cast<Word>(header.height_shift) & 31u);
    record->flag1 = (header.flags >> 1) & 1u;
    record->priority_bits = header.priority_bits;
    record->flag0 = header.flags & 1u;
    record->extra = header.extra;
    record->mode_byte = header.mode_byte;
    record->mode = header.mode != 0;

    for (auto level = static_cast<Int>(static_cast<Word>(record->count) - 1u); level >= 0; --level)
        if (read_dxg_bitmap_10001e80(&record->bitmaps[level], file) != 1) return 0;
    for (Int i = 0; i < record->skipped_levels; ++i)
        if (skip_dxg_bitmap_10001f10(file) != 1) return 0;
    return 1;
}

// 10018B10: consume the entire mip stream without publishing bitmaps. ECX is unused.
Word __stdcall skip_dxg_mip_stream_10018b10(PapyFile* file) {
    MipHeader header{};
    if (!read_mip_header(file, header)) return 0;
    for (Int i = 0; i < header.count; ++i)
        if (skip_dxg_bitmap_10001f10(file) != 1) return 0;
    return 1;
}

// 10018840: the file is borrowed even when a cache miss or a skip fails.
__declspec(noinline) Word __fastcall load_dxg_texture_record_10018840(
    void* storage, void*, const char* name, PapyFile* file, Byte force_file, Byte skip, Byte has_stream) {
    auto* record = static_cast<TextureRecord*>(storage);
    set_dxg_texture_paths_10017f20(record, nullptr, file, name);
    if (record->cache_name) ::_memFree(record->cache_name);
    record->cache_name = make_dxg_texture_name_10017e10(file, record->filename, record->directory);
    if (!record->cache_name) return 0;

    const auto position = ::fileGetCurrentPosition(file);
    if (static_cast<Int>(position) > 0) record->file_position = position;
    auto* const renderer = dxg_bound_renderer_100b5aac;
    if (renderer && !force_file) {
        using Acquire = Word (__thiscall*)(DxgRenderer*, void**, const char*, Byte);
        const Byte* table;
        std::memcpy(&table, renderer, sizeof table);
        Acquire acquire;
        std::memcpy(&acquire, table + 0xf8, sizeof acquire);
        if (acquire(renderer, &record->resource, record->cache_name, 1) == 1) {
            if (!skip || !has_stream) return 1;
            return file ? skip_dxg_mip_stream_10018b10(file) : 0;
        }
    }
    if (file && read_dxg_mip_stream_10018920(record, nullptr, file, force_file == 0) == 1) return 1;
    finish_dxg_texture_upload_10017970(record);
    return 0;
}

} // namespace nr::graphics
