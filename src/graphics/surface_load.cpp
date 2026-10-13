#include "surface_load.h"

#include <cstring>

struct piffParseList {
    unsigned long identifier;
    std::int32_t (__cdecl* callback)(void*, unsigned long, unsigned long, long, PapyFile*);
};

__declspec(dllimport) success __cdecl piffReadChunkHeader(unsigned long*, unsigned long*, long*, PapyFile*);
__declspec(dllimport) success __cdecl piffPeekChunkHeader(unsigned long*, unsigned long*, long*, PapyFile*);
__declspec(dllimport) success __cdecl piffParseContainer(void*, piffParseList*, int, PapyFile*);
__declspec(dllimport) success __cdecl _fileReadExact(PapyFile*, void*, unsigned long);
__declspec(dllimport) success __cdecl fileReadCompressed(PapyFile*, char*, unsigned long, unsigned long);
__declspec(dllimport) success __cdecl fileSeekFromCurrent(PapyFile*, long);

static_assert(sizeof(piffParseList) == 8);
static_assert(offsetof(piffParseList, callback) == 4);

namespace nr::graphics {

#pragma pack(push, 1)
struct SurfaceParseContext {
    std::uint8_t format;
    std::int32_t width;
    std::int32_t height;
    std::uint32_t stride;
    std::uint8_t compression;
    std::uint8_t header_read;
    std::uint8_t allocate;
    PixelSurface* surface;
};
#pragma pack(pop)

static_assert(sizeof(SurfaceParseContext) == 20);
static_assert(offsetof(SurfaceParseContext, width) == 1);
static_assert(offsetof(SurfaceParseContext, height) == 5);
static_assert(offsetof(SurfaceParseContext, stride) == 9);
static_assert(offsetof(SurfaceParseContext, compression) == 13);
static_assert(offsetof(SurfaceParseContext, header_read) == 14);
static_assert(offsetof(SurfaceParseContext, allocate) == 15);
static_assert(offsetof(SurfaceParseContext, surface) == 16);

// rend_ogl.dll 0x10001f90. See docs/graphics.md.
static std::int32_t __cdecl read_surface_header(void* data, unsigned long identifier,
    unsigned long version, long size, PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size || size != 14) return 0;
    auto context = static_cast<SurfaceParseContext*>(data);
    if (static_cast<int>(_fileReadExact(file, context, 14)) == 0) return 0;
    context->header_read = 1;
    if (context->allocate == 0) return 1;
    return create_surface(&context->surface, context->format, context->width, context->height) != 0 ? 1 : 0;
}

// rend_ogl.dll 0x10002040. See docs/graphics.md.
static std::int32_t __cdecl skip_surface_header(void* data, unsigned long identifier,
    unsigned long version, long size, PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_version != version || actual_size != size || size != 14) return 0;
    auto context = static_cast<SurfaceParseContext*>(data);
    if (static_cast<int>(_fileReadExact(file, context, 14)) == 0) return 0;
    context->header_read = 1;
    return 1;
}

// rend_ogl.dll 0x100020c0 is an original rejection callback.
static std::int32_t __cdecl reject_surface_chunk(void*, unsigned long, unsigned long, long, PapyFile*) {
    return 0;
}

// rend_ogl.dll 0x100020d0. See docs/graphics.md.
static std::int32_t __cdecl read_surface_data(void* data, unsigned long identifier,
    unsigned long version, long size, PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_size != size || actual_version != version) return 0;
    const auto context = static_cast<SurfaceParseContext*>(data);
    if (context->header_read == 0 || context->surface == nullptr) return 0;
    auto expected = static_cast<std::uint32_t>(context->height) * context->stride;
    if ((context->format == 10 || context->format == 11) && context->height < 4) expected = context->stride * 4;
    if (context->compression == 0) {
        if (expected != static_cast<std::uint32_t>(size)) return 0;
        return static_cast<int>(_fileReadExact(file, context->surface->pixels, static_cast<unsigned long>(size))) != 0 ? 1 : 0;
    }
    if (context->compression == 1) {
        return static_cast<int>(fileReadCompressed(file, reinterpret_cast<char*>(context->surface->pixels),
            static_cast<unsigned long>(size), expected)) != 0 ? 1 : 0;
    }
    return 0;
}

