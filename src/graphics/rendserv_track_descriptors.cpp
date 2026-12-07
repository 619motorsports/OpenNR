#include "../platform/msvc_alias.h"
#include "rendserv_descriptor_registry.h"
#include "rendserv_renderer_state.h"
#include "../core/x87_trig.h"
#include "../runtime/rts_startup.h"

#include <cmath>
#include <cstring>
#include <initializer_list>
#include <new>

namespace nr::graphics {

extern "C" void __fastcall rendserv_control_retain_secondary_10014280(void*);
extern "C" bool __fastcall rendserv_control_release_secondary_10014290(void*);
extern "C" RendservRefCounted* __cdecl rendserv_compile_appearance_100150d0(void*);
extern "C" {
void __cdecl rendserv_init_segment_partition_1001fc90(void*, void*, void* const*, int, void* const*, int);
bool __cdecl rendserv_build_segment_partition_1001fe40(void*);
void __cdecl rendserv_cleanup_segment_partition(void*, bool);
int __cdecl rendserv_segment_partition_patch_count_100208f0(const void*);
const void* __cdecl rendserv_segment_partition_patch_begin_10020900(const void*);
const void* __cdecl rendserv_segment_partition_patch_end_10020910(const void*);
int __cdecl rendserv_segment_partition_wall_count_10020920(const void*);
const void* __cdecl rendserv_segment_partition_wall_begin_10020930(const void*);
const void* __cdecl rendserv_segment_partition_wall_end_10020940(const void*);
void* __cdecl rendserv_init_segment_surface_10020950(void*, void*, void* const*, int, void* const*, int);
int __cdecl rendserv_build_segment_surface_10020bf0(void*);
void __cdecl rendserv_cleanup_segment_surface(void*, bool);
int __cdecl rendserv_segment_surface_count(void*, unsigned);
void* __cdecl rendserv_segment_surface_begin(void*, unsigned);
void* __cdecl rendserv_segment_surface_end(void*, unsigned);
void __cdecl rendserv_destroy_segment_wall_1001fbf0(void*);
void __cdecl rendserv_destroy_segment_pair_1001e780(void*);
int __cdecl rendserv_segment_refine_extent_1001fb40(void*, float, float, float*);
}

namespace {

using Table = const void* const*;
using Word = std::uint32_t;

struct TrackBank {
    RendservRefCounted** entries;
    std::int32_t count;
};

struct CompiledTrack {
    RendservRefCounted ref;
    Table volatile archive;
    Word word_0c;
    TrackBank bank_10, bank_18, bank_20;
    void* allocation_28;
    std::byte untouched_2c[0xc];
};

NR_ASSERT_LAYOUT_32((sizeof(CompiledTrack) == 0x38 && offsetof(CompiledTrack, archive) == 8 &&
              offsetof(CompiledTrack, word_0c) == 0xc && offsetof(CompiledTrack, bank_10) == 0x10 &&
              offsetof(CompiledTrack, bank_18) == 0x18 && offsetof(CompiledTrack, bank_20) == 0x20 &&
              offsetof(CompiledTrack, allocation_28) == 0x28), "");

RendservDescriptorRegistration track_registration_10042cc0;
extern const void* const track_tables_10035348[4];

void release_entries(const TrackBank& bank) {
    if (bank.entries) {
        for (std::int32_t i = 0; i < bank.count; ++i)
            rendserv_ref_release_10005260(bank.entries[i]);
    }
}

void free_entries(const TrackBank& bank) {
    if (bank.entries) ::_memFree(bank.entries);
}

void destroy_track_1001bdf0(CompiledTrack* track) {
    track->ref.table = track_tables_10035348 + 2;
    track->archive = track_tables_10035348;
    release_entries(track->bank_10);
    free_entries(track->bank_10);
    track->bank_10 = {};
    release_entries(track->bank_18);
    release_entries(track->bank_20);
    free_entries(track->bank_18);
    free_entries(track->bank_20);
    track->bank_18 = {};
    track->bank_20 = {};
    ::_memFree(track->allocation_28);
    track->ref.table = rendserv_control_table_10034a00;
}

const char* __fastcall track_name_10023030() { return "CompiledTrack"; }

CompiledTrack* __fastcall delete_track_10023040(CompiledTrack* track, void*, Word flags) {
    destroy_track_1001bdf0(track);
    if (flags & 1u) ::_memFree(track);
    return track;
}

const void* const track_tables_10035348[4]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
    reinterpret_cast<const void*>(track_name_10023030),
    reinterpret_cast<const void*>(delete_track_10023040),
};

RendservRefCounted* __cdecl compile_track_1001bed0(void*) {
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledTrack))) == 0 || !storage) return nullptr;
    auto* const track = ::new (storage) CompiledTrack;
    track->ref.references = 1;
    track->archive = rendserv_control_table_10034a70;
    track->word_0c = 0;
    track->bank_10 = {};
    track->bank_18 = {};
    track->bank_20 = {};
    // The native destructor frees this field even though the factory does not write it.
    track->allocation_28 = nullptr;
    track->ref.table = track_tables_10035348 + 2;
    track->archive = track_tables_10035348;
    return &track->ref;
}

