#include "main_image.h"
#include "pixels.h"
#include "runtime/rts.h"

__declspec(dllimport) success __cdecl fileReadCompressed(::PapyFile*, char*, unsigned long, unsigned long);

namespace nr2003::menus {

// NR2003.exe 0x005eaa10. See docs/graphics.md.
std::int32_t __cdecl create_main_surface_005eaa10(void** output, std::uint32_t format,
    std::int32_t width, std::int32_t height) {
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
        main_surface_bytes_00f6e884 += surface->allocation_size;
        return 1;
    }
    if (surface != nullptr) ::_memFree(surface);
    *output = nullptr;
    return 0;
}

#pragma pack(push, 1)
struct MainSurfaceContext {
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
static_assert(sizeof(MainSurfaceContext) == 20);
static_assert(offsetof(MainSurfaceContext, width) == 1);
static_assert(offsetof(MainSurfaceContext, height) == 5);
static_assert(offsetof(MainSurfaceContext, stride) == 9);
static_assert(offsetof(MainSurfaceContext, compression) == 13);
static_assert(offsetof(MainSurfaceContext, header_read) == 14);
static_assert(offsetof(MainSurfaceContext, allocate) == 15);
static_assert(offsetof(MainSurfaceContext, surface) == 16);

// NR2003.exe 0x005eba80. See docs/graphics.md.
static std::int32_t __cdecl main_surface_header_005eba80(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size || size != 14) return 0;
    auto context = static_cast<MainSurfaceContext*>(value);
    if (static_cast<int>(::_fileReadExact(file, context, 14)) == 0) return 0;
    context->header_read = 1;
    if (context->allocate == 0) return 1;
    return create_main_surface_005eaa10(&context->surface, context->format, context->width, context->height) != 0 ? 1 : 0;
}

// NR2003.exe 0x005ebbb0 is the original rejection callback.
static std::int32_t __cdecl main_surface_reject_005ebbb0(void*, unsigned long, unsigned long, long, ::PapyFile*) {
    return 0;
}

// NR2003.exe 0x005ebbc0. See docs/graphics.md.
static std::int32_t __cdecl main_surface_data_005ebbc0(void* value, unsigned long identifier,
    unsigned long version, long size, ::PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(::piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_size != size || actual_version != version) return 0;
    const auto context = static_cast<MainSurfaceContext*>(value);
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

struct MainSurfaceEntry {
    unsigned long identifier;
    std::int32_t (__cdecl* callback)(void*, unsigned long, unsigned long, long, ::PapyFile*);
};
static_assert(sizeof(MainSurfaceEntry) == 8);
// NR2003.exe 0x007553e4.
static MainSurfaceEntry main_surface_table_007553e4[] = {
    {0x424d4844, main_surface_header_005eba80}, {0x434d4150, main_surface_reject_005ebbb0},
    {0x44415441, main_surface_data_005ebbc0}
};

// NR2003.exe 0x005eb930. See docs/graphics.md.
std::int32_t __cdecl read_main_surface_005eb930(void** output, PapyFile* file) {
    unsigned long identifier;
    unsigned long version;
    long size;
    auto native_file = reinterpret_cast<::PapyFile*>(file);
    if (static_cast<int>(::piffPeekChunkHeader(&identifier, &version, &size, native_file)) == 0 || identifier != 0x424d4150) return 0;
    MainSurfaceContext context{};
    context.allocate = 1;
    if (static_cast<int>(::piffParseContainer(&context, reinterpret_cast<::piffParseList*>(main_surface_table_007553e4),
        3, native_file)) != 0 && context.header_read != 0) {
        *output = context.surface;
        return 1;
    }
    if (context.surface != nullptr) release_main_surface_005eba40(context.surface);
    return 0;
}

}
