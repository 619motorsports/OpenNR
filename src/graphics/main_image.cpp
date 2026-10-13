#include "main_image.h"
#include "pixels.h"
#include "menus/bff_input.h"
#include "core/series_profiles.h"
#include "runtime/rts.h"

#include <cstring>

__declspec(dllimport) success __cdecl _fileReadInt32(::PapyFile*, long*);
__declspec(dllimport) success __cdecl fileGetDir(char*);
extern "C" __declspec(dllimport) unsigned long long __cdecl rdtsc();

namespace nr2003::menus {

std::int32_t __cdecl read_bitmap_surface_005d58e0(PapyFile*, void**);
std::int32_t __cdecl read_main_surface_005eb930(void**, PapyFile*);

std::uint32_t main_surface_bytes_00f6e884 = 0;
std::uint32_t image_id_counter_00f5e878 = 0;

// NR2003.exe 0x006f380c contains one deleting destructor entry.
static void* image_table_006f380c[] = {reinterpret_cast<void*>(destroy_image_004e8de0)};

// NR2003.exe 0x005eba40. See docs/graphics.md.
void __cdecl release_main_surface_005eba40(void* value) {
    auto surface = static_cast<nr::graphics::PixelSurface*>(value);
    main_surface_bytes_00f6e884 -= surface->allocation_size;
    surface->allocation_size = 0;
    if (surface->pixels != nullptr) ::_memFree(surface->pixels);
    surface->pixels = nullptr;
    ::_memFree(surface);
}

// NR2003.exe 0x005d7be0. See docs/graphics.md.
void __fastcall clear_image_005d7be0(MainImage* image) {
    image->table = image_table_006f380c;
    if (image->frames != nullptr) ::_memFree(image->frames);
    image->frames = nullptr;
    if (image->surface != nullptr) release_main_surface_005eba40(image->surface);
    image->surface = nullptr;
    if (image->name != nullptr) ::_memFree(image->name);
    image->name = nullptr;
    image->frame_count = 0;
}

// NR2003.exe 0x004e8de0. The unused EDX argument retains the native destructor ABI.
MainImage* __fastcall destroy_image_004e8de0(MainImage* image, void*, std::uint32_t flags) {
    clear_image_005d7be0(image);
    if ((flags & 1) != 0 && image != nullptr) ::_memFree(image);
    return image;
}

// NR2003.exe 0x005d7a40. See docs/graphics.md.
static char* __cdecl image_path_005d7a40(const char* path) {
    char directory[1028];
    const char* prefix = "\\";
    if (static_cast<int>(::fileGetDir(directory)) != 0) {
        auto index = static_cast<std::int32_t>(std::strlen(directory)) - 1;
        std::int32_t separators = 0;
        if (index > 0) {
            while (directory[index] != ':') {
                if (directory[index] == '\\') ++separators;
                if (separators > 1) break;
                --index;
                if (index < 1) break;
            }
            prefix = directory + index;
        }
    }
    void* allocation = nullptr;
    const auto prefix_length = static_cast<std::uint32_t>(std::strlen(prefix));
    const auto path_length = static_cast<std::uint32_t>(std::strlen(path));
    const auto length = prefix_length + path_length + 2;
    if (static_cast<int>(::_memAlloc(&allocation, length)) == 0) return nullptr;
    auto output = static_cast<char*>(allocation);
    if (output != nullptr) {
        std::memcpy(output, prefix, prefix_length + 1);
        output[prefix_length] = '\\';
        output[prefix_length + 1] = '\0';
        std::memcpy(output + prefix_length + 1, path, path_length + 1);
    }
    return output;
}

#pragma pack(push, 1)
struct StpContext {
    std::int32_t count;
    std::uint8_t header_read;
    std::uint8_t data_read;
    MainImage* image;
};
#pragma pack(pop)
static_assert(sizeof(StpContext) == 10);
static_assert(offsetof(StpContext, image) == 6);

// NR2003.exe 0x005d7c30. See docs/graphics.md.
static std::int32_t __cdecl stp_header_005d7c30(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size) return 0;
    auto context = static_cast<StpContext*>(value);
    if (static_cast<int>(::_fileReadInt32(file, reinterpret_cast<long*>(&context->count))) == 0) return 0;
    void* frames = nullptr;
    const auto allocated = ::_memAlloc(&frames, static_cast<std::uint32_t>(context->count) * 12);
    context->image->frames = static_cast<int>(allocated) != 0 ? frames : nullptr;
    if (context->image->frames == nullptr) return 0;
    context->image->frame_count = context->count;
    context->header_read = 1;
    return 1;
}

// NR2003.exe 0x005d7ce0. See docs/graphics.md.
static std::int32_t __cdecl stp_data_005d7ce0(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size) return 0;
    auto context = static_cast<StpContext*>(value);
    if (context->header_read == 0) return 0;
    if (static_cast<int>(::_fileReadExact(file, context->image->frames,
        static_cast<std::uint32_t>(context->count) * 12)) == 0) return 0;
    context->data_read = 1;
    return 1;
}

// NR2003.exe 0x005d7d70. See docs/graphics.md.
static std::int32_t __cdecl stp_surface_005d7d70(void* value, unsigned long, unsigned long, long, ::PapyFile* file) {
    auto context = static_cast<StpContext*>(value);
    if (context->header_read != 0 && context->image->surface == nullptr) {
        return read_main_surface_005eb930(&context->image->surface, reinterpret_cast<PapyFile*>(file)) == 1 ? 1 : 0;
    }
    return 0;
}