#pragma pack(push, 4)
struct TrackDetailDescriptor {
    std::byte prefix[0xc];
    void* appearance;
    double center_s, center_t;
    double length, width, angle;
    const double* u;
    const double* v;
};
#pragma pack(pop)

struct TrackBounds {
    Word lower[3], upper[3];
    std::uint8_t valid;
};

struct TrackPoint {
    float x, y, z;
};

struct TrackVertex {
    TrackPoint point;
    std::byte untouched_0c[4];
    float u, v;
};

struct CompiledTrackDetail {
    RendservRefCounted ref;
    Table volatile archive;
    TrackBounds bounds;
    RendservRefCounted* texture;
    TrackVertex* vertices;
    Word count;
};

NR_ASSERT_LAYOUT_32((sizeof(TrackDetailDescriptor) == 0x40 && offsetof(TrackDetailDescriptor, appearance) == 0xc &&
              offsetof(TrackDetailDescriptor, center_s) == 0x10 && offsetof(TrackDetailDescriptor, length) == 0x20 &&
              offsetof(TrackDetailDescriptor, angle) == 0x30 && offsetof(TrackDetailDescriptor, u) == 0x38), "");
NR_ASSERT_LAYOUT_32((sizeof(TrackPoint) == 0xc && sizeof(TrackVertex) == 0x18 &&
              offsetof(TrackVertex, u) == 0x10 && offsetof(TrackVertex, v) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledTrackDetail) == 0x34 && offsetof(CompiledTrackDetail, archive) == 8 &&
              offsetof(CompiledTrackDetail, bounds) == 0xc && offsetof(TrackBounds, valid) == 0x18 &&
              offsetof(CompiledTrackDetail, texture) == 0x28 && offsetof(CompiledTrackDetail, vertices) == 0x2c &&
              offsetof(CompiledTrackDetail, count) == 0x30), "");

RendservDescriptorRegistration detail_registration_10042cd0;
extern const void* const detail_tables_100353dc[4];

const char* __fastcall detail_name_100231a0() { return "CompiledTSD"; }

CompiledTrackDetail* __fastcall delete_detail_100231b0(CompiledTrackDetail* detail, void*, Word flags) {
    detail->ref.table = detail_tables_100353dc + 2;
    detail->archive = detail_tables_100353dc;
    if (detail->texture) rendserv_ref_release_10005260(detail->texture);
    if (detail->vertices) ::_memFree(detail->vertices);
    detail->texture = nullptr;
    detail->vertices = nullptr;
    detail->count = 0;
    detail->ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(detail);
    return detail;
}

const void* const detail_tables_100353dc[4]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
    reinterpret_cast<const void*>(detail_name_100231a0),
    reinterpret_cast<const void*>(delete_detail_100231b0),
};

std::uint16_t compare_bounds(const Word& a, const Word& b) {
    float fa, fb;
    std::memcpy(&fa, &a, sizeof(fa));
    std::memcpy(&fb, &b, sizeof(fb));
    if (fa > fb) return 0x0000u;
    if (fa < fb) return 0x0100u;
    if (fa == fb) return 0x4000u;
    return 0x4500u;
}

