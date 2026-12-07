#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];
std::uint8_t __cdecl release_node_100073d0(void*);
void __fastcall retain_node_archive_1004a690(std::uint8_t*);
std::uint8_t __fastcall release_node_archive_1004a6a0(std::uint8_t*);
void* __cdecl acquire_dxg_resource_reader_10007060(void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall compile_dxg_track_mesh_10044970(void*, void*, void*);
std::uint32_t __fastcall stitch_dxg_segments_10040a20(void*, void*, void*, void*);
void normalize_scene_direction_10060510(std::uint8_t*);
void* __cdecl build_dxg_descriptor_100496f0(void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall compile_dxg_track_first_strips_1003fe70(void*, void*, void*);
std::uint32_t __fastcall compile_dxg_track_second_strips_10040230(void*, void*, void*);

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
constexpr Word association_size = 0x4d0;
using Table = const void* const*;

struct CompiledTrack {
    Table primary;
    Word references;
    Table archive;
    float origin[3];
    void** segments;
    Count segment_count;
    void** resources;
    Count resource_count;
    void** details;
    Count detail_count;
    void* associations;
    float length;
    float half_length;
    float negative_half_length;
    Word descriptor_word;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledTrack) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTrack, archive) == 0x08 && offsetof(CompiledTrack, origin) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTrack, segments) == 0x18 && offsetof(CompiledTrack, segment_count) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTrack, resources) == 0x20 && offsetof(CompiledTrack, resource_count) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTrack, details) == 0x28 && offsetof(CompiledTrack, detail_count) == 0x2c), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTrack, associations) == 0x30 && offsetof(CompiledTrack, descriptor_word) == 0x40), "");

const char* __cdecl compiled_dxg_track_name_1004a3b0() { return "CompiledTrack"; }
void* __fastcall delete_dxg_track_1004a3c0(void*, void*, Word);

struct TrackTables {
    const void* archive[2];
    const void* primary[2];
};
NR_ASSERT_LAYOUT_32((sizeof(TrackTables) == 0x10 && offsetof(TrackTables, primary) == 0x08), "");
const TrackTables track_tables_1009a914{
    {reinterpret_cast<const void*>(retain_node_archive_1004a690),
     reinterpret_cast<const void*>(release_node_archive_1004a6a0)},
    {reinterpret_cast<const void*>(compiled_dxg_track_name_1004a3b0),
     reinterpret_cast<const void*>(delete_dxg_track_1004a3c0)},
};

void release_forward(void** const& readers, const Count& count) {
    if (readers)
        for (Count i = 0; i < count; ++i) release_node_100073d0(readers[i]);
}

void free_if_present(void* storage) {
    if (storage) _memFree(storage);
}
} // namespace

void* __fastcall construct_dxg_track_1003f9b0(void* storage) {
    auto& track = *::new (storage) CompiledTrack;
    track.references = 1;
    track.archive = dxg_abstract_archive_table_10097730;
    track.segments = nullptr;
    track.segment_count = 0;
    track.resources = nullptr;
    track.resource_count = 0;
    track.details = nullptr;
    track.detail_count = 0;
    track.descriptor_word = 0;
    track.primary = track_tables_1009a914.primary;
    track.archive = track_tables_1009a914.archive;
    track.origin[2] = track.origin[1] = track.origin[0] = 0;
    track.associations = nullptr;
    track.length = 0;
    track.half_length = 0;
    track.negative_half_length = 0;
    return &track;
}

void __fastcall destroy_dxg_track_1003f9f0(void* storage) {
    auto& track = *static_cast<CompiledTrack*>(storage);
    track.primary = track_tables_1009a914.primary;
    track.archive = track_tables_1009a914.archive;
    release_forward(track.segments, track.segment_count);
    free_if_present(track.segments);
    track.segments = nullptr;
    track.segment_count = 0;
    release_forward(track.resources, track.resource_count);
    release_forward(track.details, track.detail_count);
    free_if_present(track.resources);
    free_if_present(track.details);
    track.resources = nullptr;
    track.resource_count = 0;
    track.details = nullptr;
    track.detail_count = 0;
    free_if_present(track.associations);
    track.associations = nullptr;
    track.primary = dxg_compiled_root_table_10097670;
}

