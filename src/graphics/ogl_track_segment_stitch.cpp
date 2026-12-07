#include "../platform/msvc_alias.h"
#include "ogl_first_context.h"
#include "ogl_material_draw.h"
#include "../core/x87_trig.h"

#include <new>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {
using Count = std::int32_t;
using Word = std::uint32_t;
using Byte = std::uint8_t;
using Wide = long double;
using nr2003::core::binding_store_float;

enum class Edge { previous, next };
struct Curves {
    void* upper;
    void* lower;
};
struct BoundaryRows {
    void* curve[128];
    Count count = 0;
};
struct InteriorRows {
    Count first = -1;
    Count count = 0;
};
struct Normal { float x, y, z; };
struct TexCoord { float u, v; };
struct AuxiliaryRow { float x, y, z, w; };

struct Transition {
    Count count;
    void** points;
    Normal* normals;
    AuxiliaryRow* auxiliary;
    void* current;
    void* neighbor;
    TexCoord* channels[9];
};
NR_ASSERT_LAYOUT_32((sizeof(Normal) == 0xc && sizeof(TexCoord) == 8 && sizeof(AuxiliaryRow) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(Transition) == 0x3c && offsetof(Transition, channels) == 0x18), "");

Curves component_curves(const void* component) {
    return {ogl_module_field<void*>(component, 4), ogl_module_field<void*>(component, 8)};
}

// Each row replaces the previous row's upper curve. Stock checks continuity from row 2.
bool collect_boundary_rows(const void* segment, BoundaryRows& rows) {
    const auto count = ogl_module_field<Count>(segment, 0x1c);
    if (count <= 0) return true;
    const auto* components = ogl_module_field<void* const*>(segment, 0x20);
    for (Count i = 0; i < count; ++i) {
        const auto curves = component_curves(components[i]);
        rows.curve[i] = curves.lower;
        rows.curve[i + 1] = curves.upper;
        if (i > 1 && curves.lower != ogl_module_field<void*>(components[i - 1], 4)) return false;
    }
    rows.count = count + 1;
    return true;
}

std::uint16_t compare_station(const void* curve, unsigned offset, float limit) {
    const Wide station = ogl_module_field<float>(curve, offset);
    const Wide rhs = static_cast<Wide>(limit);
    if (station > rhs) return 0x0000u;
    if (station < rhs) return 0x0100u;
    if (station == rhs) return 0x4000u;
    return 0x4500u;
}

template<Edge edge>
InteriorRows match_boundary(const BoundaryRows& rows, const Curves& source, float low, float high) {
    constexpr bool previous = edge == Edge::previous;
    constexpr unsigned station = previous ? 0x22c : 0x228;
    constexpr unsigned dest_point = previous ? 0x218 : 0x1e8;
    constexpr unsigned source_point = previous ? 0x1e8 : 0x218;
    InteriorRows interior;
    for (Count i = 0; i < rows.count; ++i) {
        auto* curve = rows.curve[i];
        if (compare_station(curve, station, low) == 0 && compare_station(curve, station, high) == 0x0100) {
            if (interior.first == -1) interior.first = i;
            ++interior.count;
        } else {
            const auto* match = compare_station(curve, station, low) == 0x4000 ? source.lower :
                compare_station(curve, station, high) == 0x4000 ? source.upper : nullptr;
            if (match) std::memcpy(static_cast<Byte*>(curve) + dest_point,
                static_cast<const Byte*>(match) + source_point, 4 * sizeof(Word));
        }
    }
    return interior;
}

template<class T>
T* allocate_rows(Count count) {
    void* storage = nullptr;
    if (!ogl_mem_allocate_10057d0e(&storage, static_cast<Word>(count) * sizeof(T))) return nullptr;
    return static_cast<T*>(storage);
}

