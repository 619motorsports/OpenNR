#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_resource_reader_cache.h"
#include "core/x87_trig.h"

#include <new>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {

const char* __cdecl ogl_compiled_name_10042b40();

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Table = const void* const*;
using nr2003::core::binding_cos;
using nr2003::core::binding_sin;
using nr2003::core::binding_store_float;

struct DetailDescriptor {
    Byte header[0x0c];
    void* appearance;
    double station;
    double lateral;
    double length;
    double width;
    double angle;
    const double* u;
    const double* v;
};

struct Point { float x, y, z; };
struct TexCoord { float u, v; };
struct CompiledDetail {
    Table primary;
    Word references;
    Table archive;
    Point lower;
    Point upper;
    Byte has_bounds;
    Byte padding[3];
    void* texture;
    TexCoord* uv;
    Point* vertices;
    Point* normals;
    Word count;
};

NR_ASSERT_LAYOUT_32((sizeof(DetailDescriptor) == 0x40 && offsetof(DetailDescriptor, appearance) == 0x0c &&
    offsetof(DetailDescriptor, station) == 0x10 && offsetof(DetailDescriptor, angle) == 0x30 &&
    offsetof(DetailDescriptor, u) == 0x38 && offsetof(DetailDescriptor, v) == 0x3c), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledDetail) == 0x3c && offsetof(CompiledDetail, archive) == 8 &&
    offsetof(CompiledDetail, lower) == 0x0c && offsetof(CompiledDetail, upper) == 0x18 &&
    offsetof(CompiledDetail, has_bounds) == 0x24 && offsetof(CompiledDetail, texture) == 0x28 &&
    offsetof(CompiledDetail, uv) == 0x2c && offsetof(CompiledDetail, vertices) == 0x30 &&
    offsetof(CompiledDetail, normals) == 0x34 && offsetof(CompiledDetail, count) == 0x38), "");
NR_ASSERT_LAYOUT_32((sizeof(Point) == 0x0c && sizeof(TexCoord) == 8), "");

struct TrackSample {
    Byte prefix[0x20];
    float height;
    Byte suffix[0x34];
};
NR_ASSERT_LAYOUT_32((sizeof(TrackSample) == 0x58 && offsetof(TrackSample, height) == 0x20), "");

using Sample = void (__cdecl*)(TrackSample*, const Point*);
using Position = Word (__cdecl*)(float*, float*, float*, float*, float*, float*, float*,
    float*, float*, float*, float*, float, float, Word);
using Coordinates = Word (__cdecl*)(float*, float*, float*, float*, float*, float*, float*,
    float*, float*, float*, float*, float*, float*, float, float, float, Word);

// These are callback fields in the renderer object, not virtual table slots.
template<class Callback>
Callback renderer_callback(unsigned offset) {
    return ogl_module_field<Callback>(static_cast<void* volatile&>(ogl_renderer_interface_10079e64), offset);
}

void include_point(CompiledDetail& detail, const Point& point) {
    if (!detail.has_bounds) {
        detail.upper.x = point.x;
        detail.lower.x = point.x;
        detail.has_bounds = 1;
        detail.upper.y = point.y;
        detail.lower.y = point.y;
        detail.upper.z = point.z;
        detail.lower.z = point.z;
        return;
    }
    if (detail.upper.x < point.x) detail.upper.x = point.x;
    if (point.x < detail.lower.x) detail.lower.x = point.x;
    if (detail.upper.y < point.y) detail.upper.y = point.y;
    if (point.y < detail.lower.y) detail.lower.y = point.y;
    if (detail.upper.z < point.z) detail.upper.z = point.z;
    if (point.z < detail.lower.z) detail.lower.z = point.z;
}

// 10041AC5..10041C8C. Form and drape the corners before allocating the strips.
void project_corners(CompiledDetail& detail, const volatile DetailDescriptor& source, Point (&corners)[4], float& scratch) {
    Point center;
    const volatile float lateral = static_cast<float>(source.lateral);
    const volatile float station = static_cast<float>(source.station);
    renderer_callback<Position>(8)(&center.x, &center.y, &center.z, &scratch, &scratch,
        &scratch, &scratch, &scratch, &scratch, &scratch, &scratch, station, lateral, 0);

    constexpr double negative_half = -0.5;
    const volatile float left = static_cast<float>(static_cast<long double>(source.width) * negative_half);
    const volatile float bottom = static_cast<float>(static_cast<long double>(source.length) * negative_half);
    const volatile float right = static_cast<float>(static_cast<long double>(source.width) * ogl_initial_math_10065560);
    const volatile float top = static_cast<float>(static_cast<long double>(source.length) * ogl_initial_math_10065560);
    corners[0] = {left, bottom, center.z};
    corners[1] = {right, bottom, center.z};
    corners[2] = {right, top, center.z};
    corners[3] = {left, top, center.z};
    const auto cosine = binding_cos(source.angle);
    const auto sine = binding_sin(source.angle);
    for (auto& corner : corners) {
        const auto y = sine * corner.x + cosine * corner.y;
        const auto x = cosine * corner.x - sine * corner.y;
        binding_store_float(&corner.x, x + center.x);
        binding_store_float(&corner.y, y + center.y);
    }

    TrackSample sample;
    for (auto& corner : corners) {
        renderer_callback<Sample>(4)(&sample, &corner);
        corner.z = sample.height;
        include_point(detail, corner);
    }
}

