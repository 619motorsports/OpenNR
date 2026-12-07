#include "../platform/msvc_alias.h"
#include "renderer_vertices.h"
#include <intrin.h>

// === src/graphics/renderer_vertices_lifetime.cpp ===
namespace nr2003::menus {

// NR2003.exe 0x005da000. See docs/graphics.md.
void* __fastcall initialize_vertex_list_005da000(void* object) {
    initialize_renderer_object_005d8c00(object);
    static_cast<volatile RendererCloneHeader*>(object)->table = vertex_list_table_006f86ec;
    return object;
}

// Main 005DA070..005DA07A, 11 bytes. Publish the list table before object cleanup.
#pragma optimize("", off)
__declspec(noinline) void __fastcall dispose_vertex_list_005da070(void* object) {
    static_cast<volatile RendererCloneHeader*>(object)->table = vertex_list_table_006f86ec;
    dispose_renderer_object_005d8c20(object);
}
#pragma optimize("", on)

// NR2003.exe 0x005da080. See docs/graphics.md.
void* __fastcall initialize_vertex_channels_005da080(void* object) {
    auto* const channels = static_cast<volatile RendererVertexChannels*>(object);
    for (std::uint32_t index = 0; index != 24; ++index)
        channels->channels[index] = nullptr;
    channels->table = vertex_channels_table_006f8710;
    return object;
}

// Main 005DA0E0..005DA2B6, 471 bytes. Clear the slots after all conditional frees.
#pragma optimize("", off)
__declspec(noinline) void __fastcall dispose_vertex_channels_005da0e0(void* object) {
    auto* const channels = static_cast<volatile RendererVertexChannels*>(object);
    auto* const first = channels->channels[0];
    channels->table = vertex_channels_table_006f8710;
    if (first != nullptr) _memFree(first);
    for (std::uint32_t index = 1; index != 24; ++index) {
        auto* const data = channels->channels[index];
        if (data != nullptr) _memFree(data);
    }
    for (std::uint32_t index = 0; index != 24; ++index)
        channels->channels[index] = nullptr;
}
#pragma optimize("", on)

// Main 005DAA20..005DAA67, 72 bytes. Initialize channels before publishing the plain vertex tables.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall initialize_plain_vertices_005daa20(void* object) {
    initialize_vertex_list_005da000(object);
    auto* const channels = &static_cast<RendererPlainVertices*>(object)->attributes;
    initialize_vertex_channels_005da080(channels);
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    words[0] = reinterpret_cast<std::uint32_t>(plain_vertices_table_006f8718);
    for (std::uint32_t index = 0x70 / 4; index != 0x90 / 4; ++index)
        words[index] = 0;
    words[0x0c / 4] = reinterpret_cast<std::uint32_t>(plain_channels_table_006f8714);
    return object;
}
#pragma optimize("", on)

// Main 005DAA70..005DAB36, 199 bytes. Clear primary buffers before channel and base cleanup.
#pragma optimize("", off)
__declspec(noinline) void __fastcall dispose_plain_vertices_005daa70(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    const auto first = words[0x74 / 4];
    words[0] = reinterpret_cast<std::uint32_t>(plain_vertices_table_006f8718);
    words[0x0c / 4] = reinterpret_cast<std::uint32_t>(plain_channels_table_006f8714);
    if (first != 0) _memFree(reinterpret_cast<void*>(first));
    for (std::uint32_t index = 0x78 / 4; index != 0x90 / 4; ++index) {
        const auto data = words[index];
        if (data != 0) _memFree(reinterpret_cast<void*>(data));
    }
    for (std::uint32_t index = 0x70 / 4; index != 0x90 / 4; ++index)
        words[index] = 0;
    dispose_vertex_channels_005da0e0(&static_cast<RendererPlainVertices*>(object)->attributes);
    dispose_vertex_list_005da070(object);
}
#pragma optimize("", on)

// Main 005E3DB0..005E3DD1, 34 bytes. Read the flag after cleanup.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall destroy_vertex_list_005e3db0(void* object, void*, std::uint32_t flags) {
    dispose_vertex_list_005da070(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1) != 0 && object != nullptr) _memFree(object);
    return object;
}
#pragma optimize("", on)

// Main 005E3DE0..005E3E01, 34 bytes. Read the flag after cleanup.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall destroy_vertex_channels_005e3de0(void* object, void*, std::uint32_t flags) {
    dispose_vertex_channels_005da0e0(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1) != 0 && object != nullptr) _memFree(object);
    return object;
}
#pragma optimize("", on)