void free_transition(Transition* transition) {
    if (transition->points) ogl_mem_free_10057d08(transition->points);
    if (transition->normals) ogl_mem_free_10057d08(transition->normals);
    if (transition->auxiliary) ogl_mem_free_10057d08(transition->auxiliary);
    for (auto& channel : transition->channels) {
        if (channel) ogl_mem_free_10057d08(channel);
        channel = nullptr;
    }
    transition->count = 0;
    transition->points = nullptr;
    transition->normals = nullptr;
    ogl_mem_free_10057d08(transition);
}

template<Edge edge>
Wide coord(const void* curve, Count offset) {
    if constexpr (edge == Edge::previous) {
        return ogl_module_field<float>(curve, offset);
    } else {
        const Wide delta = ogl_module_field<float>(curve, offset + 4);
        return delta + ogl_module_field<float>(curve, offset);
    }
}

template<Edge edge>
void fill_channel(TexCoord* channel, Count slot, const Curves& source, void* const* rows,
    Count count, float low, float high) {
    const Count base = slot * 0x20;
    // The lower pair rounds before interpolation. The upper pair stays extended.
    float u, v;
    binding_store_float(&u, coord<edge>(source.lower, base + 0xc4));
    binding_store_float(&v, coord<edge>(source.lower, base + 0xcc));
    const Wide upper_u = coord<edge>(source.upper, base + 0xd4);
    const Wide upper_v = coord<edge>(source.upper, base + 0xdc);
    const Wide span = static_cast<Wide>(high) - low;
    const Wide du = upper_u - u;
    const Wide dv = upper_v - v;
    channel[0] = {u, v};
    constexpr unsigned station = edge == Edge::previous ? 0x22c : 0x228;
    for (Count i = 0; i < count; ++i) {
        const Wide position = ogl_module_field<float>(rows[i], station);
        const Wide t = (position - low) / span;
        binding_store_float(&channel[i + 1].u, du * t + u);
        binding_store_float(&channel[i + 1].v, dv * t + v);
    }
    binding_store_float(&channel[count + 1].u, upper_u);
    binding_store_float(&channel[count + 1].v, upper_v);
}

const Byte* channel_layout(const void* component) {
    return ogl_module_field<const Byte*>(ogl_module_field<const void*>(component, 0), 0x5c);
}

template<Edge edge>
bool build_channels(Transition& transition, const void* component, const Curves& source,
    void* const* rows, Count count, float low, float high) {
    bool success = true;
    const auto groups = ogl_module_field<Count>(channel_layout(component), 0x1c);
    for (Count i = 0; i < groups; ++i) {
        const auto* group = channel_layout(component) + 0x24 + i * 0x1c;
        for (Count j = 0; j < ogl_module_field<Count>(group, 4); ++j) {
            const auto index = ogl_module_field<Count>(group, 0xc + j * sizeof(Count));
            auto* channel = allocate_rows<TexCoord>(transition.count);
            transition.channels[index] = channel;
            if (!channel) {
                success = false;
                break;
            }
            if (index == 6 && !transition.auxiliary) {
                const auto size = transition.count;
                auto* auxiliary = allocate_rows<AuxiliaryRow>(size);
                if (auxiliary)
                    for (Count k = 0; k < size; ++k) auxiliary[k] = {0, 0, 0, 1};
                transition.auxiliary = auxiliary;
            }
            fill_channel<edge>(channel, index, source, rows, count, low, high);
        }
    }
    return success;
}

using SampleNormals = void (__fastcall*)(void*, void*, void*, int);

void sample_normals(void* curve, unsigned slot, Normal (&out)[4]) {
    const auto* table = ogl_module_field<const Byte*>(curve, 0);
    ogl_module_field<SampleNormals>(table, slot)(curve, nullptr, out, 1);
}