namespace {
void* __fastcall delete_dxg_track_1004a3c0(void* storage, void*, Word flags) {
    destroy_dxg_track_1003f9f0(storage);
    if ((flags & 1) && storage) _memFree(storage);
    return storage;
}

template<class T>
T read_field(const void* object, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, sizeof value);
    return value;
}

void* allocate(Word bytes) {
    void* storage;
    return _memAlloc(&storage, bytes) ? storage : nullptr;
}

enum class TrackEdge { previous, next };

using Byte = std::uint8_t;
using nr2003::core::binding_store_float;

struct TrackCurves {
    Byte* lower;
    Byte* upper;
};

struct TrackBoundary {
    Byte* rows[128];
    Count count;
};

struct TrackNormal { float x, y, z; };
struct TrackUV { float u, v; };

struct TrackTransition {
    Count count;
    Byte** points;
    TrackNormal* normals;
    void* current;
    void* neighbor;
    TrackUV* channels[9];
};
NR_ASSERT_LAYOUT_32((sizeof(TrackTransition) == 0x38 && offsetof(TrackTransition, channels) == 0x14), "");

TrackCurves track_curves(const Byte* component) {
    return {read_field<Byte*>(component, 8), read_field<Byte*>(component, 4)};
}

bool collect_track_boundary(const void* segment, TrackBoundary& boundary) {
    const auto count = read_field<Count>(segment, 0x1c);
    boundary.count = count > 0 ? count + 1 : 0;
    if (count <= 0) return true;
    auto* const components = read_field<Byte* const*>(segment, 0x20);
    for (Count i = 0; i < count; ++i) {
        const auto curves = track_curves(components[i]);
        boundary.rows[i] = curves.lower;
        boundary.rows[i + 1] = curves.upper;
        if (i > 1 && curves.lower != track_curves(components[i - 1]).upper) return false;
    }
    return true;
}

void release_transition(TrackTransition* transition) {
    free_if_present(transition->points);
    free_if_present(transition->normals);
    for (auto& channel : transition->channels) {
        free_if_present(channel);
        channel = nullptr;
    }
    transition->count = 0;
    transition->points = nullptr;
    transition->normals = nullptr;
    _memFree(transition);
}

template<TrackEdge edge>
long double edge_uv(const Byte* curve, unsigned offset) {
    if constexpr (edge == TrackEdge::previous) return read_field<float>(curve, offset);
    return static_cast<long double>(read_field<float>(curve, offset + 4)) + read_field<float>(curve, offset);
}

template<TrackEdge edge>
void fill_transition_channel(TrackUV* channel, const TrackCurves& curves, Word index,
                             Byte* const* middle, Count count, float low, float high) {
    constexpr unsigned station = edge == TrackEdge::previous ? 0x1bc : 0x1b8;
    const auto base = index * 0x20;
    binding_store_float(&channel[0].u, edge_uv<edge>(curves.lower, base + 0x54));
    binding_store_float(&channel[0].v, edge_uv<edge>(curves.lower, base + 0x5c));
    const auto upper_u = edge_uv<edge>(curves.upper, base + 0x64);
    const auto upper_v = edge_uv<edge>(curves.upper, base + 0x6c);
    const auto span = static_cast<long double>(high) - low;
    const auto du = upper_u - channel[0].u, dv = upper_v - channel[0].v;
    for (Count i = 0; i < count; ++i) {
        const auto t = (static_cast<long double>(read_field<float>(middle[i], station)) - low) / span;
        binding_store_float(&channel[i + 1].u, du * t + channel[0].u);
        binding_store_float(&channel[i + 1].v, dv * t + channel[0].v);
    }
    binding_store_float(&channel[count + 1].u, upper_u);
    binding_store_float(&channel[count + 1].v, upper_v);
}