void include_point_10013510(TrackBounds& bounds, const TrackPoint& point) {
    const Word words[]{__builtin_bit_cast(Word, point.x), __builtin_bit_cast(Word, point.y),
                       __builtin_bit_cast(Word, point.z)};
    if (!bounds.valid) {
        bounds.valid = 1;
        for (unsigned i = 0; i != 3; ++i) bounds.lower[i] = bounds.upper[i] = words[i];
        return;
    }
    for (unsigned i = 0; i != 3; ++i) {
        if ((compare_bounds(words[i], bounds.upper[i]) & 0x4100) == 0) bounds.upper[i] = words[i];
        if ((compare_bounds(words[i], bounds.lower[i]) & 0x0500) == 0x0100) bounds.lower[i] = words[i];
    }
}

void project_quad(TrackBounds& bounds, const TrackDetailDescriptor& input, TrackPoint (&corners)[4]) {
    // These cdecl callbacks are direct renderer fields, not virtual table entries.
    using GetCenter = Word (__cdecl*)(Word*, Word*, Word*, Word*, Word*, Word*, Word*, Word*,
                                      Word*, Word*, Word*, float, float, Word);
    using ProjectPoint = void (__cdecl*)(Word*, const TrackPoint*);
    Word x_bits, y_bits, z_bits, ignored;
    const auto center = reinterpret_cast<GetCenter>(
        reinterpret_cast<std::uintptr_t>(rendserv_active_renderer_10042244->value_defaults));
    center(&x_bits, &y_bits, &z_bits, &ignored, &ignored, &ignored, &ignored, &ignored,
           &ignored, &ignored, &ignored, static_cast<float>(input.center_s), static_cast<float>(input.center_t), 0);
    const auto center_x = __builtin_bit_cast(float, x_bits);
    const auto center_y = __builtin_bit_cast(float, y_bits);
    const auto center_z = __builtin_bit_cast(float, z_bits);
    const float min_x = static_cast<float>(static_cast<long double>(input.width) * -0.5L);
    const float min_y = static_cast<float>(static_cast<long double>(input.length) * -0.5L);
    const float max_x = static_cast<float>(static_cast<long double>(input.width) * 0.5L);
    const float max_y = static_cast<float>(static_cast<long double>(input.length) * 0.5L);
    const auto cosine = nr2003::core::binding_cos(input.angle);
    const auto sine = nr2003::core::binding_sin(input.angle);

    for (unsigned i = 0; i != 4; ++i) {
        const auto x = i == 0 || i == 3 ? min_x : max_x;
        const auto y = i < 2 ? min_y : max_y;
        const auto rotated_y = sine * x + cosine * y;
        auto& point = corners[i];
        point.x = static_cast<float>((cosine * x - sine * y) + center_x);
        point.y = static_cast<float>(rotated_y + center_y);
        point.z = center_z;
    }

    Word projection[0x58 / sizeof(Word)];
    for (auto& point : corners) {
        const auto project = reinterpret_cast<ProjectPoint>(
            reinterpret_cast<std::uintptr_t>(rendserv_active_renderer_10042244->state_defaults));
        project(projection, &point);
        point.z = __builtin_bit_cast(float, projection[8]);
        include_point_10013510(bounds, point);
    }
}

RendservRefCounted* compile_detail_texture(void* appearance_descriptor) {
    auto* const appearance = rendserv_compile_appearance_100150d0(appearance_descriptor);
    if (!appearance) return nullptr;

    constexpr auto view_offset = 0x34;
    auto* const view = reinterpret_cast<std::byte*>(appearance) + view_offset;
    const auto table = *reinterpret_cast<Table volatile*>(view);
    using GetTexture = Word (__thiscall*)(void*, void**);
    void* texture;
    reinterpret_cast<GetTexture>(const_cast<void*>(table[1]))(view, &texture);
    rendserv_ref_release_10005260(appearance);
    if (!texture) return nullptr;
    return reinterpret_cast<RendservRefCounted*>(static_cast<std::byte*>(texture) - view_offset);
}