// Main 005E3E20..005E3E41, 34 bytes. Read the flag after cleanup.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall destroy_plain_vertices_005e3e20(void* object, void*, std::uint32_t flags) {
    dispose_plain_vertices_005daa70(object);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    if ((flag & 1) != 0 && object != nullptr) _memFree(object);
    return object;
}
#pragma optimize("", on)

// NR2003.exe 0x005e4a10. See docs/graphics.md.
void* __fastcall destroy_plain_channels_005e4a10(void* object, void* edx, std::uint32_t flags) {
    return destroy_plain_vertices_005e3e20(static_cast<std::uint8_t*>(object) - 0x0c, edx, flags);
}

// NR2003.exe 0x005d81c0. See docs/graphics.md.
void* __cdecl create_plain_vertices_005d81c0() {
    void* allocation = nullptr;
    if (_memAlloc(&allocation, 0x90) == 0 || allocation == nullptr) return nullptr;
    auto* const object = initialize_plain_vertices_005daa20(allocation);
    if (object != nullptr) {
        auto* const header = static_cast<volatile RendererCloneHeader*>(object);
        header->references = header->references + 1u;
    }
    return object;
}

// Main 005DA010..005DA033, 36 bytes. Use the incoming count home as the allocation output.
#pragma optimize("", off)
__declspec(noinline) void* __cdecl allocate_vertex_channel_005da010(std::uint32_t) {
    auto* const home = static_cast<std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto count = *static_cast<volatile std::uint32_t*>(home);
    const auto status = _memAlloc(reinterpret_cast<void**>(home), count * 8u);
    const auto output = *static_cast<volatile std::uint32_t*>(home);
    return status != 0 ? reinterpret_cast<void*>(output) : nullptr;
}
#pragma optimize("", on)

}
#pragma optimize("", on)

// === src/graphics/renderer_vertices_access.cpp ===
namespace nr2003::menus {

static const char vertex_list_name_text_00754f88[] = "VertexListDescriptor";
static const char plain_vertices_name_text_00754fa0[] = "PlainVertexListDescriptor";

// NR2003.exe 0x005e3da0. See docs/graphics.md.
const char* __fastcall vertex_list_name_005e3da0(void*) {
    return vertex_list_name_text_00754f88;
}

// NR2003.exe 0x005e3e10. See docs/graphics.md.
const char* __fastcall plain_vertices_name_005e3e10(void*) {
    return plain_vertices_name_text_00754fa0;
}

// NR2003.exe 0x005e3d70. See docs/graphics.md.
void* __fastcall copy_vertex_list_coordinates_005e3d70(void*, void*, void*) {
    return nullptr;
}

// NR2003.exe 0x005e3d80. See docs/graphics.md.
void __fastcall vertex_list_coordinates_005e3d80(void*, void*, std::uint32_t, float*) {}

// NR2003.exe 0x005e3d90. See docs/graphics.md.
std::uint32_t __fastcall vertex_list_count_005e3d90(void*) {
    return 0;
}

// NR2003.exe 0x005dad30. See docs/graphics.md.
void __fastcall plain_vertices_coordinates_005dad30(void* object, void*, std::uint32_t index, float* out) {
    const auto* const vertices = static_cast<const RendererPlainVertices*>(object);
    out[0] = static_cast<float>(vertices->x[index]);
    out[1] = static_cast<float>(vertices->y[index]);
    out[2] = static_cast<float>(vertices->z[index]);
}

// NR2003.exe 0x005dad20. See docs/graphics.md.
std::uint32_t __fastcall plain_vertices_count_005dad20(void* object) {
    return static_cast<const RendererPlainVertices*>(object)->count;
}

}