void sample_track_normals(Byte* curve, unsigned slot, TrackNormal* normals) {
    using Sample = void (__thiscall*)(Byte*, TrackNormal*, Word);
    read_field<Sample>(read_field<const void*>(curve, 0), slot)(curve, normals, 1);
}

void copy_track_normal(TrackNormal& output, const TrackNormal& input) {
    output.x = input.x;
    binding_store_float(&output.y, input.y);
    binding_store_float(&output.z, input.z);
}

template<TrackEdge edge>
bool stitch_track_edge(void* current, void* neighbor, Byte* component, const TrackBoundary& boundary) {
    constexpr bool previous = edge == TrackEdge::previous;
    constexpr unsigned source_station = previous ? 0x1b8 : 0x1bc;
    constexpr unsigned adjacent_station = previous ? 0x1bc : 0x1b8;
    constexpr unsigned source_point = previous ? 0x178 : 0x1a8;
    constexpr unsigned adjacent_point = previous ? 0x1a8 : 0x178;
    constexpr unsigned end_normal = previous ? 0 : 1;
    constexpr unsigned middle_normal = 1 - end_normal;
    const auto curves = track_curves(component);
    const auto low = read_field<float>(curves.lower, source_station);
    const auto high = read_field<float>(curves.upper, source_station);
    Count first = -1, count = 0;
    for (Count row = 0; row < boundary.count; ++row) {
        auto* const curve = boundary.rows[row];
        const auto station = read_field<float>(curve, adjacent_station);
        if (station > low && station < high) {
            if (first < 0) first = row;
            ++count;
        } else if (const auto* same = station == low ? curves.lower : station == high ? curves.upper : nullptr) {
            std::memcpy(curve + adjacent_point, same + source_point, 16);
        }
    }
    if (count == 0) return true;

    auto* const storage = allocate(sizeof(TrackTransition));
    if (!storage) return false;
    auto* const transition = ::new (storage) TrackTransition{};
    transition->count = count + 2;
    transition->current = current;
    transition->neighbor = neighbor;
    transition->points = static_cast<Byte**>(allocate(static_cast<Word>(transition->count) * sizeof(Byte*)));
    transition->normals = static_cast<TrackNormal*>(allocate(static_cast<Word>(transition->count) * sizeof(TrackNormal)));
    if (!transition->points) {
        release_transition(transition);
        return false;
    }

    const auto* const middle = boundary.rows + first;
    const auto channel_layout = [&]() { return read_field<const Byte*>(read_field<const void*>(component, 0), 0x5c); };
    const auto groups = read_field<Count>(channel_layout(), 0x1c);
    bool complete = true;
    for (Count group = 0; group < groups; ++group) {
        const auto* const layout = channel_layout() + 0x24 + group * 0x1c;
        for (Count i = 0; i < read_field<Count>(layout, 4); ++i) {
            const auto index = read_field<Word>(layout, 0xc + 4 * i);
            auto* const channel = static_cast<TrackUV*>(allocate(static_cast<Word>(transition->count) * sizeof(TrackUV)));
            transition->channels[index] = channel;
            if (!channel) {
                complete = false;
                break;
            }
            fill_transition_channel<edge>(channel, curves, index, middle, count, low, high);
        }
    }
    if (!complete) {
        release_transition(transition);
        return false;
    }

    TrackNormal lower[4]{}, upper[4]{};
    transition->points[0] = curves.lower + source_point;
    sample_track_normals(curves.lower, 0x1c, lower);
    copy_track_normal(transition->normals[0], lower[end_normal]);
    for (Count i = 0; i < count; ++i) {
        auto* const curve = middle[i];
        transition->points[i + 1] = curve + adjacent_point;
        sample_track_normals(curve, 0x1c, lower);
        sample_track_normals(curve, 0x20, upper);
        const auto& a = lower[middle_normal];
        const auto& b = upper[middle_normal];
        auto& normal = transition->normals[i + 1];
        binding_store_float(&normal.x, static_cast<long double>(a.x) + b.x);
        binding_store_float(&normal.y, static_cast<long double>(a.y) + b.y);
        binding_store_float(&normal.z, static_cast<long double>(a.z) + b.z);
        normalize_scene_direction_10060510(reinterpret_cast<Byte*>(&normal));
    }
    auto* const end_curve = read_field<Byte*>(component, 4);
    transition->points[count + 1] = end_curve + source_point;
    sample_track_normals(end_curve, 0x20, lower);
    std::memcpy(component + (previous ? 0x30 : 0x34), &transition, sizeof transition);
    copy_track_normal(transition->normals[count + 1], lower[end_normal]);
    return true;
}