RendservRefCounted* __cdecl compile_track_detail_10021f30(void* descriptor) {
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledTrackDetail))) == 0 || !storage) return nullptr;
    auto* const detail = ::new (storage) CompiledTrackDetail;
    detail->ref.references = 1;
    detail->archive = rendserv_control_table_10034a70;
    for (auto& value : detail->bounds.lower) value = 0;
    for (auto& value : detail->bounds.upper) value = 0;
    detail->bounds.valid = 0;
    detail->texture = nullptr;
    detail->vertices = nullptr;
    detail->count = 0;
    detail->ref.table = detail_tables_100353dc + 2;
    detail->archive = detail_tables_100353dc;

    const auto& input = *static_cast<const TrackDetailDescriptor*>(descriptor);
    if (input.appearance && input.u && input.v) {
        TrackPoint corners[4];
        project_quad(detail->bounds, input, corners);
        if (static_cast<int>(::_memAlloc(&storage, 4 * sizeof(TrackVertex))) != 0 && storage) {
            detail->vertices = static_cast<TrackVertex*>(storage);
            constexpr unsigned output_slot[]{0, 1, 3, 2};
            for (unsigned i = 0; i != 4; ++i)
                (::new (detail->vertices + output_slot[i]) TrackVertex)->point = corners[i];
            detail->count = 4;
            for (unsigned i = 0; i != 4; ++i) {
                auto& vertex = detail->vertices[output_slot[i]];
                vertex.u = static_cast<float>(input.u[i]);
                vertex.v = static_cast<float>(input.v[i]);
            }
            detail->texture = compile_detail_texture(input.appearance);
            if (detail->texture) return &detail->ref;
        }
    }
    rendserv_ref_release_10005260(&detail->ref);
    return nullptr;
}

struct SegmentBank {
    int count;
    void** entries;
};

struct CompiledSegment {
    RendservRefCounted root;
    Table volatile archive, extra;
    SegmentBank bank[6];
    TrackBounds bounds;
    int light_count, light_capacity, light_growth;
    void* lights;
    float radius, error_scale;
    Word word_74;
    int subdivisions;
    Word word_7c;
    std::byte unused_80[4];
    float center[3];
    std::byte unused_90[4];
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledSegment) == 0x94 && offsetof(CompiledSegment, bank) == 0x10 &&
              offsetof(CompiledSegment, bounds) == 0x40 && offsetof(CompiledSegment, lights) == 0x68 &&
              offsetof(CompiledSegment, subdivisions) == 0x78 && offsetof(CompiledSegment, center) == 0x84), "");

RendservDescriptorRegistration segment_registration_10042cac;
extern const void* const segment_tables_10035360[6];

template<class T>
T segment_field(const void* record, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(record) + offset, sizeof value);
    return value;
}

void set_segment_tables(CompiledSegment& segment) {
    segment.extra = segment_tables_10035360;
    segment.archive = segment_tables_10035360 + 2;
    segment.root.table = segment_tables_10035360 + 4;
}

void release_segment_bank(SegmentBank& bank, void (__cdecl* destroy)(void*)) {
    if (!bank.entries) return;
    for (int i = 0; i < bank.count; ++i) {
        if (auto* const entry = bank.entries[i]) {
            if (destroy) destroy(entry);
            ::_memFree(entry);
        }
    }
    ::_memFree(bank.entries);
    bank.entries = nullptr;
}

CompiledSegment* __fastcall delete_segment_100230f0(CompiledSegment* segment, void*, Word flags) {
    set_segment_tables(*segment);
    for (unsigned i = 1; i <= 3; ++i) release_segment_bank(segment->bank[i], rendserv_destroy_segment_wall_1001fbf0);
    for (unsigned i = 4; i <= 5; ++i) release_segment_bank(segment->bank[i], rendserv_destroy_segment_pair_1001e780);
    release_segment_bank(segment->bank[0], nullptr);
    if (segment->lights) {
        ::_memFree(segment->lights);
        segment->lights = nullptr;
        segment->light_count = 0;
        segment->light_capacity = 0;
    }
    segment->root.table = rendserv_control_table_10034a00;
    if (flags & 1) ::_memFree(segment);
    return segment;
}