// === src/graphics/renderer_vertices_archive.cpp ===
namespace nr2003::menus {

namespace {
std::uint32_t archive_mode(const Archive* archive) {
    return *reinterpret_cast<const std::uint32_t*>(
        reinterpret_cast<const std::uint8_t*>(archive) + 5);
}
}

// NR2003.exe 0x005e0be0. See docs/graphics.md.
std::uint32_t __fastcall archive_vertex_list_005e0be0(void* object, void*, Archive* archive) {
    if (archive_renderer_object_005e0300(object, nullptr, archive) != 1u) return 0;
    std::int32_t version = 1;
    if (!archive->transferBytes(&version, 4)) return 0;
    if (archive_mode(archive) == 0 && version != 1) return 0;
    return 1;
}

// NR2003.exe 0x005e11f0. See docs/graphics.md.
std::uint32_t __fastcall archive_plain_vertices_005e11f0(void* object, void*, Archive* archive) {
    if (archive_vertex_list_005e0be0(object, nullptr, archive) != 1u) return 0;
    std::int32_t version = 1;
    if (!archive->transferBytes(&version, 4)) return 0;
    if (archive_mode(archive) == 0 && version != 1) return 0;

    auto* const vertices = static_cast<RendererPlainVertices*>(object);
    if (!archive->transferBytes(&vertices->count, 4)) return 0;
    if (static_cast<std::int32_t>(vertices->count) > 0x4098) return 0;

    auto* const columns = &vertices->x;
    for (std::uint32_t i = 0; i != 7; ++i) {
        if (!archive->transferPointer(reinterpret_cast<void**>(&columns[i]), vertices->count * 8u))
            return 0;
    }
    return archive_vertex_channels_005e0c40(&vertices->attributes, nullptr, archive, vertices->count) == 1u ? 1u : 0u;
}

// NR2003.exe 0x005e0c40. See docs/graphics.md.
std::uint32_t __fastcall archive_vertex_channels_005e0c40(void* object, void*, Archive* archive, std::uint32_t count) {
    std::int32_t version = 3;
    if (!archive->transferBytes(&version, 4)) return 0;
    if (archive_mode(archive) == 0 && version > 3) return 0;

    auto* const channels = static_cast<RendererVertexChannels*>(object);
    const std::uint32_t bytes = count * 8u;
    for (std::uint32_t i = 0; i != 4; ++i) {
        if (!archive->transferPointer(reinterpret_cast<void**>(&channels->channels[i]), bytes))
            return 0;
    }
    const std::uint32_t first = (version < 3 && archive_mode(archive) == 0) ? 8u : 4u;
    for (std::uint32_t i = first; i != 24; ++i) {
        if (!archive->transferPointer(reinterpret_cast<void**>(&channels->channels[i]), bytes))
            return 0;
    }
    return 1;
}

}

// === src/graphics/renderer_vertices_copy.cpp ===
namespace nr2003::menus {

static const char plain_vertices_count_text_00754ac0[] = "%snum_vertices = %d\n";

// NR2003.exe 0x005da2c0. See docs/graphics.md.
bool __fastcall copy_vertex_channels_005da2c0(void* object, void*, void* destination, void*, std::uint32_t count) {
    auto* const source = static_cast<volatile RendererVertexChannels*>(object);
    auto* const target = static_cast<volatile RendererVertexChannels*>(destination);
    bool ok = true;
    for (std::uint32_t i = 0; i != 24; ++i) {
        if (source->channels[i] == nullptr) continue;
        const std::uint32_t bytes = count * 8u;
        void* allocation = nullptr;
        const auto status = _memAlloc(&allocation, bytes);
        auto* const published = status != 0 ? static_cast<double*>(allocation) : nullptr;
        target->channels[i] = published;
        if (published == nullptr) {
            if (i == 23) return false;
            ok = false;
            continue;
        }
        const auto* from = reinterpret_cast<const volatile std::uint32_t*>(source->channels[i]);
        auto* to = reinterpret_cast<volatile std::uint32_t*>(published);
        for (std::uint32_t words = bytes / 4u; words != 0; --words)
            *to++ = *from++;
    }
    return ok;
}

// Main 005DAD60..005DAF92, 563 bytes. Keep the context-home status and forward DWORD copies.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall copy_plain_vertices_data_005dad60(
    void* object, void* inherited_edx, void* volatile destination_home, void* volatile context_home) {
    auto* const destination = destination_home;
    auto* const graph = context_home;
    auto* const input = static_cast<volatile std::uint32_t*>(object);
    auto* const output = static_cast<volatile std::uint32_t*>(destination);
    auto* const status_home = reinterpret_cast<volatile std::uint8_t*>(&context_home);
    if (!copy_renderer_object_data_005d8cf0(object, inherited_edx, destination, graph)) return false;
    output[0x70 / 4] = input[0x70 / 4];
    auto* const output_channels = &static_cast<RendererPlainVertices*>(destination)->attributes;
    const auto initial_status = static_cast<std::uint8_t>(copy_vertex_channels_005da2c0(
        &static_cast<RendererPlainVertices*>(object)->attributes, output_channels,
        output_channels, graph, input[0x70 / 4]));
    const auto first = input[0x74 / 4];
    *status_home = initial_status;
    if (first != 0 && initial_status != 0) {
        auto* const allocated = allocate_vertex_channel_005da010(input[0x70 / 4]);
        output[0x74 / 4] = reinterpret_cast<std::uint32_t>(allocated);
        if (allocated != nullptr) {
            auto remaining = (input[0x70 / 4] * 8u) / 4u;
            auto* from = reinterpret_cast<volatile std::uint32_t*>(input[0x74 / 4]);
            auto* to = static_cast<volatile std::uint32_t*>(allocated);
            while (remaining-- != 0) *to++ = *from++;
        } else {
            *status_home = 0;
        }
    }
    for (std::uint32_t index = 0x78 / 4; index != 0x8c / 4; ++index) {
        const auto data = input[index];
        if (data != 0 && *status_home != 0) {
            auto* const allocated = allocate_vertex_channel_005da010(input[0x70 / 4]);
            output[index] = reinterpret_cast<std::uint32_t>(allocated);
            if (allocated != nullptr) {
                auto remaining = (input[0x70 / 4] * 8u) / 4u;
                auto* from = reinterpret_cast<volatile std::uint32_t*>(input[index]);
                auto* to = static_cast<volatile std::uint32_t*>(allocated);
                while (remaining-- != 0) *to++ = *from++;
            } else {
                *status_home = 0;
            }
        }
    }
    const auto last = input[0x8c / 4];
    const auto last_status = *reinterpret_cast<volatile bool*>(status_home);
    if (last != 0 && last_status != 0) {
        auto* const allocated = allocate_vertex_channel_005da010(input[0x70 / 4]);
        output[0x8c / 4] = reinterpret_cast<std::uint32_t>(allocated);
        if (allocated == nullptr) return false;
        auto remaining = (input[0x70 / 4] * 8u) / 4u;
        auto* from = reinterpret_cast<volatile std::uint32_t*>(input[0x8c / 4]);
        auto* to = static_cast<volatile std::uint32_t*>(allocated);
        while (remaining-- != 0) *to++ = *from++;
        return *reinterpret_cast<volatile bool*>(status_home);
    }
    return last_status;
}
#pragma optimize("", on)