// The second array is not checked in stock. Pass its three raw addresses even if it is null.
void write_strip_row(CompiledDetail& detail, unsigned row, const Point& corner, float& scratch) {
    auto& vertex = detail.vertices[row];
    vertex = corner;
    const auto normal = reinterpret_cast<std::uintptr_t>(detail.normals) + row * sizeof(Point);
    renderer_callback<Coordinates>(0x0c)(&scratch, &scratch, &scratch, &scratch, &scratch, &scratch,
        reinterpret_cast<float*>(normal), reinterpret_cast<float*>(normal + 4), reinterpret_cast<float*>(normal + 8),
        &scratch, &scratch, &scratch, &scratch, vertex.x, vertex.y, corner.z, 0);
}

void reset_detail_draw_state() {
    auto* renderer = static_cast<void* volatile&>(ogl_renderer_interface_10079e64);
    auto* table = ogl_module_field<const Byte*>(renderer, 0);
    const auto reset = *reinterpret_cast<void (__thiscall* const volatile*)(void*)>(table + 0x180);
    reset(renderer);
}

} // namespace

void* __fastcall delete_ogl_track_detail_10042b50(void*, void*, Word);

namespace {
struct DetailTables {
    const void* archive[2];
    const void* primary[2];
};
NR_ASSERT_LAYOUT_32((offsetof(DetailTables, primary) == 8 && sizeof(DetailTables) == 16), "");

const DetailTables detail_tables_100670bc = {
    {reinterpret_cast<const void*>(&add_reference_ogl_archive_10023040),
     reinterpret_cast<const void*>(&release_ogl_archive_10023050)},
    {reinterpret_cast<const void*>(&ogl_compiled_name_10042b40),
     reinterpret_cast<const void*>(&delete_ogl_track_detail_10042b50)},
};
} // namespace

__declspec(noinline) void* __fastcall construct_ogl_track_detail_100419a0(void* storage) {
    volatile auto& detail = *::new (storage) CompiledDetail;
    detail.references = 1;
    detail.archive = ogl_pool_table_1006597c;
    detail.lower.x = 0;
    detail.lower.y = 0;
    detail.lower.z = 0;
    detail.upper.x = 0;
    detail.upper.y = 0;
    detail.upper.z = 0;
    detail.has_bounds = 0;
    detail.texture = nullptr;
    detail.uv = nullptr;
    detail.vertices = nullptr;
    detail.normals = nullptr;
    detail.count = 0;
    detail.primary = detail_tables_100670bc.primary;
    detail.archive = detail_tables_100670bc.archive;
    return storage;
}

void __fastcall destroy_ogl_track_detail_100419f0(void* storage) {
    auto& detail = *static_cast<volatile CompiledDetail*>(storage);
    auto* texture = detail.texture;
    detail.primary = detail_tables_100670bc.primary;
    detail.archive = detail_tables_100670bc.archive;
    if (texture) release_ogl_object_100060a0(texture);
    if (auto* uv = detail.uv) ogl_mem_free_10057d08(uv);
    if (auto* vertices = detail.vertices) ogl_mem_free_10057d08(vertices);
    if (auto* normals = detail.normals) ogl_mem_free_10057d08(normals);
    detail.texture = nullptr;
    detail.uv = nullptr;
    detail.vertices = nullptr;
    detail.normals = nullptr;
    detail.count = 0;
    detail.primary = ogl_pool_table_100658bc;
}

void* __fastcall delete_ogl_track_detail_10042b50(void* detail, void*, Word flags) {
    destroy_ogl_track_detail_100419f0(detail);
    if ((flags & 1) && detail) ogl_mem_free_10057d08(detail);
    return detail;
}