void __fastcall retain_segment_extra_10023f10(void* view) {
    rendserv_control_retain_secondary_10014280(static_cast<std::byte*>(view) - 4);
}
bool __fastcall release_segment_extra_10023f20(void* view) {
    return rendserv_control_release_secondary_10014290(static_cast<std::byte*>(view) - 4);
}
const char* __fastcall segment_name_100230e0() { return "CompiledSegment"; }
const void* const segment_tables_10035360[]{
    reinterpret_cast<const void*>(retain_segment_extra_10023f10),
    reinterpret_cast<const void*>(release_segment_extra_10023f20),
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
    reinterpret_cast<const void*>(segment_name_100230e0),
    reinterpret_cast<const void*>(delete_segment_100230f0),
};

int truncate_slot(long double value) {
    if (value >= 0x1p63L || value < -0x1p63L || value != value) return 0;
    return static_cast<int>(static_cast<std::int64_t>(value));
}

void normalize_profile_1001e7b0(const void* profile) {
    if (!profile || !segment_field<double*>(profile, 0x10)) return;
    for (unsigned offset : {0x10u, 0x14u}) {
        auto* const coordinates = segment_field<double*>(profile, offset);
        if (!coordinates) continue;
        const auto integral = truncate_slot(coordinates[0]);
        if (integral > 2 || integral < -2)
            for (int i = 3; i >= 0; --i) coordinates[i] = static_cast<long double>(coordinates[i]) - integral;
    }
}

void normalize_segment(const void* const* partitions, int partition_count,
                       const void* const* surfaces, int surface_count) {
    for (int i = 0; i < partition_count; ++i) normalize_profile_1001e7b0(segment_field<void*>(partitions[i], 0x21));
    for (int i = 0; i < surface_count; ++i) {
        const auto count = segment_field<int>(surfaces[i], 0x59);
        auto* section = segment_field<const std::byte*>(surfaces[i], 0x5d);
        for (int n = 0; n < count; ++n, section += 0x53a)
            for (unsigned lane = 0; lane < 5; ++lane)
                normalize_profile_1001e7b0(segment_field<void*>(section, 0x14 + 4 * lane));
    }
}

void copy_segment_bank(SegmentBank& bank, const void* node, const void* end) {
    for (; node != end; node = segment_field<const void*>(node, 4))
        bank.entries[bank.count++] = segment_field<void*>(node, 8);
}

bool reserve_segment_banks(CompiledSegment& segment, void* partition, void* surface) {
    const auto patch_count = rendserv_segment_partition_patch_count_100208f0(partition);
    const auto surface_patch_count = rendserv_segment_surface_count(surface, 0);
    if (surface_patch_count < 0 || patch_count < 0 || patch_count > 0x3fffffff - surface_patch_count) return false;
    const int sizes[]{patch_count + surface_patch_count, rendserv_segment_partition_wall_count_10020920(partition),
        rendserv_segment_surface_count(surface, 1), rendserv_segment_surface_count(surface, 2),
        rendserv_segment_surface_count(surface, 3), rendserv_segment_surface_count(surface, 4)};
    for (unsigned i = 0; i < 6; ++i) {
        if (sizes[i] < 0 || sizes[i] > 0x3fffffff) return false;
        void* allocation = nullptr;
        if (!::_memAlloc(&allocation, static_cast<Word>(sizes[i]) * sizeof(void*)) || !allocation) return false;
        segment.bank[i].entries = static_cast<void**>(allocation);
    }
    copy_segment_bank(segment.bank[0], rendserv_segment_partition_patch_begin_10020900(partition),
                      rendserv_segment_partition_patch_end_10020910(partition));
    copy_segment_bank(segment.bank[1], rendserv_segment_partition_wall_begin_10020930(partition),
                      rendserv_segment_partition_wall_end_10020940(partition));
    for (unsigned i = 0; i < 5; ++i)
        copy_segment_bank(segment.bank[i ? i + 1 : 0], rendserv_segment_surface_begin(surface, i),
                          rendserv_segment_surface_end(surface, i));
    return true;
}