// Main 005DAFE0..005DB02F, 80 bytes. Reuse a graph entry or register a successful vertex copy.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall copy_plain_vertices_graph_005dafe0(void* object, void* inherited_edx, void* context) {
    using Lookup = void* (__fastcall*)(void*, void*, void*);
    using Insert = void (__fastcall*)(void*, void*, void*, void*);
    auto* const graph = context;
    const auto lookup_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto lookup = reinterpret_cast<Lookup>(reinterpret_cast<volatile std::uint32_t*>(lookup_table)[3]);
    if (auto* const existing = lookup(graph, inherited_edx, object)) return existing;
    auto* const copy = create_plain_vertices_005d81c0();
    if (copy == nullptr) return nullptr;
    if (!copy_plain_vertices_data_005dad60(object, nullptr, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    const auto insert_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto insert = reinterpret_cast<Insert>(reinterpret_cast<volatile std::uint32_t*>(insert_table)[2]);
    insert(graph, reinterpret_cast<void*>(insert_table), object, copy);
    return copy;
}
#pragma optimize("", on)

// NR2003.exe 0x005dac80. See docs/graphics.md.
void* __fastcall build_plain_vertices_005dac80(void* object, void*, void* builder) {
    using CountFn = std::uint32_t (__fastcall*)(void*);
    using PopulateFn = void (__fastcall*)(void*, void*, void*);
    struct VisitorContext {
        void** table;
        void* destination;
        void* source;
    };

    auto* const result = static_cast<RendererPlainVertices*>(create_plain_vertices_005d81c0());
    if (result == nullptr) return nullptr;

    const auto count_vtable = *static_cast<void* const* const*>(builder);
    const auto count = reinterpret_cast<CountFn>(count_vtable[2])(builder);
    result->count = count;
    result->x = static_cast<double*>(allocate_vertex_channel_005da010(count));
    result->y = static_cast<double*>(allocate_vertex_channel_005da010(result->count));
    result->z = static_cast<double*>(allocate_vertex_channel_005da010(result->count));
    result->normal_x = static_cast<double*>(allocate_vertex_channel_005da010(result->count));
    result->normal_y = static_cast<double*>(allocate_vertex_channel_005da010(result->count));
    result->normal_z = static_cast<double*>(allocate_vertex_channel_005da010(result->count));

    VisitorContext visitor{plain_vertex_visitor_table_006f873c, result, object};
    const auto populate_vtable = *static_cast<void* const* const*>(builder);
    reinterpret_cast<PopulateFn>(populate_vtable[3])(builder, nullptr, &visitor);
    return result;
}

// NR2003.exe 0x005dab40. See docs/graphics.md.
void __fastcall collect_plain_vertices_005dab40(void* visitor, void*, std::uint32_t out_index, std::uint32_t i0, std::uint32_t i1, std::uint32_t i2) {
    struct VisitorContext {
        void** table;
        RendererPlainVertices* destination;
        const RendererPlainVertices* source;
    };

    const auto* const ctx = static_cast<const VisitorContext*>(visitor);
    const auto* const source = ctx->source;

    const float p0x = static_cast<float>(source->x[i0]);
    const float p0y = static_cast<float>(source->y[i0]);
    const float p0z = static_cast<float>(source->z[i0]);

    const double x1 = source->x[i1];
    const double y1 = source->y[i1];
    const float p1z = static_cast<float>(source->z[i1]);

    const double x2 = source->x[i2];
    const float p2y = static_cast<float>(source->y[i2]);
    const float p2z = static_cast<float>(source->z[i2]);

    const float e1x = static_cast<float>(x1 - p0x);
    const float e1y = static_cast<float>(y1 - p0y);
    const float e1z = p1z - p0z;

    const float e2x = static_cast<float>(x2 - x1);
    const double e2y = p2y - y1;
    const double e2z = p2z - p1z;

    float normal[3];
    normal[2] = static_cast<float>(e1y * e2x - e2y * e1x);
    normal[0] = static_cast<float>(e2y * e1z - e2z * e1y);
    normal[1] = static_cast<float>(e2z * e1x - e1z * e2x);

    normalize_track_vector_005f6a70(normal);

    auto* const dst = ctx->destination;
    dst->x[out_index] = p0x;
    dst->y[out_index] = p0y;
    dst->z[out_index] = p0z;
    dst->normal_x[out_index] = normal[0];
    dst->normal_y[out_index] = normal[1];
    dst->normal_z[out_index] = normal[2];
}

// NR2003.exe 0x005dafa0. See docs/graphics.md.
void __fastcall describe_plain_vertices_005dafa0(void* object, void* inherited_edx, void* context) {
    void* scope = context;
    begin_renderer_description_005d8b90(&scope, inherited_edx, context, object);
    const auto count = static_cast<const volatile RendererPlainVertices*>(object)->count;
    renderer_diagnostic_006c75a5(plain_vertices_count_text_00754ac0, static_cast<const char*>(context) + 4, count);
    end_renderer_description_005d8be0(&scope);
}

}
#pragma optimize("", on)