// rend_ogl.dll 0x100021f0. See docs/graphics.md.
static std::int32_t __cdecl skip_surface_data(void*, unsigned long identifier,
    unsigned long version, long size, PapyFile* file) {
    unsigned long actual_identifier;
    unsigned long actual_version;
    long actual_size;
    if (static_cast<int>(piffReadChunkHeader(&actual_identifier, &actual_version, &actual_size, file)) == 0
        || actual_identifier != identifier || actual_size != size || actual_version != version) return 0;
    return static_cast<int>(fileSeekFromCurrent(file, size));
}

// rend_ogl.dll 0x1006a330 and 0x1006a348.
static piffParseList surface_read_chunks[] = {
    {0x424d4844, read_surface_header}, {0x434d4150, reject_surface_chunk}, {0x44415441, read_surface_data}
};
static piffParseList surface_skip_chunks[] = {
    {0x424d4844, skip_surface_header}, {0x434d4150, reject_surface_chunk}, {0x44415441, skip_surface_data}
};

// rend_ogl.dll 0x10001e40. See docs/graphics.md.
std::int32_t read_surface(PixelSurface** output, PapyFile* file) {
    unsigned long identifier;
    unsigned long version;
    long size;
    if (static_cast<int>(piffPeekChunkHeader(&identifier, &version, &size, file)) == 0 || identifier != 0x424d4150) return 0;
    SurfaceParseContext context{};
    context.allocate = 1;
    if (static_cast<int>(piffParseContainer(&context, surface_read_chunks, 3, file)) != 0 && context.header_read != 0) {
        *output = context.surface;
        return 1;
    }
    if (context.surface != nullptr) release_surface(context.surface);
    return 0;
}

// rend_ogl.dll 0x10001ed0. See docs/graphics.md.
std::int32_t skip_surface(PapyFile* file) {
    unsigned long identifier;
    unsigned long version;
    long size;
    if (static_cast<int>(piffPeekChunkHeader(&identifier, &version, &size, file)) == 0 || identifier != 0x424d4150) return 0;
    SurfaceParseContext context{};
    context.allocate = 1;
    return static_cast<int>(piffParseContainer(&context, surface_skip_chunks, 3, file)) != 0 && context.header_read != 0 ? 1 : 0;
}

// rend_ogl.dll 0x100117b0. See docs/graphics.md.
std::int32_t __stdcall skip_surface_stream(PapyFile* file) {
    std::uint8_t header[32]{};
    if (static_cast<int>(_fileReadExact(file, header, 2)) != 1) return 0;
    const auto version = static_cast<std::uint16_t>(header[0] | (header[1] << 8));
    if (version != 2 && version != 3 && version != 4) return 0;
    if (static_cast<int>(_fileReadExact(file, header + 2, 30)) != 1) return 0;
    std::int32_t count;
    std::memcpy(&count, header + 16, sizeof(count));
    for (std::int32_t index = 0; index < count; ++index) {
        if (skip_surface(file) != 1) return 0;
    }
    return 1;
}

// rend_ogl.dll 0x100112c0. See docs/graphics.md.
void SurfaceSet::upload(std::uint32_t flags) {
    if (renderer_10079e88 != nullptr) {
        const auto vtable = *static_cast<void***>(renderer_10079e88);
        using Upload = std::int32_t (__thiscall*)(void*, void*, SurfaceSet*, std::uint32_t);
        auto result = reinterpret_cast<Upload>(vtable[0xf4 / 4])(renderer_10079e88,
            reinterpret_cast<std::uint8_t*>(this) + 0x18, this, flags);
        if (result == 1) release_surface_set(this);
    }
}

}