float segment_float(long double value) {
    float result;
    nr2003::core::binding_store_float(&result, value);
    return result;
}

long double segment_sqrt(long double value) {
    return __builtin_sqrtl(value);
}

void measure_segment_1001eeb0(CompiledSegment& segment, const void* input, void* const* boundaries, int count) {
    using nr2003::core::binding_atan;
    using nr2003::core::binding_sin;
    using nr2003::core::binding_cos;
    constexpr double pi = 3.141592653587892, circle = 6.283185307175784;

    const auto& patches = segment.bank[0];
    for (int p = 0; p < patches.count; ++p) {
        for (unsigned j = 0; j < 4; ++j) {
            const auto offset = 0x158 + j * 0x10;
            const auto position = segment_field<TrackPoint>(patches.entries[p], offset);
            const auto inverse_w = 1.0L / segment_field<float>(patches.entries[p], offset + 0xc);
            include_point_10013510(segment.bounds, {segment_float(position.x * inverse_w),
                                                    segment_float(position.y * inverse_w),
                                                    segment_float(position.z * inverse_w)});
        }
    }
    long double squared_radius = 0;
    for (unsigned i = 0; i < 3; ++i) {
        const auto lower = __builtin_bit_cast(float, segment.bounds.lower[i]);
        const auto upper = __builtin_bit_cast(float, segment.bounds.upper[i]);
        segment.center[i] = segment_float((static_cast<long double>(lower) + upper) * 0.5L);
        const auto distance = static_cast<long double>(segment.center[i]) - lower;
        squared_radius += distance * distance;
    }
    segment.radius = segment_float(segment_sqrt(squared_radius));

    const auto dx = static_cast<long double>(segment_field<double>(input, 0x10)) - segment_field<double>(input, 0x28);
    const auto dy = static_cast<long double>(segment_field<double>(input, 0x18)) - segment_field<double>(input, 0x30);
    float length = segment_float(segment_sqrt(dy * dy + dx * dx));
    float max_error = 0.0f;
    for (int i = 0; i < count; ++i) {
        const auto* const boundary = boundaries[i];
        const auto slope = binding_atan(static_cast<long double>(segment_field<double>(boundary, 0x25)) -
                                        segment_field<double>(boundary, 0x15), length);
        auto sweep = __builtin_fabsl((segment_field<float>(boundary, 0x1d) - slope) -
                                     (segment_field<float>(boundary, 0x2d) - slope));
        if (sweep > pi) sweep = circle - sweep;
        const auto sine = __builtin_fabsl(binding_sin(0.5L * sweep));
        if (sine > 0.0001) {
            const auto radius = static_cast<long double>(length) / (sine + sine);
            const auto error = radius - binding_cos(0.5L * sweep) * radius;
            if (error > max_error) max_error = segment_float(error);
        }
    }
    int refinement = 0;
    for (int p = 0; p < patches.count; ++p) {
        const auto needed = rendserv_segment_refine_extent_1001fb40(patches.entries[p], 0.1f, 0.0125f, &max_error);
        if (needed > refinement) refinement = needed;
    }
    max_error = segment_float(static_cast<long double>(max_error) * 2.0L);
    const auto extent_steps = (refinement - 1) * 2 + 1;
    const auto angle = __builtin_fabsl(static_cast<long double>(segment_field<double>(input, 0x20)) -
                                      segment_field<double>(input, 0x38));
    float sweep = segment_float(angle);
    if (angle > pi) sweep = segment_float(circle - static_cast<long double>(sweep));
    const auto sine = segment_float(__builtin_fabsl(binding_sin(static_cast<long double>(sweep) * 0.5L)));
    int bend_steps = 1;
    long double bend_error = 0.0L;
    if (sine > 0.0001) {
        const auto radius = static_cast<long double>(length) / (2.0L * sine);
        const auto rounded_radius = segment_float(radius);
        length = segment_float(radius * sweep);
        bend_error = static_cast<long double>(rounded_radius) -
                     binding_cos(static_cast<long double>(sweep) * 0.5L) * rounded_radius;
        for (int divisor = 2; bend_error > static_cast<long double>(0.1f) && divisor < 0x80; divisor += 2) {
            ++bend_steps;
            bend_error = static_cast<long double>(rounded_radius) -
                         binding_cos(static_cast<long double>(sweep) / divisor) * rounded_radius;
        }
        if (bend_steps == 64) bend_error = 0.0L;
    }
    const auto steps = extent_steps > bend_steps ? extent_steps : bend_steps;
    const auto length_steps = truncate_slot(length);
    const auto limited = steps < length_steps ? steps : length_steps;
    segment.subdivisions = limited < 1 ? 1 : limited > 62 ? 62 : limited;
    const auto error = (bend_error > max_error ? bend_error : max_error) / static_cast<long double>(0.015f);
    const auto scaled_error = error > 2.0L ? segment_float(error) : 2.0f;
    segment.word_74 = 0;
    segment.error_scale = segment_float(1.0L / segment_sqrt(scaled_error));
}