bool acquire_bank(void** const& output, Count& attempted, void* source,
                  unsigned array_offset, unsigned count_offset) {
    while (attempted < read_field<Count>(source, count_offset)) {
        auto* const input = read_field<void* const*>(source, array_offset);
        auto* const reader = acquire_dxg_resource_reader_10007060(input[attempted], 1, 0);
        output[attempted++] = reader;
        if (!reader) return false;
    }
    return true;
}

void release_reverse(void** const& readers, Count count) {
    while (count > 0) release_node_100073d0(readers[--count]);
}

void rollback_track(CompiledTrack& track, Count segments, Count resources) {
    track.segment_count = 0;
    track.resource_count = 0;
    release_reverse(track.segments, segments);
    free_if_present(track.segments);
    track.segments = nullptr;
    release_reverse(track.resources, resources);
    release_reverse(track.details, track.detail_count);
    free_if_present(track.resources);
    track.resources = nullptr;
    free_if_present(track.details);
    track.details = nullptr;
    release_node_100073d0(&track);
}

Word associate_dxg_track_10049b70(CompiledTrack& track, const void* source) {
    if (!_memAlloc(&track.associations, read_field<Word>(source, 0x10) * association_size)) return 0;
    track.length = 0;
    for (Count i = 0; i < read_field<Count>(source, 0x10); ++i) {
        using Sample = long double (__thiscall*)(DxgRenderer*, const void*, float, void*);
        auto* const renderer = dxg_active_renderer_100b5aa0;
        const auto* const methods = read_field<const DxgRendererDispatch<136>*>(renderer, 0);
        auto* const row = static_cast<std::uint8_t*>(track.associations) + static_cast<Word>(i) * association_size;
        const auto* const segments = read_field<const void* const*>(source, 0x0c);
        nr2003::core::binding_store_float(&track.length,
            reinterpret_cast<Sample>(methods->slots[0x148 / sizeof(DxgRendererSlot)])(
                renderer, segments[i], track.length, row));
    }
    const auto half = static_cast<long double>(track.length) * 0.5f;
    nr2003::core::binding_store_float(&track.half_length, half);
    nr2003::core::binding_store_float(&track.negative_half_length, -half);
    return 1;
}

Word stitch_dxg_track_neighbors_100406a0(CompiledTrack& track) {
    auto count = track.segment_count;
    for (Count i = 0; i < count; ++i, count = track.segment_count) {
        auto* const segments = track.segments;
        const auto previous = i != 0 ? i - 1 : count - 1;
        const auto next = i + 1 < count ? i + 1 : 0;
        if (stitch_dxg_segments_10040a20(segments[i], nullptr, segments[previous], segments[next]) != 1)
            return 0;
    }
    return 1;
}