// === src/graphics/renderer_vertices_tables.cpp ===
namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* vertex_list_table_006f86ec[9] = {
    reinterpret_cast<void*>(archive_vertex_list_005e0be0),
    reinterpret_cast<void*>(vertex_list_name_005e3da0),
    reinterpret_cast<void*>(destroy_vertex_list_005e3db0),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(copy_vertex_list_coordinates_005e3d70),
    reinterpret_cast<void*>(vertex_list_coordinates_005e3d80),
    reinterpret_cast<void*>(vertex_list_count_005e3d90)
};
void* vertex_channels_table_006f8710[1] = {
    reinterpret_cast<void*>(destroy_vertex_channels_005e3de0)
};
void* plain_channels_table_006f8714[1] = {
    reinterpret_cast<void*>(destroy_plain_channels_005e4a10)
};
void* plain_vertices_table_006f8718[9] = {
    reinterpret_cast<void*>(archive_plain_vertices_005e11f0),
    reinterpret_cast<void*>(plain_vertices_name_005e3e10),
    reinterpret_cast<void*>(destroy_plain_vertices_005e3e20),
    reinterpret_cast<void*>(describe_plain_vertices_005dafa0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_plain_vertices_graph_005dafe0),
    reinterpret_cast<void*>(build_plain_vertices_005dac80),
    reinterpret_cast<void*>(plain_vertices_coordinates_005dad30),
    reinterpret_cast<void*>(plain_vertices_count_005dad20)
};
void* plain_vertex_visitor_table_006f873c[1] = {
    reinterpret_cast<void*>(collect_plain_vertices_005dab40)
};

NR_ASSERT_LAYOUT_32((sizeof(vertex_list_table_006f86ec) == 36), "");
NR_ASSERT_LAYOUT_32((sizeof(vertex_channels_table_006f8710) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(plain_channels_table_006f8714) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(plain_vertices_table_006f8718) == 36), "");
NR_ASSERT_LAYOUT_32((sizeof(plain_vertex_visitor_table_006f873c) == 4), "");

}