bool build_segment_1001e870(CompiledSegment& segment, void* input) {
    auto* const boundaries = segment_field<void* const*>(input, 0x4e);
    auto* const partitions = segment_field<void* const*>(input, 0x52);
    auto* const surfaces = segment_field<void* const*>(input, 0x56);
    const auto boundary_count = segment_field<int>(input, 0x42);
    const auto partition_count = segment_field<int>(input, 0x46);
    const auto surface_count = segment_field<int>(input, 0x4a);
    normalize_segment(partitions, partition_count, surfaces, surface_count);
    alignas(4) std::byte partition[0x44];
    rendserv_init_segment_partition_1001fc90(partition, input, boundaries, boundary_count, partitions, partition_count);
    if (!rendserv_build_segment_partition_1001fe40(partition)) {
        rendserv_cleanup_segment_partition(partition, true);
        return false;
    }
    alignas(4) std::byte surface[0x80];
    const bool built = rendserv_init_segment_surface_10020950(surface, input, boundaries, boundary_count, surfaces,
                                                            surface_count) &&
                       rendserv_build_segment_surface_10020bf0(surface) &&
                       reserve_segment_banks(segment, partition, surface);
    if (built) measure_segment_1001eeb0(segment, input, boundaries, boundary_count);
    rendserv_cleanup_segment_surface(surface, !built);
    rendserv_cleanup_segment_partition(partition, !built);
    return built;
}

RendservRefCounted* __cdecl compile_segment_1001f7a0(void* input) {
    void* storage = nullptr;
    if (!::_memAlloc(&storage, sizeof(CompiledSegment)) || !storage) return nullptr;
    auto& segment = *::new (storage) CompiledSegment;
    segment.root.references = 1;
    for (auto& bank : segment.bank) bank = {};
    for (auto& end : segment.bounds.lower) end = 0;
    for (auto& end : segment.bounds.upper) end = 0;
    segment.bounds.valid = 0;
    segment.light_count = 0;
    segment.light_capacity = segment.light_growth = 4;
    segment.lights = nullptr;
    if (!::_memAlloc(&segment.lights, 0x10)) segment.lights = nullptr;
    segment.word_7c = 1;
    set_segment_tables(segment);
    if (build_segment_1001e870(segment, input)) return &segment.root;
    rendserv_control_release_secondary_10014290(const_cast<Table*>(&segment.archive));
    return nullptr;
}

} // namespace

extern "C" void __cdecl rendserv_register_track_descriptor_1001bcf0() {
    rendserv_register_descriptor(&track_registration_10042cc0, "TrackDescriptor", compile_track_1001bed0);
}

extern "C" void __cdecl rendserv_register_segment_descriptor_1001bd30() {
    rendserv_register_descriptor(&segment_registration_10042cac, "SegmentDescriptor", compile_segment_1001f7a0);
}

extern "C" void __cdecl rendserv_register_track_detail_descriptor_1001bd70() {
    rendserv_register_descriptor(&detail_registration_10042cd0, "TrackDetailDescriptor", compile_track_detail_10021f30);
}

} // namespace nr::graphics
