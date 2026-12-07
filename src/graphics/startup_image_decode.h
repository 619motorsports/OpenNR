#pragma once
#include "../platform/msvc_alias.h"

#include "pixels.h"
#include "runtime/rts.h"

#include <cstring>

namespace nr2003::graphics::detail {

// Main 005EAA10, Server 005EA520. Each EXE has its own allocation total.
inline std::int32_t create_surface(void** output, std::uint32_t format,
    std::int32_t width, std::int32_t height, std::uint32_t& allocated_bytes) {
    void* allocation = nullptr;
    const auto allocated = ::_memAlloc(&allocation, 24);
    *output = static_cast<int>(allocated) != 0 ? allocation : nullptr;
    if (*output == nullptr) return 0;
    auto surface = static_cast<nr::graphics::PixelSurface*>(*output);
    surface->allocation_size = 0;
    const auto columns = static_cast<std::uint32_t>(width);
    const auto rows = static_cast<std::uint32_t>(height);
    switch (format) {
    case 3: case 4: case 5: case 12: case 13: case 17:
        surface->stride = (columns * 2 + 2) & 0xfffffffc;
        surface->allocation_size = surface->stride * rows;
        break;
    case 6: case 15:
        surface->stride = (columns * 3 + 3) & 0xfffffffc;
        surface->allocation_size = surface->stride * rows;
        break;
    case 7: case 14: case 16:
        surface->stride = columns * 4;
        surface->allocation_size = surface->stride * rows;
        break;
    case 8: case 9:
        surface->stride = (columns + 3) & 0xfffffffc;
        surface->allocation_size = surface->stride * rows;
        break;
    case 10:
        surface->stride = static_cast<std::uint32_t>((width < 4 ? 4 : width) >> 1);
        surface->allocation_size = surface->stride * static_cast<std::uint32_t>(height < 4 ? 4 : height);
        break;
    case 11:
        surface->stride = static_cast<std::uint32_t>(width < 4 ? 4 : width);
        surface->allocation_size = surface->stride * static_cast<std::uint32_t>(height < 4 ? 4 : height);
        break;
    default:
        // The original branch passes the output address to _memFree.
        ::_memFree(output);
        return 0;
    }
    allocation = nullptr;
    const auto pixels_allocated = ::_memAlloc(&allocation, surface->allocation_size);
    surface = static_cast<nr::graphics::PixelSurface*>(*output);
    surface->pixels = static_cast<int>(pixels_allocated) != 0 ? static_cast<std::uint8_t*>(allocation) : nullptr;
    if (surface->pixels != nullptr) {
        surface->format = format;
        surface->width = width;
        surface->height = height;
        allocated_bytes += surface->allocation_size;
        return 1;
    }
    if (surface != nullptr) ::_memFree(surface);
    *output = nullptr;
    return 0;
}
#pragma pack(push, 1)
struct SurfaceReadContext {
    std::uint8_t format;
    std::int32_t width;
    std::int32_t height;
    std::uint32_t stride;
    std::uint8_t compression;
    std::uint8_t header_read;
    std::uint8_t allocate;
    void* surface;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SurfaceReadContext) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceReadContext, width) == 1), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceReadContext, height) == 5), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceReadContext, stride) == 9), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceReadContext, compression) == 13), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceReadContext, header_read) == 14), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceReadContext, allocate) == 15), "");
NR_ASSERT_LAYOUT_32((offsetof(SurfaceReadContext, surface) == 16), "");

// Main 005EBA80, Server 005EB590.
template<std::uint32_t& AllocatedBytes>
static std::int32_t __cdecl surface_header(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size || size != 14) return 0;
    auto context = static_cast<SurfaceReadContext*>(value);
    if (static_cast<int>(::_fileReadExact(file, context, 14)) == 0) return 0;
    context->header_read = 1;
    if (context->allocate == 0) return 1;
    return create_surface(&context->surface, context->format, context->width, context->height, AllocatedBytes);
}

// Main 005EBBB0, Server 005EB6C0.
inline std::int32_t __cdecl reject_surface_palette(void*, unsigned long, unsigned long, long, ::PapyFile*) {
    return 0;
}