Word compile_dxg_track_details_1003fdb0(CompiledTrack& track, const void* source) {
    const auto count = read_field<Count>(source, 0x1c);
    if (count < 1) return 1;
    track.details = static_cast<void**>(allocate(static_cast<Word>(count) * sizeof(void*)));
    if (track.details) {
        bool complete = true;
        for (Count i = 0; i < read_field<Count>(source, 0x1c); ++i) {
            auto* const input = read_field<void* const*>(source, 0x20);
            auto* const detail = build_dxg_descriptor_100496f0(input[i], 1, 0);
            track.details[i] = detail;
            if (detail) continue;
            release_reverse(track.details, i);
            complete = false;
            break;
        }
        if (complete) {
            track.detail_count = read_field<Count>(source, 0x1c);
            return 1;
        }
        _memFree(track.details);
    }
    track.detail_count = 0;
    track.details = nullptr;
    return 0;
}

bool compile_segment_meshes(CompiledTrack& track, const void* source) {
    for (Count i = 0; i < track.segment_count; ++i) {
        auto* const segment = static_cast<std::uint8_t*>(track.segments[i]);
        auto* const row = static_cast<std::uint8_t*>(track.associations) + static_cast<Word>(i) * association_size;
        const auto input = read_field<void* const*>(source, 0x0c);
        std::memcpy(segment + 0x10, &row, sizeof row);
        if (compile_dxg_track_mesh_10044970(segment, nullptr, input[i]) != 1) return false;
    }
    return true;
}
} // namespace

// 10040A20. Match the adjoining rows, then publish one transition per open edge.
Word __fastcall stitch_dxg_segments_10040a20(void* current, void*, void* previous, void* next) {
    TrackBoundary previous_boundary, next_boundary;
    if (!collect_track_boundary(previous, previous_boundary) || !collect_track_boundary(next, next_boundary)) return 0;
    for (Count i = 0; i < read_field<Count>(current, 0x1c); ++i) {
        auto* const component = read_field<Byte* const*>(current, 0x20)[i];
        if (!stitch_track_edge<TrackEdge::previous>(current, previous, component, previous_boundary) ||
            !stitch_track_edge<TrackEdge::next>(current, next, component, next_boundary)) return 0;
    }
    return 1;
}

void* __cdecl build_dxg_descriptor_1003fad0(void* source, std::uint32_t, std::uint32_t) {
    if (read_field<Count>(source, 0x10) <= 0 || read_field<Count>(source, 0x14) < 0)
        return nullptr;
    auto* const storage = allocate(sizeof(CompiledTrack));
    if (!storage) return nullptr;
    auto& track = *static_cast<CompiledTrack*>(construct_dxg_track_1003f9b0(storage));
    track.descriptor_word = read_field<Word>(source, 0x2c);
    if (read_field<std::uint8_t>(source, 0x30)) {
        track.origin[0] = static_cast<float>(read_field<double>(source, 0x31));
        track.origin[1] = static_cast<float>(read_field<double>(source, 0x39));
        track.origin[2] = static_cast<float>(read_field<double>(source, 0x41));
    }

    track.resources = static_cast<void**>(allocate(read_field<Word>(source, 0x14) * 4u));
    if (!track.resources) {
        release_node_100073d0(&track);
        return nullptr;
    }

    Count resources = 0;
    Count segments = 0;
    if (acquire_bank(track.resources, resources, source, 0x18, 0x14)) {
        track.segments = static_cast<void**>(allocate(read_field<Word>(source, 0x10) * 4u));
        if (track.segments && acquire_bank(track.segments, segments, source, 0x0c, 0x10)) {
            track.segment_count = read_field<Count>(source, 0x10);
            track.resource_count = read_field<Count>(source, 0x14);
            if (associate_dxg_track_10049b70(track, source) &&
                compile_segment_meshes(track, source)) {
                stitch_dxg_track_neighbors_100406a0(track);
                if (compile_dxg_track_details_1003fdb0(track, source) &&
                    compile_dxg_track_first_strips_1003fe70(&track, nullptr, read_field<void*>(source, 0x24)) &&
                    compile_dxg_track_second_strips_10040230(&track, nullptr, read_field<void*>(source, 0x28)))
                    return &track;
            }
        }
    }
    rollback_track(track, segments, resources);
    return nullptr;
}

} // namespace nr::graphics