__declspec(noinline) void* __cdecl compile_ogl_track_detail_10041a60(void* source, Word, Word) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(CompiledDetail)) || !storage) return nullptr;
    auto* detail = static_cast<CompiledDetail*>(construct_ogl_track_detail_100419a0(storage));
    const auto& descriptor = *static_cast<const volatile DetailDescriptor*>(source);
    if (descriptor.appearance && descriptor.u && descriptor.v) {
        Point corners[4];
        float scratch;
        project_corners(*detail, descriptor, corners, scratch);

        void* array = nullptr;
        const bool vertices_allocated = ogl_mem_allocate_10057d0e(&array, 4 * sizeof(Point)) != 0;
        detail->vertices = vertices_allocated ? static_cast<Point*>(array) : nullptr;
        const bool normals_allocated = ogl_mem_allocate_10057d0e(&array, 4 * sizeof(Point)) != 0;
        detail->normals = normals_allocated ? static_cast<Point*>(array) : nullptr;
        constexpr unsigned strip_order[] = {0, 1, 3, 2};
        if (detail->vertices) {
            for (unsigned row = 0; row != 4; ++row)
                write_strip_row(*detail, row, corners[strip_order[row]], scratch);
            detail->count = 4;
            const bool uv_allocated = ogl_mem_allocate_10057d0e(&array, 4 * sizeof(TexCoord)) != 0;
            detail->uv = uv_allocated ? static_cast<TexCoord*>(array) : nullptr;
            if (detail->uv) {
                for (unsigned row = 0; row != 4; ++row) {
                    auto& uv = detail->uv[strip_order[row]];
                    auto* const u = descriptor.u;
                    auto* const v = descriptor.v;
                    binding_store_float(&uv.u, u[row]);
                    binding_store_float(&uv.v, v[row]);
                }
                if (auto* appearance = acquire_ogl_resource_reader_10005f70(descriptor.appearance, 1, 0)) {
                    auto* view = static_cast<Byte*>(appearance) + 0x34;
                    using GetTexture = Word (__thiscall*)(void*, void**);
                    const auto get_texture = ogl_module_field<GetTexture>(ogl_module_field<Table>(view, 0), 4);
                    get_texture(view, &storage);
                    release_ogl_object_100060a0(appearance);
                    detail->texture = storage ? static_cast<Byte*>(storage) - 0x34 : nullptr;
                    if (detail->texture) return detail;
                }
            }
        }
    }
    release_ogl_object_100060a0(detail);
    return nullptr;
}

void* __cdecl create_ogl_track_detail_descriptor_10042770(void* source, Word first, Word second) {
    [[clang::musttail]] return compile_ogl_track_detail_10041a60(source, second, first);
}

// The Track owner keeps this list. Each successful compile transfers one reference to it.
Word __fastcall compile_ogl_track_detail_list_100377f0(void* track, void*, void* descriptor) {
    const auto count = ogl_frame_field<std::int32_t>(descriptor, 0x1c);
    if (count < 1) return 1;
    void* array = descriptor;
    const auto allocated = ogl_mem_allocate_10057d0e(&array, static_cast<Word>(count) * sizeof(void*));
    auto& list = ogl_frame_field<void**>(track, 0x28);
    auto& size = ogl_frame_field<std::int32_t>(track, 0x2c);
    list = allocated ? static_cast<void**>(array) : nullptr;
    if (list) {
        auto remaining = ogl_frame_field<std::int32_t>(descriptor, 0x1c);
        std::int32_t index = 0;
        while (index < remaining) {
            auto* const sources = ogl_frame_field<void**>(descriptor, 0x20);
            auto* const item = compile_ogl_track_detail_10041a60(sources[index], 1, 0);
            list[index] = item;
            if (!item) goto rollback;
            remaining = ogl_frame_field<std::int32_t>(descriptor, 0x1c);
            ++index;
        }
        size = ogl_frame_field<std::int32_t>(descriptor, 0x1c);
        return 1;
    rollback:
        while (index > 0) release_ogl_object_100060a0(list[--index]);
    }
    if (list) ogl_mem_free_10057d08(list);
    size = 0;
    list = nullptr;
    return 0;
}

// The capture pass has its own state and list. Reuse the common strip drawer.
void __fastcall draw_ogl_track_details_10051000(void* scene) {
    reset_detail_draw_state();
    glColor4f(1, 1, 1, 1);
    auto volatile enable = &glEnable;
    enable(GL_BLEND);
    enable(GL_TEXTURE_2D);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    enable(GL_ALPHA_TEST);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    auto volatile disable_client = &glDisableClientState;
    disable_client(GL_COLOR_ARRAY);
    auto volatile enable_client = &glEnableClientState;
    enable_client(GL_VERTEX_ARRAY);
    enable_client(GL_NORMAL_ARRAY);
    enable_client(GL_TEXTURE_COORD_ARRAY);
    auto* const sentinel = static_cast<Byte*>(scene) + 0x2bf86;
    for (auto* node = ogl_frame_field<void*>(scene, 0x2bf8a); node != sentinel;
         node = ogl_frame_field<void*>(node, 4))
        draw_ogl_atlas_strip_1004ac20(ogl_frame_field<void*>(node, 8));
    enable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    disable_client(GL_TEXTURE_COORD_ARRAY);
    disable_client(GL_NORMAL_ARRAY);
    reset_detail_draw_state();
}

} // namespace nr::graphics