// Main 005EBBC0, Server 005EB6D0.
inline std::int32_t __cdecl surface_data(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_size != size || actual_version != version) return 0;
    const auto context = static_cast<SurfaceReadContext*>(value);
    if (context->header_read == 0 || context->surface == nullptr) return 0;
    const auto surface = static_cast<nr::graphics::PixelSurface*>(context->surface);
    auto expected = static_cast<std::uint32_t>(context->height) * context->stride;
    if ((context->format == 10 || context->format == 11) && context->height < 4) expected = context->stride * 4;
    if (context->compression == 0) {
        if (expected != static_cast<std::uint32_t>(size)) return 0;
        return static_cast<int>(::_fileReadExact(file, surface->pixels, static_cast<unsigned long>(size))) != 0 ? 1 : 0;
    }
    if (context->compression == 1) {
        return static_cast<int>(::fileReadCompressed(file, reinterpret_cast<char*>(surface->pixels),
            static_cast<unsigned long>(size), expected)) != 0 ? 1 : 0;
    }
    return 0;
}

// Main 007553E4 and Server 0075444C.
template<std::uint32_t& AllocatedBytes>
static piffParseList surface_entries[] = {
    {0x424d4844, surface_header<AllocatedBytes>}, {0x434d4150, reject_surface_palette},
    {0x44415441, surface_data}
};

template<std::uint32_t& AllocatedBytes>
static bool read_surface(SurfaceReadContext& context, ::PapyFile* file) {
    unsigned long identifier;
    unsigned long version;
    long size;
    if (static_cast<int>(::piffPeekChunkHeader(&identifier, &version, &size, file)) == 0 || identifier != 0x424d4150)
        return false;
    context.allocate = 1;
    return static_cast<int>(::piffParseContainer(&context, surface_entries<AllocatedBytes>, 3, file)) != 0
        && context.header_read != 0;
}

// Main 005D7A40, Server 005D7550.
inline char* image_path(const char* path) {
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
template<class Image>
struct StpContext {
    long count;
    std::uint8_t header_read;
    std::uint8_t data_read;
    Image* image;
};
#pragma pack(pop)

// Main 005D7C30, Server 005D7740.
template<class Image>
static std::int32_t __cdecl stp_header(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size) return 0;
    auto context = static_cast<StpContext<Image>*>(value);
    if (static_cast<int>(::_fileReadInt32(file, &context->count)) == 0) return 0;
    void* frames = nullptr;
    const auto allocated = ::_memAlloc(&frames, static_cast<std::uint32_t>(context->count) * 12);
    context->image->frames = static_cast<int>(allocated) != 0 ? frames : nullptr;
    if (context->image->frames == nullptr) return 0;
    context->image->frame_count = context->count;
    context->header_read = 1;
    return 1;
}

// Main 005D7CE0, Server 005D77F0.
template<class Image>
static std::int32_t __cdecl stp_data(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size) return 0;
    auto context = static_cast<StpContext<Image>*>(value);
    if (context->header_read == 0) return 0;
    if (static_cast<int>(::_fileReadExact(file, context->image->frames,
        static_cast<std::uint32_t>(context->count) * 12)) == 0) return 0;
    context->data_read = 1;
    return 1;
}

// Main 005D7D70, Server 005D7880.
template<class Image, auto ReadSurface>
static std::int32_t __cdecl stp_surface(void* value, unsigned long, unsigned long, long, ::PapyFile* file) {
    auto context = static_cast<StpContext<Image>*>(value);
    return context->header_read != 0 && context->image->surface == nullptr
        && ReadSurface(&context->image->surface, file) == 1 ? 1 : 0;
}

// Main 00754664, Server 007536CC.
template<class Image, auto ReadSurface>
static piffParseList stp_entries[] = {
    {0x53544844, stp_header<Image>}, {0x44415441, stp_data<Image>}, {0x424d4150, stp_surface<Image, ReadSurface>}
};

template<class Image, auto ReadSurface>
static std::int32_t decode_stp(Image* image, const char* path, ::PapyFile* file) {
    NR_ASSERT_LAYOUT_32((sizeof(StpContext<Image>) == 10), "");
    NR_ASSERT_LAYOUT_32((offsetof(StpContext<Image>, image) == 6), "");
    image->name = image_path(path);
    if (image->name == nullptr) return 0;
    unsigned long identifier;
    unsigned long version;
    long size;
    if (static_cast<int>(::piffPeekChunkHeader(&identifier, &version, &size, file)) == 0 || identifier != 0x53544d50)
        return 0;
    StpContext<Image> context{0, 0, 0, image};
    return static_cast<int>(::piffParseContainer(&context, stp_entries<Image, ReadSurface>, 3, file)) != 0
        && context.header_read != 0 && context.data_read != 0 ? 1 : 0;
}

}