struct StpParseEntry {
    unsigned long identifier;
    std::int32_t (__cdecl* callback)(void*, unsigned long, unsigned long, long, ::PapyFile*);
};
static_assert(sizeof(StpParseEntry) == 8);
// NR2003.exe 0x00754664.
static StpParseEntry stp_table_00754664[] = {
    {0x53544844, stp_header_005d7c30}, {0x44415441, stp_data_005d7ce0}, {0x424d4150, stp_surface_005d7d70}
};

// NR2003.exe 0x005d7b40. See docs/graphics.md.
std::int32_t MainImage::decode_stp_005d7b40(const char* path, PapyFile* file) {
    name = image_path_005d7a40(path);
    if (name == nullptr) return 0;
    unsigned long identifier;
    unsigned long version;
    long size;
    auto native_file = reinterpret_cast<::PapyFile*>(file);
    if (static_cast<int>(::piffPeekChunkHeader(&identifier, &version, &size, native_file)) == 0 || identifier != 0x53544d50) return 0;
    StpContext context{0, 0, 0, this};
    return static_cast<int>(::piffParseContainer(&context, reinterpret_cast<::piffParseList*>(stp_table_00754664),
        3, native_file)) != 0 && context.header_read != 0 && context.data_read != 0 ? 1 : 0;
}

// NR2003.exe 0x005d7da0. See docs/graphics.md.
std::int32_t MainImage::adopt_surface_005d7da0(void* pixels, std::int32_t count, void* descriptors) {
    if (surface != nullptr || frame_count > 0 || count < 1 || pixels == nullptr) return 0;
    surface = pixels;
    frame_count = count;
    void* allocation = nullptr;
    const auto allocated = ::_memAlloc(&allocation, 16);
    name = static_cast<int>(allocated) != 0 ? static_cast<char*>(allocation) : nullptr;
    if (name == nullptr) return 0;
    const auto previous = image_id_counter_00f5e878 & 0xffff;
    image_id_counter_00f5e878 = (image_id_counter_00f5e878 & 0xffff0000) | ((previous + 1) & 0xffff);
    const auto timestamp = static_cast<std::uint32_t>(::rdtsc());
    nr2003::core::format_006c4f81(name, "%08x_%u", timestamp, previous);
    frames = descriptors;
    return 1;
}

// NR2003.exe 0x005d3ad0. See docs/graphics.md.
std::int32_t __cdecl load_stp_005d3ad0(PapyFile* file, void** output) {
    *output = nullptr;
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, 24)) != 0 && allocation != nullptr) {
        auto image = static_cast<MainImage*>(allocation);
        *image = {image_table_006f380c, 1, nullptr, nullptr, nullptr, 0};
        const auto path = ::fileName(reinterpret_cast<::PapyFile*>(file));
        if (image->decode_stp_005d7b40(path, file) == 1) {
            *output = image;
            return 1;
        }
        --image->references;
        if (static_cast<std::int32_t>(image->references) < 1) {
            using Destroy = MainImage* (__thiscall*)(MainImage*, std::uint32_t);
            reinterpret_cast<Destroy>(image->table[0])(image, 1);
        }
    }
    return 0;
}

// NR2003.exe 0x005d5670. See docs/graphics.md.
std::int32_t __cdecl load_bitmap_005d5670(PapyFile* file, void** output) {
    *output = nullptr;
    void* surface = nullptr;
    if (read_bitmap_surface_005d58e0(file, &surface) != 1) return 0;
    void* allocation = nullptr;
    const auto image_allocated = ::_memAlloc(&allocation, 24);
    auto image = static_cast<int>(image_allocated) != 0 ? static_cast<MainImage*>(allocation) : nullptr;
    if (image != nullptr) *image = {image_table_006f380c, 1, nullptr, nullptr, nullptr, 0};
    allocation = nullptr;
    const auto frames_allocated = ::_memAlloc(&allocation, 12);
    auto descriptor = static_cast<int>(frames_allocated) != 0 ? static_cast<std::uint16_t*>(allocation) : nullptr;
    if (image != nullptr) {
        if (descriptor != nullptr) {
            const auto pixels = static_cast<nr::graphics::PixelSurface*>(surface);
            descriptor[0] = 0;
            descriptor[1] = 0;
            descriptor[2] = static_cast<std::uint16_t>(pixels->width);
            descriptor[3] = static_cast<std::uint16_t>(pixels->height);
            descriptor[4] = 0;
            descriptor[5] = 0;
            if (image->adopt_surface_005d7da0(surface, 1, descriptor) != 0) {
                *output = image;
                return 1;
            }
        }
        --image->references;
        if (static_cast<std::int32_t>(image->references) < 1) {
            using Destroy = MainImage* (__thiscall*)(MainImage*, std::uint32_t);
            reinterpret_cast<Destroy>(image->table[0])(image, 1);
        }
    }
    if (descriptor != nullptr) ::_memFree(descriptor);
    release_main_surface_005eba40(surface);
    return 0;
}

// NR2003.exe 0x005d3930. See docs/graphics.md.
bool __cdecl bind_bitmap_005d3930(void* value, void** output) {
    if (renderer_00f5e874 == nullptr) return false;
    using Bind = std::int32_t (__thiscall*)(void*, void**, void*);
    auto table = *static_cast<void***>(renderer_00f5e874);
    const auto result = reinterpret_cast<Bind>(table[0x110 / 4])(renderer_00f5e874, output, value);
    auto image = static_cast<MainImage*>(value);
    --image->references;
    if (static_cast<std::int32_t>(image->references) < 1) {
        using Destroy = MainImage* (__thiscall*)(MainImage*, std::uint32_t);
        reinterpret_cast<Destroy>(image->table[0])(image, 1);
    }
    return result == 1;
}

}