template<Edge edge>
void publish_transition(Transition& transition, void* component, void* const* rows, Count count) {
    constexpr bool previous = edge == Edge::previous;
    constexpr unsigned endpoint = previous ? 0xa4 : 0xb4;
    constexpr unsigned neighbor_endpoint = previous ? 0xb4 : 0xa4;
    constexpr unsigned end_normal = previous ? 0 : 1;
    constexpr unsigned middle_normal = 1 - end_normal;
    Normal first[4]{};
    Normal second[4]{};

    auto* lower = ogl_module_field<Byte*>(component, 8);
    transition.points[0] = lower + endpoint;
    sample_normals(lower, 0x1c, first);
    std::memcpy(transition.normals, &first[end_normal], sizeof(Normal));
    for (Count i = 0; i < count; ++i) {
        auto* curve = static_cast<Byte*>(rows[i]);
        transition.points[i + 1] = curve + neighbor_endpoint;
        sample_normals(curve, 0x1c, first);
        sample_normals(curve, 0x20, second);
        const auto& a = first[middle_normal];
        const auto& b = second[middle_normal];
        auto* normal = transition.normals + i + 1;
        const Wide x = static_cast<Wide>(a.x) + b.x;
        const Wide y = static_cast<Wide>(b.y) + a.y;
        const Wide z = static_cast<Wide>(b.z) + a.z;
        float z_rounded;
        binding_store_float(&z_rounded, z);
        binding_store_float(&normal->x, x);
        binding_store_float(&normal->y, y);
        std::memcpy(&normal->z, &z_rounded, sizeof(float));
        normalize_ogl_material_vector_10058a20(normal, nullptr);
    }
    auto* upper = ogl_module_field<Byte*>(component, 4);
    transition.points[count + 1] = upper + endpoint;
    sample_normals(upper, 0x20, first);
    ogl_module_store(component, previous ? 0x30 : 0x34, &transition);
    std::memcpy(transition.normals + count + 1, &first[end_normal], sizeof(Normal));
}

template<Edge edge>
bool stitch_edge(void* current, void* neighbor, void* component, const Curves& source,
    const BoundaryRows& rows) {
    constexpr bool previous = edge == Edge::previous;
    constexpr unsigned station = previous ? 0x228 : 0x22c;
    const auto range = previous ? source : component_curves(component);
    const float low = ogl_module_field<float>(range.lower, station);
    const float high = ogl_module_field<float>(range.upper, station);
    const auto interior = match_boundary<edge>(rows, source, low, high);
    if (interior.count <= 0) return true;

    auto* storage = allocate_rows<Transition>(1);
    if (!storage) return false;
    auto& transition = *::new (storage) Transition{};
    transition.current = current;
    transition.neighbor = neighbor;
    transition.count = interior.count + 2;
    transition.points = allocate_rows<void*>(transition.count);
    const auto size = transition.count;
    auto* normals = allocate_rows<Normal>(size);
    if (normals)
        for (Count i = 0; i < size; ++i) normals[i] = {};
    transition.normals = normals;
    // Only the point array and requested channel allocations gate native failure.
    const auto* middle = rows.curve + interior.first;
    if (!transition.points || !build_channels<edge>(transition, component, source, middle,
            interior.count, low, high)) {
        free_transition(&transition);
        return false;
    }
    publish_transition<edge>(transition, component, middle, interior.count);
    return true;
}
} // namespace

std::uint32_t __fastcall stitch_ogl_track_segment_10038780(void* current, void*, void* previous, void* next) {
    BoundaryRows previous_rows, next_rows;
    if (!collect_boundary_rows(previous, previous_rows) || !collect_boundary_rows(next, next_rows)) return 0;
    for (Count i = 0; i < ogl_module_field<Count>(current, 0x1c); ++i) {
        auto* component = ogl_module_field<void* const*>(current, 0x20)[i];
        const auto curves = component_curves(component);
        if (!stitch_edge<Edge::previous>(current, previous, component, curves, previous_rows) ||
            !stitch_edge<Edge::next>(current, next, component, curves, next_rows)) return 0;
    }
    return 1;
}

} // namespace nr::graphics
