#include "../platform/msvc_alias.h"
#include "ogl_track_overlay_builder.h"

#include "ogl_depth_atlas.h"
#include "ogl_resource_constructor.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_texture_residency.h"
#include "ogl_track_section_builder.h"
#include "../core/x87_trig.h"

#include <cstring>
#include <utility>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {

using Builder = OglTrackOverlayBuilder;
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;
using nr2003::core::binding_atan;
using nr2003::core::binding_cos;
using nr2003::core::binding_sin;
using nr2003::core::binding_sincos;
using nr2003::core::binding_tan;

constexpr int piece_size = 0x53a;
constexpr int samples = 0x04;
constexpr int low_components = 0x14;
constexpr int high_components = 0x24;
constexpr int low_edges = 0x34;
constexpr int high_edges = 0x44;
constexpr int left = 0;
constexpr int center = 1;
constexpr int right = 2;
constexpr int done = 5;

Byte* at(void* p, int offset) { return static_cast<Byte*>(p) + offset; }

template<class T> T get(const void* p, int offset) { return ogl_module_field<T>(p, offset); }
template<class T> void put(void* p, int offset, T value) { ogl_module_store(p, offset, value); }

void* ptr(const void* p, int offset) { return get<void*>(p, offset); }
float real(const void* p, int offset) { return get<float>(p, offset); }
double wide(const void* p, int offset) { return get<double>(p, offset); }
int word(const void* p, int offset) { return get<Int>(p, offset); }

void* allocate(Word size) {
    void* storage;
    return ogl_mem_allocate_10057d0e(&storage, size) != 0 ? storage : nullptr;
}

void release_allocation(void* p) { ogl_mem_free_10057d08(p); }

volatile Byte edge_list_guard_1018edd1;
Byte edge_list_allocator_1018ede0[12];

void initialize_list(void* list, volatile Byte& guard, void* allocator) {
    const Byte flags = guard;
    put(list, 0, list);
    put(list, 4, list);
    put(list, 8, 0);
    if ((flags & 1) == 0) {
        guard = flags | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    put(list, 12, allocator);
}

void* insert(void* list, void* position, void* value) {
    void* result;
    insert_ogl_resource_list_10042fc0(list, nullptr, &result, &position, &value);
    return result;
}

void* erase(void* list, void* node) {
    const int count = word(list, 8);
    if (node == list || !count) return node;
    auto* const successor = ptr(node, 4);
    auto* const predecessor = ptr(node, 0);
    put(predecessor, 4, successor);
    put(successor, 0, predecessor);
    put<void*>(node, 4, nullptr);
    put<void*>(node, 0, nullptr);
    release_allocation(node);
    put(list, 8, count - 1);
    return successor;
}

using DescriptorGetter = void* (__fastcall*)(void*);

void* descriptor_value(void* tree_node, int slot) {
    auto* descriptor = ptr(tree_node, 0x18);
    return get<DescriptorGetter>(ptr(descriptor, 0), slot)(descriptor);
}

void* current_overlay(Builder* builder) { return descriptor_value(ptr(builder, 0x70), 0x20); }

void* step_tree(void* node, bool forward) {
    const int child_offset = forward ? 0xc : 8;
    if (auto* child = ptr(node, child_offset)) {
        return forward ? leftmost_ogl_node_10011cc0(child) : rightmost_ogl_atlas_node_10055270(child);
    }
    auto* parent = ptr(node, 4);
    while (node == ptr(parent, child_offset)) {
        node = parent;
        parent = ptr(node, 4);
    }
    return parent;
}

// 100415A0 skips non-overlay descriptors in ascending station order.
bool next_overlay(Builder* builder) {
    auto* const end = at(builder, 0x60);
    auto* node = ptr(builder, 0x70);
    if (node != end) {
        node = step_tree(node, true);
        put(builder, 0x70, node);
    }
    while (node != end && descriptor_value(node, 0x18)) {
        node = step_tree(node, true);
        put(builder, 0x70, node);
    }
    return node != end;
}

// 100416D0 / 10041630 search each side independently, then fall back to the opposite side.
void* neighboring_section(Builder* builder, bool forward) {
    auto* const end = at(builder, 0x60);
    auto* const start = ptr(builder, 0x70);
    auto* node = start;
    for (; node != end; node = step_tree(node, forward))
        if (descriptor_value(node, 0x18)) return node;
    for (node = start; node != end; node = step_tree(node, !forward))
        if (descriptor_value(node, 0x18)) return node;
    return end;
}

Byte* pieces(void* overlay) { return get<Byte*>(overlay, 0x5d); }
Byte* current_piece(Builder* builder, void* overlay) {
    return pieces(overlay) + word(builder, 0x54) * piece_size;
}
int profile_count(const void* profile) { return profile ? word(profile, 4) : 0; }

// 10041770 advances a saved lane and the signed sample index, including the -1 boundary sample.
int advance_lane(Builder* builder, void* index) {
    auto* overlay = current_overlay(builder);
    auto* piece = current_piece(builder, overlay);
    switch (word(builder, 0x7c)) {
    case done:
        if (ptr(piece, 0)) { put(index, 0, -1); return left; }
        [[fallthrough]];
    case left:
        if (const int count = profile_count(ptr(overlay, 0x4d)); count && word(index, 0) < count - 1) {
            put(index, 0, word(index, 0) + 1);
            return left;
        }
        if (ptr(piece, 4)) { put(index, 0, 0); return center; }
        [[fallthrough]];
    case center:
        if (ptr(piece, 8)) {
            if (const int count = profile_count(ptr(overlay, 0x4d))) put(index, 0, count - 1);
            return right;
        }
        [[fallthrough]];
    case right:
        if (profile_count(ptr(overlay, 0x4d)) && word(index, 0) >= -1) {
            put(index, 0, word(index, 0) - 1);
            return right;
        }
        [[fallthrough]];
    default:
        return done;
    }
}

struct ProfilePoint { float x; float y; float length; };
NR_ASSERT_LAYOUT_32((sizeof(ProfilePoint) == 12), "");

// 1003F4F0, dispatched by the native two-entry table at 100670B8.
void __fastcall write_profile_mix(void* receiver, void*, void* sample, int, int) {
    auto* builder = get<Builder*>(receiver, 4);
    if (!builder) return;
    auto* overlay = current_overlay(builder);
    if (!overlay) return;
    const int index = word(builder, 0x8c);
    if (index >= word(ptr(overlay, 0x4d), 4)) return;
    if (index >= 0) {
        const float first = get<float*>(builder, 0x84)[index];
        put(sample, 0xc, get<float*>(builder, 0x88)[index] - first);
        put(sample, 8, first);
    } else {
        const float first = real(builder, 0x90);
        put(sample, 8, first);
        put(sample, 0xc, real(builder, 0x94) - first);
    }
}

void* const overlay_profile_table_100670b8[] = {
    reinterpret_cast<void*>(&write_profile_mix),
    reinterpret_cast<void*>(&add_reference_ogl_archive_10023040),
};

// 1003F570 updates all present control rows, in sample order.
void set_profile_controls(void* control, bool reverse, float first, float second) {
    float values[] = {1.0f, 1.0f, second, first};
    if (reverse) {
        values[0] = first; values[1] = second; values[2] = 1.0f; values[3] = 1.0f;
    }
    double* rows[] = {get<double*>(control, 8), get<double*>(control, 0x18),
        get<double*>(control, 0x28), get<double*>(control, 0x38),
        get<double*>(control, 0x48), get<double*>(control, 0x58)};
    for (int i = 0; i != 4; ++i)
        for (auto* row : rows) if (row) put(row, i * 8, static_cast<double>(values[i]));
}

// 1003F690 samples the cubic profile and constructs its two length-normalized blends.
void prepare_profile(Builder* builder, void* overlay) {
    auto* profile = ptr(overlay, 0x4d);
    const int count = profile_count(profile);
    if (count <= 0) return;
    const Word size = static_cast<Word>(count);
    if (auto* old = ptr(builder, 0x80)) release_allocation(old);
    auto* points = static_cast<ProfilePoint*>(allocate(size * sizeof(ProfilePoint)));
    put(builder, 0x80, points);
    if (auto* old = ptr(builder, 0x84)) release_allocation(old);
    auto* first = static_cast<float*>(allocate(size * sizeof(float)));
    put(builder, 0x84, first);
    if (auto* old = ptr(builder, 0x88)) release_allocation(old);
    auto* second = static_cast<float*>(allocate(size * sizeof(float)));
    put(builder, 0x88, second);
    if (!points) return;

    float maximum = 0.0f;
    for (int i = 0; i != count; ++i) {
        const float phase = static_cast<float>(static_cast<long double>(i + 1) / static_cast<float>(count));
        const long double t = phase;
        const long double s = 1.0L - t;
        const float b0 = static_cast<float>(s * s * s);
        const long double b1 = s * s * t * 3.0L;
        const long double b2 = s * t * t * 3.0L;
        const long double b3 = t * t * t;
        points[i].x = static_cast<float>(-(b3 * real(profile, 0x14) + b2 * real(profile, 0x10) +
            b1 * real(profile, 0xc) + static_cast<long double>(b0) * real(profile, 8)));
        points[i].y = static_cast<float>(b3 * real(profile, 0x24) + b2 * real(profile, 0x20) +
            b1 * real(profile, 0x1c) + static_cast<long double>(b0) * real(profile, 0x18));
        if (maximum < points[i].y) maximum = points[i].y;
    }
    float height = maximum;
    if (const float requested = real(profile, 0); requested > 0.0f) {
        height = requested;
        if (maximum > 0.0f) {
            const float scale = requested / maximum;
            for (int i = 0; i < count; ++i) {
                points[i].x *= scale;
                points[i].y *= scale;
            }
        }
    }
    const long double left_remainder = static_cast<long double>(wide(overlay, 0x15)) - height;
    const long double right_remainder = static_cast<long double>(wide(overlay, 0x1d)) - height;
    const double first_length = left_remainder < 0 ? 0.0 : static_cast<double>(left_remainder);
    const double second_length = right_remainder < 0 ? 0.0 : static_cast<double>(right_remainder);
    put(overlay, 0x15, first_length);
    put(overlay, 0x1d, second_length);
    long double x = points[0].x;
    long double y = points[0].y;
    points[0].length = static_cast<float>(__builtin_sqrtl(x * x + y * y));
    for (int i = 1; i < count; ++i) {
        x = static_cast<long double>(points[i].x) - points[i - 1].x;
        y = static_cast<long double>(points[i].y) - points[i - 1].y;
        points[i].length = static_cast<float>(__builtin_sqrtl(x * x + y * y) + points[i - 1].length);
    }
    const long double total = points[count - 1].length;
    if (first) {
        const double length = static_cast<double>(total + first_length);
        for (int i = 0; i != count; ++i)
            first[i] = static_cast<float>(1.0L - (static_cast<long double>(points[i].length) + first_length) / length);
    }
    if (second) {
        const double length = static_cast<double>(total + second_length);
        for (int i = 0; i != count; ++i)
            second[i] = static_cast<float>(1.0L - (static_cast<long double>(points[i].length) + second_length) / length);
    }
    if (!first || !second) return;
    const float first_mix = static_cast<float>(1.0L - first_length / (total + first_length));
    const float second_mix = static_cast<float>(1.0L - second_length / (total + second_length));
    put(builder, 0x90, first_mix);
    put(builder, 0x94, second_mix);
    for (int i = 0; i < word(overlay, 0x59); ++i) {
        if (auto* side = ptr(pieces(overlay) + i * piece_size, 0x14))
            set_profile_controls(at(side, 0xc), false, first_mix, second_mix);
        if (auto* side = ptr(pieces(overlay) + i * piece_size, 0x1c))
            set_profile_controls(at(side, 0xc), true, first_mix, second_mix);
    }
}

struct CurveRequest {
    void* storage;
    void* archive;
    void* context;
    void* controls[2];
    void* sections[2];
    void* mix;
    double station[2];
    double offset[2];
    double first, last;
    int sides[2];
    Byte kind;
    bool simple;
    bool clipped;
};

struct CurveTable { void* slots[13]; };
struct ClippedCurveTable { CurveTable curve; void* scalar_delete; };
NR_ASSERT_LAYOUT_32((offsetof(ClippedCurveTable, scalar_delete) == 0x34), "");

extern const CurveTable sample_simple_table_10066fd4;
extern const CurveTable sample_banked_table_10067008;
extern const ClippedCurveTable clipped_banked_table_1006703c;
extern const ClippedCurveTable clipped_simple_table_10067074;

struct XY { float x, y; };
struct XYZ { float x, y, z; };
struct HeightProfile { double station, height, slope; };

struct ControlValues { float start, delta; };

// 1003B700 also supports non-endpoint phases used by the first builder.
ControlValues reduce_control(double first, double last, const void* row) {
    if (!row) return {0.0f, 0.0f};
    const long double a = static_cast<long double>(first) * wide(row, 24) +
        (1.0L - first) * wide(row, 0);
    const long double b = static_cast<long double>(last) * wide(row, 16) +
        (1.0L - last) * wide(row, 8);
    return {static_cast<float>(a), static_cast<float>(b - a)};
}

void write_point(void* curve, int offset, XY xy, double z) {
    put(curve, offset, xy.x);
    put(curve, offset + 4, xy.y);
    put(curve, offset + 8, static_cast<float>(z));
    put(curve, offset + 12, 1.0f);
}

long double length_xy(long double x, long double y) { return __builtin_sqrtl(y * y + x * x); }

// 1003AFD0 stores the planar sweep and vertical Hermite terms, plus its bounds control points.
void position_curve(void* curve, const void* archive, const HeightProfile& first,
                    const HeightProfile& last, Byte straight) {
    const double first_angle = wide(archive, 0x20);
    const double last_angle = wide(archive, 0x38);
    const float ca = static_cast<float>(binding_cos(first_angle));
    const float sa = static_cast<float>(binding_sin(first_angle));
    const long double cb_ext = binding_cos(last_angle);
    const float cb = static_cast<float>(cb_ext);
    const float sb = static_cast<float>(binding_sin(last_angle));
    const XY a{static_cast<float>(wide(archive, 0x10)), static_cast<float>(wide(archive, 0x18))};
    const XY b{static_cast<float>(wide(archive, 0x28)), static_cast<float>(wide(archive, 0x30))};
    const XY a0{static_cast<float>(a.x - sa * static_cast<long double>(first.station)),
                static_cast<float>(a.y + ca * static_cast<long double>(first.station))};
    const XY b1{static_cast<float>(b.x - sb * static_cast<long double>(last.station)),
                static_cast<float>(b.y + cb_ext * last.station)};
    for (int offset = 0x40; offset < 0x50; offset += 4) put(curve, offset, 0.0f);
    put(curve, 0x50, 1.0f);
    put(curve, 0x14, a0.x);
    put(curve, 0x28, a0.y);
    write_point(curve, 0x1e8, a0, first.height);
    long double first_slope;
    long double end_scale;
    if (!word(archive, 0xc) || straight) {
        for (int offset : {4, 8, 0xc, 0x18, 0x1c, 0x20}) put(curve, offset, 0.0f);
        put(curve, 0x10, b1.x - a0.x);
        put(curve, 0x24, b1.y - a0.y);
        write_point(curve, 0x1f8, a0, first.height);
        write_point(curve, 0x208, b1, last.height);
        end_scale = length_xy(static_cast<float>(a.x - b.x), static_cast<float>(a.y - b.y));
        first_slope = end_scale * first.slope;
    } else {
        const XY a1{static_cast<float>(a.x - sa * static_cast<long double>(last.station)),
                    static_cast<float>(a.y + ca * static_cast<long double>(last.station))};
        const XY b0{static_cast<float>(b.x - sb * static_cast<long double>(first.station)),
                    static_cast<float>(b.y + cb_ext * first.station)};
        long double angle = __builtin_fabsl(static_cast<long double>(last_angle) - first_angle);
        if (angle > 3.141592653587892) angle = 6.283185307175784 - angle;
        const long double sine = __builtin_fabsl(binding_sin(0.5L * angle));
        const long double cosine = __builtin_fabsl(binding_cos(static_cast<double>(0.5L * angle)));
        const float first_chord = static_cast<float>(length_xy(
            static_cast<long double>(b0.x) - a0.x, static_cast<long double>(b0.y) - a0.y));
        const float last_chord = static_cast<float>(length_xy(
            static_cast<long double>(b1.x) - a1.x, static_cast<long double>(b1.y) - a1.y));
        const long double scale = 3.0L * sine * sine;
        const long double first_handle = (1.0L - cosine) * first_chord * 2.0L / scale;
        const long double last_handle = (1.0L - cosine) * last_chord * 2.0L / scale;
        const long double hx0 = a0.x + ca * first_handle;
        const float hy0 = static_cast<float>(a0.y + sa * first_handle);
        const float tx0 = static_cast<float>(3.0L * (b0.x - cb * first_handle));
        const float ty0 = static_cast<float>(3.0L * (b0.y - sb * first_handle));
        const float hx1 = static_cast<float>(a1.x + ca * last_handle);
        const long double hy1 = a1.y + sa * last_handle;
        const float tx1 = static_cast<float>(b1.x - cb * last_handle);
        const float ty1 = static_cast<float>(b1.y - sb * last_handle);
        const auto sweep = [&](int offset, float p0, long double h0, float t0, float q0,
                              float p1, long double h1, float t1, float q1) {
            const float a3 = static_cast<float>(3 * h0 - p0 - t0 + q0);
            const float a2 = static_cast<float>(3 * static_cast<long double>(p0) - 6 * h0 + t0);
            const float a1 = static_cast<float>(3 * h0 - 3 * static_cast<long double>(p0));
            const float h3 = static_cast<float>(3 * h1);
            const float t3 = static_cast<float>(3.0L * t1);
            put(curve, offset, static_cast<float>(3 * h1 - p1 - t3 + q1 - a3));
            put(curve, offset + 4, static_cast<float>(3.0L * p1 - 6 * h1 + t3 + a3 - a2));
            put(curve, offset + 8, static_cast<float>(h3 - 3.0L * p1 + a2 - a1));
            put(curve, offset + 12, static_cast<float>(p1 + static_cast<long double>(a1) - p0));
        };
        sweep(4, a0.x, hx0, tx0, b0.x, a1.x, hx1, tx1, b1.x);
        sweep(0x18, a0.y, hy0, ty0, b0.y, a1.y, hy1, ty1, b1.y);
        write_point(curve, 0x1f8, {static_cast<float>(hx0), hy0},
                    static_cast<double>(first.height + first_handle * first.slope));
        write_point(curve, 0x208, {tx1, ty1}, static_cast<double>(last.height - last_handle * last.slope));
        const long double inverse = 1.0L / (sine + sine);
        first_slope = first_chord * inverse * angle * first.slope;
        end_scale = inverse * last_chord * angle;
    }
    write_point(curve, 0x218, b1, last.height);
    const double slope = static_cast<double>(first_slope);
    const long double end_slope = end_scale * last.slope;
    const long double rise = static_cast<long double>(last.height) - first.height;
    put(curve, 0x2c, 0.0f);
    put(curve, 0x30, static_cast<float>(slope + end_slope - (rise + rise)));
    put(curve, 0x34, static_cast<float>(3.0L * rise - (static_cast<long double>(slope) + slope + end_slope)));
    put(curve, 0x38, static_cast<float>(first_slope));
    put(curve, 0x3c, static_cast<float>(first.height));
}

// 10039510 builds the interpolated base curve used by all four overlay sample sizes.
void construct_curve_base(const CurveRequest& request) {
    auto* curve = request.storage;
    auto* first = request.sections[0];
    auto* last = request.sections[1];
    constexpr int identity_vectors[] = {0xa4, 0xb4, 0x1e8, 0x1f8, 0x208, 0x218};
    for (int offset : identity_vectors) write_point(curve, offset, {0.0f, 0.0f}, 0.0);
    put(curve, 0x228, static_cast<float>(request.station[0]));
    put(curve, 0x22c, static_cast<float>(request.station[1]));
    put(curve, 0x1e4, request.kind);
    put(curve, 0, &ogl_track_curve_base_table_10066f68[0]);
    constexpr int stations[2]{0xc, 0x10};
    constexpr int heights[2]{0x15, 0x25};
    constexpr int slopes[2]{0x1d, 0x2d};
    double station[2]{request.station[0], request.station[1]};
    long double elevation[2]{request.offset[0], request.offset[1]};
    long double weight[2];
    long double slope[2][2];
    const bool project_height = !request.simple && (elevation[0] != 0 || elevation[1] != 0);
    for (int i = 0; i < 2; ++i) {
        const long double first_station = real(first, stations[i]);
        const long double last_station = real(last, stations[i]);
        if (project_height) {
            const long double angle = binding_atan(static_cast<long double>(wide(first, heights[i])) - wide(last, heights[i]),
                first_station - last_station);
            station[i] = static_cast<double>(station[i] + binding_sin(angle) * elevation[i]);
            elevation[i] *= __builtin_fabsl(binding_cos(angle));
        }
        const long double span = last_station - first_station;
        weight[i] = !(span < 1e-15) ? (station[i] - first_station) / span : 0.0L;
        if (i == 0) weight[i] = static_cast<double>(weight[i]);
        if (i == 0) put<Byte>(curve, 0x1e5, 0);
        slope[0][i] = binding_tan(real(first, slopes[i]));
        slope[1][i] = binding_tan(real(last, slopes[i]));
    }
    const auto section = [&](const void* source, int endpoint, int i) {
        const long double height_offset = endpoint ? static_cast<double>(elevation[i]) : elevation[i];
        return HeightProfile{real(source, stations[i]),
            static_cast<double>(height_offset + static_cast<long double>(wide(source, heights[i]))),
            static_cast<double>(slope[endpoint][i])};
    };
    position_curve(curve, request.archive, section(first, 0, 0), section(first, 0, 1), get<Byte>(first, 0x14));
    float first_height[4];
    for (int i = 0; i != 4; ++i) first_height[i] = real(curve, 0x30 + i * 4);
    position_curve(curve, request.archive, section(last, 1, 0), section(last, 1, 1), get<Byte>(last, 0x14));
    double start[4], finish[4];
    for (int i = 0; i != 4; ++i) {
        const long double last_height = real(curve, 0x30 + i * 4);
        start[i] = static_cast<double>(first_height[i] * static_cast<double>(1.0L - weight[0]) +
            last_height * weight[0]);
        finish[i] = static_cast<double>(first_height[i] * static_cast<double>(1.0L - weight[1]) +
            last_height * static_cast<double>(weight[1]));
    }
    const auto interpolate = [&](int i) {
        const long double a = 1.0L - weight[i];
        const long double b = weight[i];
        const double base_height = static_cast<double>(a * wide(first, heights[i]) + b * wide(last, heights[i]));
        return HeightProfile{station[i],
            static_cast<double>(static_cast<long double>(base_height) + static_cast<double>(elevation[i])),
            static_cast<double>(a * static_cast<double>(slope[0][i]) + b * slope[1][i])};
    };
    position_curve(curve, request.archive, interpolate(0), interpolate(1), request.kind);
    double carry = 0.0;
    for (int i = 0; i != 4; ++i) {
        put(curve, 0x2c + i * 4, static_cast<float>(static_cast<long double>(finish[i]) - start[i] + carry));
        carry = start[i];
    }
    put(curve, 0x3c, static_cast<float>(carry));

    constexpr int control_rows[] = {0x40, 0x40, 0x10, 0x30, 0x50, 0x60};
    for (int row = 0; row != 6; ++row) {
        for (int end = 0; end != 2; ++end) {
            for (int side = 0; side != 2; ++side) {
                const auto* controls = request.controls[1 - end];
                const auto* values = controls ? ptr(controls, control_rows[row] + side * 4) : nullptr;
                const int destination = 0xc4 + row * 0x20 + side * 8 + end * 0x10;
                const auto reduction = reduce_control(end, end, values);
                put(curve, destination, reduction.start);
                put(curve, destination + 4, reduction.delta);
            }
        }
    }
    if (request.mix) {
        using Apply = void (__fastcall*)(void*, void*, void*, int, int);
        const auto callback = get<Apply>(ptr(request.mix, 0), 0);
        for (int row = 0; row != 6; ++row)
            for (int end = 0; end != 2; ++end)
                callback(request.mix, nullptr, at(curve, 0xc4 + row * 0x20 + end * 0x10), row, end);
    }
}

// 1003B760 / 1003BAE0 select linear or banked side frames; the clipped records add two stations.
void* construct_curve(const CurveRequest& request) {
    auto* curve = request.storage;
    const auto* context = request.context;
    construct_curve_base(request);
    const int mode = word(context, 0);
    if (request.simple) {
        put(curve, 0, &sample_simple_table_10066fd4);
        put<Byte>(curve, 0x258, mode == 2);
        if (mode == 2) {
            put(curve, 0x250, real(context, 0x44));
            put(curve, 0x254, real(context, 0x48));
        } else {
            put(curve, 0x248, real(context, 0x3c));
            put(curve, 0x24c, -real(context, 0x38));
        }
        for (int i = 0; i != 2; ++i) {
            const int side = request.sides[i];
            const float slope = side == left ? -1.0f : side == right ? 1.0f : 0.0f;
            put(curve, 0x230 + i * 12, slope);
            put(curve, 0x234 + i * 12, slope);
            put(curve, 0x238 + i * 12, side == center ? 1.0f : 0.0f);
            put<Byte>(curve, 0x259 + i, mode == 2 && (side == left || side == right));
        }
    } else {
        put(curve, 0, &sample_banked_table_10067008);
        auto* first = request.sections[0];
        auto* last = request.sections[1];
        const float span = real(last, 0x10) - real(first, 0x10);
        put(curve, 0x249, span);
        put(curve, 0x24d, 0.0f);
        const auto inverse_scale = [&](double station) {
            const long double factor = mode == 1 ? real(context, 0xc) : 1.0L /
                ((static_cast<long double>(real(context, 0x3c)) - station) * real(context, 0x48));
            return 1.0L / factor;
        };
        const long double scale = inverse_scale(request.station[0]);
        put(curve, 0x230, static_cast<float>(scale));
        put(curve, 0x234, static_cast<float>(inverse_scale(request.station[1]) - scale));
        put<Byte>(curve, 0x248, mode == 2);
        const long double phase = (static_cast<long double>(request.station[0]) - real(first, 0xc)) / span;
        put(curve, 0x255, static_cast<float>(phase));
        put(curve, 0x259, static_cast<float>((static_cast<long double>(request.station[1]) -
            real(first, 0x10)) / span - phase));
        put(curve, 0x251, real(first, 0x10) - real(first, 0xc));
        if (mode == 2) {
            put(curve, 0x240, real(context, 0x44));
            put(curve, 0x244, real(context, 0x48));
        } else {
            put(curve, 0x238, real(context, 0x3c));
            put(curve, 0x23c, -real(context, 0x38));
        }
        put(curve, 0x281, request.sides[0]);
        put(curve, 0x285, request.sides[1]);
        const auto cubic = [](const void* section) {
            const long double rise = static_cast<long double>(wide(section, 0x25)) - wide(section, 0x15);
            const long double a = real(section, 0x21), b = real(section, 0x31);
            return std::pair<long double, long double>{a + b - rise - rise, 3.0L * rise - (a + a + b)};
        };
        const auto [first_cubic, first_square] = cubic(first);
        const auto [last_cubic, last_square] = cubic(last);
        put(curve, 0x25d, static_cast<float>(last_cubic - first_cubic));
        put(curve, 0x261, static_cast<float>(last_square - first_square));
        put(curve, 0x265, real(first, 0x21));
        put(curve, 0x269, real(last, 0x21) - real(first, 0x21));
        put(curve, 0x26d, static_cast<float>(static_cast<long double>(wide(last, 0x15)) - wide(first, 0x15)));
        put(curve, 0x271, static_cast<float>(3.0L * first_cubic));
        put(curve, 0x275, static_cast<float>(last_cubic * 3.0L - first_cubic * 3.0L));
        put(curve, 0x279, static_cast<float>(2.0L * first_square));
        put(curve, 0x27d, static_cast<float>(last_square * 2.0L - first_square * 2.0L));
    }
    if (request.clipped) {
        const int limit = request.simple ? 0x25b : 0x289;
        const float first = static_cast<float>(request.first);
        const float last = static_cast<float>(request.last);
        put(curve, 0, request.simple ? &clipped_simple_table_10067074 : &clipped_banked_table_1006703c);
        put(curve, limit, first);
        put(curve, limit + 4, last);
        for (int row = 0; row != 2; ++row) {
            for (int i = 0; i != 9; ++i) {
                const int offset = 0xc4 + row * 4 + i * 0x20;
                const long double a = real(curve, offset);
                const long double b = a + real(curve, offset + 4);
                const long double span = static_cast<long double>(last) - first;
                const long double delta = b - a;
                const long double start = b - last / span * delta;
                put(curve, offset, static_cast<float>(start));
                put(curve, offset + 4, static_cast<float>((1.0L - first) / span * delta + a - start));
            }
        }
    }
    return curve;
}

using CurveNormal = void (__fastcall*)(void*, void*, XYZ*, float);

CurveNormal curve_normal(void* curve, int side) {
    return get<CurveNormal>(ptr(curve, 0), 0x24 + side * 4);
}

XY orientation(const void* curve, bool simple, bool turn, float t) {
    if (!turn) return {real(curve, simple ? 0x248 : 0x238), real(curve, simple ? 0x24c : 0x23c)};
    const float angle = static_cast<float>(static_cast<long double>(t) *
        real(curve, simple ? 0x254 : 0x244) + real(curve, simple ? 0x250 : 0x240));
    float cosine;
    float sine;
    binding_sincos(angle, cosine, sine);
    return {cosine, sine};
}

// 1003B900 / 1003B980.
template<int Side>
void __fastcall simple_normal(void* curve, void*, XYZ* result, float t) {
    const XY axes = orientation(curve, true, get<Byte>(curve, 0x259 + Side) != 0, t);
    const int offset = 0x230 + 12 * Side;
    *result = {-real(curve, offset + 4) * axes.y, real(curve, offset) * axes.x, real(curve, offset + 8)};
}

XYZ cross(const XYZ& a, const XYZ& b) {
    return {
        static_cast<float>(static_cast<long double>(a.y) * b.z - static_cast<long double>(a.z) * b.y),
        static_cast<float>(static_cast<long double>(a.z) * b.x - static_cast<long double>(a.x) * b.z),
        static_cast<float>(static_cast<long double>(a.x) * b.y - static_cast<long double>(a.y) * b.x),
    };
}

// 100429A0: bit-seeded inverse square root with four Newton steps.
long double reciprocal_root(float value) {
    const Word seed_bits = (0xbe7ffffdu - get<Word>(&value, 0)) >> 1;
    long double estimate = real(&seed_bits, 0);
    const long double half = static_cast<long double>(value) * 0.5L;
    for (int i = 0; i != 4; ++i) estimate = (1.5L - estimate * estimate * half) * estimate;
    return estimate;
}

// 1003BD00 / 1003BEE0 and polynomial derivative leaves 10042910 / 10042970.
template<int Side>
void __fastcall banked_normal(void* curve, void*, XYZ* result, float phase) {
    const XY axes = orientation(curve, false, get<Byte>(curve, 0x248) != 0, phase);
    const long double t = phase;
    const float span_inverse = static_cast<float>(1.0L / (t * real(curve, 0x24d) + real(curve, 0x249)));
    const float tangent_across = static_cast<float>(-(((t * real(curve, 0x25d) + real(curve, 0x261)) * t +
        real(curve, 0x269)) * t + real(curve, 0x26d)) * span_inverse);
    const float factor = static_cast<float>(1.0L / (t * real(curve, 0x234) + real(curve, 0x230)));
    const long double z = static_cast<float>(t * real(curve, 0x259) + real(curve, 0x255));
    const long double tangent_along = -((z * real(curve, 0x24d) + real(curve, 0x251)) * span_inverse +
        (t * real(curve, 0x271) + real(curve, 0x279)) * t + real(curve, 0x265) +
        ((t * real(curve, 0x275) + real(curve, 0x27d)) * t + real(curve, 0x269)) * z) * factor;
    const float x = static_cast<float>(axes.x * tangent_along - static_cast<long double>(axes.y) * tangent_across);
    const long double y = axes.y * tangent_along + static_cast<long double>(axes.x) * tangent_across;
    const long double scale = reciprocal_root(static_cast<float>(1.0L + y * static_cast<float>(y) +
        static_cast<long double>(x) * x));
    const XYZ normal{static_cast<float>(x * scale), static_cast<float>(static_cast<float>(y) * scale),
        static_cast<float>(scale)};
    const XYZ direction{axes.x, axes.y, 0.0f};
    switch (word(curve, 0x281 + 4 * Side)) {
    case left: *result = cross(direction, normal); break;
    case center: *result = normal; break;
    case right: *result = cross(normal, direction); break;
    }
}

// 1003BA00 / 1003BA70 / 1003C0B0 / 1003C120.
template<bool Simple, int End>
void __fastcall curve_direction(void* curve, void*, XYZ* result) {
    const XY axes = orientation(curve, Simple, get<Byte>(curve, Simple ? 0x258 : 0x248) != 0,
        static_cast<float>(End));
    *result = End ? XYZ{axes.x, axes.y, 0.0f} : XYZ{-axes.x, -axes.y, 0.0f};
}

long double evaluate_tangent(const void* curve, int offset, long double t) {
    long double value = real(curve, offset);
    for (int i = 1; i != 5; ++i) value = value * t + real(curve, offset + i * 4);
    return value;
}

// 10043480 / 10043E90 / 10044B80.
template<int Limit>
int __fastcall sample_tangents(void* curve, void*, int count, float starting_phase, float step,
                              float* tangents, float* phases) {
    long double t = starting_phase;
    int i = 0;
    const float last = Limit ? real(curve, Limit + 4) : 0.0f;
    for (; i < count && (!Limit || t < last); ++i, t += step) {
        for (int j = 0; j != 4; ++j)
            tangents[i * 4 + j] = static_cast<float>(evaluate_tangent(curve, 0x54 + j * 20, t));
        phases[i] = static_cast<float>(t);
    }
    if constexpr (Limit != 0) {
        if (i < count) {
            for (int j = 0; j != 4; ++j)
                tangents[i * 4 + j] = static_cast<float>(evaluate_tangent(curve, 0x54 + j * 20, j == 3 ? t : 1.0L));
            phases[i++] = static_cast<float>(t);
        }
        return i;
    } else {
        return count;
    }
}

// 10043540 / 10043570, plus clipped endpoint pairs at 100438B0 / 10043930 / 100445A0 / 10044620.
template<int Limit, int Side>
void __fastcall normal_endpoints(void* curve, void*, XYZ* output, int count) {
    const CurveNormal evaluate = curve_normal(curve, Side);
    float first = 0.0f;
    float last = 1.0f;
    if constexpr (Limit != 0) {
        const float stored_first = real(curve, Limit);
        const float stored_last = real(curve, Limit + 4);
        if (!(stored_first < 0.001f)) first = stored_first;
        if (!(stored_last > 0.999f)) last = stored_last;
    }
    evaluate(curve, nullptr, output, first);
    evaluate(curve, nullptr, output + count, last);
}

// 10043600 / 10043650, and the clipped 10043FF0 / 10044190 / 10044CE0 / 10044E80 pair.
template<int Limit, int Side>
int __fastcall sample_normal_run(void* curve, void*, int count, float step, XYZ* output) {
    const CurveNormal evaluate = curve_normal(curve, Side);
    if constexpr (Limit == 0) {
        float t = step;
        for (int i = 1; i < count; ++i, t += step) evaluate(curve, nullptr, output + i, t);
        return count - 1;
    } else {
        const float first = real(curve, Limit);
        const float last = real(curve, Limit + 4);
        float t = 0.0f;
        int written = 0;
        if (first < 0.001f) {
            evaluate(curve, nullptr, output++, 0.0f);
            written = 1;
        } else {
            long double grid = 0.0L;
            while (grid < first) grid += step;
            t = static_cast<float>(grid);
            evaluate(curve, nullptr, output++, first);
            evaluate(curve, nullptr, output++, t > 0.995f ? 1.0f : t);
            written = 2;
            if (!(t < last)) {
                if (last < 0.999f) evaluate(curve, nullptr, output, last);
                return 2;
            }
        }
        const long double limit = static_cast<long double>(last) - 0.001;
        for (;;) {
            const long double next = static_cast<long double>(t) + step;
            t = static_cast<float>(next);
            if (!(next < limit)) break;
            evaluate(curve, nullptr, output++, t);
            ++written;
        }
        evaluate(curve, nullptr, output, last);
        return written + 1;
    }
}

// 100436A0 / 100436F0, and 10044330 / 100443B0 / 10045020 / 100450A0.
template<int Limit, int Side>
int __fastcall sample_normals(void* curve, void*, int count, float t, float step, XYZ* output) {
    const CurveNormal evaluate = curve_normal(curve, Side);
    if constexpr (Limit == 0) {
        for (int i = 0; i < count; ++i, t += step) evaluate(curve, nullptr, output + i, t);
        return count > 0 ? 0 : count;
    } else {
        const float last = real(curve, Limit + 4);
        int written = 0;
        long double phase = t;
        for (; written < count && phase < last; ++written) {
            evaluate(curve, nullptr, output + written, t);
            phase = static_cast<long double>(t) + step;
            t = static_cast<float>(phase);
        }
        if (written < count) evaluate(curve, nullptr, output + written++, last);
        return written;
    }
}

const CurveTable sample_simple_table_10066fd4{{
    reinterpret_cast<void*>(&sample_ogl_polynomial_curve_10043370),
    reinterpret_cast<void*>(&sample_tangents<0>),
    reinterpret_cast<void*>(&copy_ogl_curve_endpoints_100435a0),
    reinterpret_cast<void*>(&sample_normal_run<0, 0>),
    reinterpret_cast<void*>(&sample_normal_run<0, 1>),
    reinterpret_cast<void*>(&sample_normals<0, 0>),
    reinterpret_cast<void*>(&sample_normals<0, 1>),
    reinterpret_cast<void*>(&normal_endpoints<0, 0>),
    reinterpret_cast<void*>(&normal_endpoints<0, 1>),
    reinterpret_cast<void*>(&simple_normal<0>),
    reinterpret_cast<void*>(&simple_normal<1>),
    reinterpret_cast<void*>(&curve_direction<true, 0>),
    reinterpret_cast<void*>(&curve_direction<true, 1>),
}};

const CurveTable sample_banked_table_10067008{{
    reinterpret_cast<void*>(&sample_ogl_polynomial_curve_10043370),
    reinterpret_cast<void*>(&sample_tangents<0>),
    reinterpret_cast<void*>(&copy_ogl_curve_endpoints_100435a0),
    reinterpret_cast<void*>(&sample_normal_run<0, 0>),
    reinterpret_cast<void*>(&sample_normal_run<0, 1>),
    reinterpret_cast<void*>(&sample_normals<0, 0>),
    reinterpret_cast<void*>(&sample_normals<0, 1>),
    reinterpret_cast<void*>(&normal_endpoints<0, 0>),
    reinterpret_cast<void*>(&normal_endpoints<0, 1>),
    reinterpret_cast<void*>(&banked_normal<0>),
    reinterpret_cast<void*>(&banked_normal<1>),
    reinterpret_cast<void*>(&curve_direction<false, 0>),
    reinterpret_cast<void*>(&curve_direction<false, 1>),
}};

template<bool Simple>
void* __fastcall delete_clipped_curve(void* curve, void*, Byte flags) {
    put(curve, 0, Simple ? &clipped_simple_table_10067074 : &clipped_banked_table_1006703c);
    if (flags & 1) release_allocation(curve);
    return curve;
}

const ClippedCurveTable clipped_banked_table_1006703c{{{
    reinterpret_cast<void*>(&sample_ogl_clipped_curve_100439b0),
    reinterpret_cast<void*>(&sample_tangents<0x289>),
    reinterpret_cast<void*>(&clip_ogl_curve_endpoints_10043740),
    reinterpret_cast<void*>(&sample_normal_run<0x289, 0>),
    reinterpret_cast<void*>(&sample_normal_run<0x289, 1>),
    reinterpret_cast<void*>(&sample_normals<0x289, 0>),
    reinterpret_cast<void*>(&sample_normals<0x289, 1>),
    reinterpret_cast<void*>(&normal_endpoints<0x289, 0>),
    reinterpret_cast<void*>(&normal_endpoints<0x289, 1>),
    reinterpret_cast<void*>(&banked_normal<0>),
    reinterpret_cast<void*>(&banked_normal<1>),
    reinterpret_cast<void*>(&curve_direction<false, 0>),
    reinterpret_cast<void*>(&curve_direction<false, 1>),
}}, reinterpret_cast<void*>(&delete_clipped_curve<false>)};

const ClippedCurveTable clipped_simple_table_10067074{{{
    reinterpret_cast<void*>(&sample_ogl_clipped_curve_100446a0),
    reinterpret_cast<void*>(&sample_tangents<0x25b>),
    reinterpret_cast<void*>(&clip_ogl_curve_endpoints_10044430),
    reinterpret_cast<void*>(&sample_normal_run<0x25b, 0>),
    reinterpret_cast<void*>(&sample_normal_run<0x25b, 1>),
    reinterpret_cast<void*>(&sample_normals<0x25b, 0>),
    reinterpret_cast<void*>(&sample_normals<0x25b, 1>),
    reinterpret_cast<void*>(&normal_endpoints<0x25b, 0>),
    reinterpret_cast<void*>(&normal_endpoints<0x25b, 1>),
    reinterpret_cast<void*>(&simple_normal<0>),
    reinterpret_cast<void*>(&simple_normal<1>),
    reinterpret_cast<void*>(&curve_direction<true, 0>),
    reinterpret_cast<void*>(&curve_direction<true, 1>),
}}, reinterpret_cast<void*>(&delete_clipped_curve<true>)};

void* make_sample(Builder* builder, void* overlay, void* first_section, void* last_section,
                  void* first_control, void* last_control, double x, double y, double a, double b,
                  int first_side, int last_side, void* mix, int initial_profile_index = -1) {
    const bool simple = ptr(overlay, 0x45) != nullptr;
    const bool clipped = word(builder, 0x58) >= 2;
    const Word size = (simple ? 0x25bu : 0x289u) + (clipped ? 8 : 0);
    double first = 0.0;
    double last = 1.0;
    if (clipped) {
        auto* piece = current_piece(builder, overlay);
        first = static_cast<float>(wide(piece, 0x28));
        if (word(builder, 0x54) < word(builder, 0x58) - 1)
            last = static_cast<float>(wide(piece + piece_size, 0x28));
    }
    auto* storage = allocate(size);
    if (!storage) return nullptr;
    long double first_station = static_cast<long double>(real(overlay, 0xc)) + x;
    long double last_station = static_cast<long double>(real(overlay, 0x10)) + y;
    if (initial_profile_index >= 0) {
        const auto& point = get<ProfilePoint*>(builder, 0x80)[initial_profile_index];
        first_station += point.x;
        last_station += point.x;
        a = static_cast<double>(static_cast<long double>(a) + point.y);
        b = static_cast<double>(static_cast<long double>(b) + point.y);
    }
    const CurveRequest request{storage, ptr(builder, 0), ptr(builder, 0xa0),
        {first_control, last_control}, {first_section, last_section}, mix,
        {static_cast<double>(first_station), static_cast<double>(last_station)},
        {a, b}, first, last, {first_side, last_side}, get<Byte>(overlay, 0x14), simple, clipped};
    return construct_curve(request);
}

// 100402B0 starts on the first available lane and prepares its signed sample index.
void* first_sample(Builder* builder, void* first_section, void* last_section) {
    auto* overlay = current_overlay(builder);
    auto* piece = current_piece(builder, overlay);
    int lane;
    if (ptr(piece, 0)) lane = left;
    else if (ptr(piece, 4)) lane = center;
    else if (ptr(piece, 8)) lane = right;
    else return nullptr;

    double x = wide(overlay, 0x25);
    double y = wide(overlay, 0x2d);
    double a = 0.0;
    double b = 0.0;
    void* mix = nullptr;
    int index = -1;
    if (lane != right) { x = -x; y = -y; }
    if (lane != left) { a = wide(overlay, 0x15); b = wide(overlay, 0x1d); }
    if (lane == right) {
        const int count = profile_count(ptr(overlay, 0x4d));
        if (count > 0) {
            index = count - 1;
            put(builder, 0x8c, index);
            if (ptr(piece, 0x1c) && ptr(builder, 0x84) && ptr(builder, 0x88)) mix = at(builder, 0x98);
        }
    }
    auto* control = ptr(piece, 0x14 + lane * 4);
    auto* value = make_sample(builder, overlay, first_section, last_section,
        control, control, x, y, a, b, lane, lane, mix, index);
    put(builder, 0x7c, lane);
    if (lane == left) put(builder, 0x8c, -1);
    return value;
}

// 10040E80 derives the two control records and side codes for the next sample.
void* following_sample(Builder* builder, void* first_section, void* last_section) {
    auto* overlay = current_overlay(builder);
    auto* piece = current_piece(builder, overlay);
    int lane = word(builder, 0x7c);
    int index;
    std::memcpy(&index, at(builder, 0x8c), sizeof(index));
    double x = 0.0, y = 0.0, a = 0.0, b = 0.0;
    int first_side = center, last_side = center;
    void* mix = nullptr;
    switch (lane) {
    case left:
    case right: {
        const int count = profile_count(ptr(overlay, 0x4d));
        const bool in_profile = count && index >= -1 && index < count;
        if (lane == left) {
            x = -wide(overlay, 0x25); y = -wide(overlay, 0x2d);
            a = wide(overlay, 0x15); b = wide(overlay, 0x1d);
            first_side = center; last_side = left;
        } else {
            x = wide(overlay, 0x25); y = wide(overlay, 0x2d);
            first_side = right; last_side = right;
            if (in_profile) { a = wide(overlay, 0x15); b = wide(overlay, 0x1d); }
        }
        if (in_profile) {
            if (ptr(piece, 0x14 + lane * 4)) mix = at(builder, 0x98);
            if (index >= 0 && ptr(builder, 0x84) && ptr(builder, 0x88)) {
                const auto& point = get<ProfilePoint*>(builder, 0x80)[index];
                x += point.x; y += point.x; a += point.y; b += point.y;
                if (lane == left) first_side = left;
            }
        }
        break;
    }
    case center:
        x = wide(overlay, 0x25); y = wide(overlay, 0x2d);
        a = wide(overlay, 0x15); b = wide(overlay, 0x1d);
        first_side = right; last_side = center;
        break;
    case done:
        x = -wide(overlay, 0x25); y = -wide(overlay, 0x2d);
        first_side = left; last_side = left;
        break;
    }
    int next = advance_lane(builder, &index);
    if (lane == left && next == right) {
        first_side = right;
        last_side = left;
    } else {
        if (lane == done) lane = next;
        if (next == done) next = lane;
    }
    if (lane == done || next == done) return nullptr;
    return make_sample(builder, overlay, first_section, last_section,
        ptr(piece, 0x14 + lane * 4), ptr(piece, 0x14 + next * 4), x, y, a, b, first_side, last_side, mix);
}

// 1003FFE0 / 10040090 insert before the head, and only the latter shifts the previous iterator.
bool append_sample(Builder* builder, bool initial) {
    if (!initial && word(builder, 0x7c) == done) return false;
    auto* const before = neighboring_section(builder, false);
    auto* const after = neighboring_section(builder, true);
    auto* const end = at(builder, 0x60);
    if (before == end || after == end) return false;
    auto* const first = descriptor_value(before, 0x18);
    auto* const last = descriptor_value(after, 0x18);
    auto* const value = initial ? first_sample(builder, first, last) : following_sample(builder, first, last);
    if (!value) return false;
    if (!initial) put(builder, 0x74, ptr(builder, 0x78));
    auto* const list = at(builder, samples);
    auto* const node = insert(list, ptr(list, 4), value);
    put(builder, 0x78, node);
    if (node != list) return true;
    release_allocation(value);
    return false;
}

void* acquire_overlay_reader(void* archive) {
    put(archive, 0x88, get<Word>(archive, 0x88) | 8u);
    return acquire_ogl_resource_reader_10005f70(archive, 1, 0);
}

void clear_reader_mark(void* archive) { put(archive, 0x88, get<Word>(archive, 0x88) & ~8u); }

// 10040150 chooses the component registry from the reader's flags before advancing the lane.
bool append_component(Builder* builder) {
    auto* overlay = current_overlay(builder);
    auto* archive = ptr(current_piece(builder, overlay), word(builder, 0x7c) * 4);
    if (!archive) return false;
    auto* reader = acquire_overlay_reader(archive);
    clear_reader_mark(archive);
    if (!reader) return false;
    auto* storage = allocate(0x54);
    if (storage) {
        auto* component = construct_ogl_track_component_1003dd90(storage, nullptr, reader,
            ptr(ptr(builder, 0x74), 8), ptr(ptr(builder, 0x78), 8));
        if (component) {
            const auto store = [&](int offset) {
                auto* list = at(builder, offset);
                return insert(list, list, component) != list;
            };
            if (((get<Word>(reader, 0xc) & 0x10) && store(high_components)) ||
                ((get<Word>(reader, 0xc) & 0x08) && store(low_components))) {
                const int lane = advance_lane(builder, at(builder, 0x8c));
                put(builder, 0x7c, lane);
                return true;
            }
            clear_ogl_track_component_1003e1d0(component);
            release_allocation(component);
        }
    }
    release_ogl_object_100060a0(reader);
    return false;
}

// 1003C3B0 copies the endpoint control rows from either archive reader.
void* construct_edge(void* edge, void* first, void* last, void* const* run, int count,
                     const void* first_control, const void* last_control) {
    put(edge, 4, last);
    put(edge, 8, run[0]);
    put(edge, 0xc, run[1]);
    put(edge, 0x10, run[count - 2]);
    put(edge, 0, first);
    put(edge, 0x14, run[count - 1]);
    constexpr int input[] = {0x10, 0x14, 0x50, 0x54, 0x60, 0x64, 0x40, 0x44, 0x30, 0x34};
    constexpr int output[] = {0x58, 0x178, 0x98, 0x1b8, 0xb8, 0x1d8, 0x18, 0x138, 0x78, 0x198};
    for (int side = 0; side != 2; ++side) {
        const auto* control = side ? last_control : first_control;
        if (!(side ? last : first) || !control) continue;
        for (int row = 0; row != 10; ++row) {
            if (auto* values = ptr(control, input[row])) {
                const int destination = output[row] + (side && row != 6 && row != 7 ? 0x10 : 0);
                for (int i = 0; i != 4; ++i)
                    put(edge, destination + i * 4, static_cast<float>(wide(values, i * 8)));
            }
        }
    }
    return edge;
}

void clear_edge(void* edge) {
    release_ogl_object_100060a0(ptr(edge, 0));
    put<void*>(edge, 0, nullptr);
    release_ogl_object_100060a0(ptr(edge, 4));
    for (int offset = 4; offset != 0x18; offset += 4) put<void*>(edge, offset, nullptr);
}

bool append_edge(Builder* builder, void* overlay, int piece_count, void* const* run, int count) {
    void* first = nullptr;
    void* last = nullptr;
    bool ready = true;
    if (auto* archive = ptr(pieces(overlay), 0xc)) {
        first = acquire_overlay_reader(archive);
        clear_reader_mark(ptr(pieces(overlay), 0xc));
        ready = first != nullptr;
    }
    const int last_offset = (piece_count - 1) * piece_size;
    if (auto* archive = ptr(pieces(overlay), last_offset + 0x10)) {
        last = acquire_overlay_reader(archive);
        clear_reader_mark(ptr(pieces(overlay), last_offset + 0x10));
        ready = ready && last != nullptr;
    }
    if (!ready) {
        release_ogl_object_100060a0(first);
        release_ogl_object_100060a0(last);
        return false;
    }
    auto* edge = allocate(0x258);
    if (!edge) return false;
    auto* last_piece = pieces(overlay) + last_offset;
    construct_edge(edge, first, last, run, count, ptr(last_piece, 0x20), ptr(last_piece, 0x24));
    const auto high = (first && (get<Word>(first, 0xc) & 0x10)) || (last && (get<Word>(last, 0xc) & 0x10));
    auto* list = at(builder, high ? high_edges : low_edges);
    return insert(list, ptr(list, 4), edge) != list;
}

void clear_payloads(void* list, void* erase_home, void (*cleanup)(void*)) {
    for (auto* node = ptr(list, 4); node != list; node = erase(erase_home, node)) {
        if (auto* value = ptr(node, 8)) {
            if (cleanup) cleanup(value);
            release_allocation(value);
        }
    }
}

void clear_component(void* p) { clear_ogl_track_component_1003e1d0(p); }

} // namespace

void* const ogl_track_curve_base_table_10066f68[13] = {
    reinterpret_cast<void*>(&sample_ogl_polynomial_curve_10043370),
    reinterpret_cast<void*>(&sample_ogl_track_tangents_10043480),
    reinterpret_cast<void*>(&copy_ogl_curve_endpoints_100435a0),
    reinterpret_cast<void*>(&sample_ogl_track_first_normal_run_10043600),
    reinterpret_cast<void*>(&sample_ogl_track_second_normal_run_10043650),
    reinterpret_cast<void*>(&sample_ogl_track_first_normals_100436a0),
    reinterpret_cast<void*>(&sample_ogl_track_second_normals_100436f0),
    reinterpret_cast<void*>(&copy_ogl_track_first_normal_endpoints_10043540),
    reinterpret_cast<void*>(&copy_ogl_track_second_normal_endpoints_10043570),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
};

int __fastcall sample_ogl_track_tangents_10043480(
    void* b, void*, int count, float start, float step, float* output, float* phases) {
    return sample_tangents<0>(b, nullptr, count, start, step, output, phases);
}

int __fastcall sample_ogl_track_first_normal_run_10043600(void* b, void*, int count, float step, void* output) {
    return sample_normal_run<0, 0>(b, nullptr, count, step, static_cast<XYZ*>(output));
}

int __fastcall sample_ogl_track_second_normal_run_10043650(void* b, void*, int count, float step, void* output) {
    return sample_normal_run<0, 1>(b, nullptr, count, step, static_cast<XYZ*>(output));
}

int __fastcall sample_ogl_track_first_normals_100436a0(
    void* b, void*, int count, float start, float step, void* output) {
    return sample_normals<0, 0>(b, nullptr, count, start, step, static_cast<XYZ*>(output));
}

int __fastcall sample_ogl_track_second_normals_100436f0(
    void* b, void*, int count, float start, float step, void* output) {
    return sample_normals<0, 1>(b, nullptr, count, start, step, static_cast<XYZ*>(output));
}

void __fastcall copy_ogl_track_first_normal_endpoints_10043540(void* b, void*, void* output, int count) {
    normal_endpoints<0, 0>(b, nullptr, static_cast<XYZ*>(output), count);
}

void __fastcall copy_ogl_track_second_normal_endpoints_10043570(void* b, void*, void* output, int count) {
    normal_endpoints<0, 1>(b, nullptr, static_cast<XYZ*>(output), count);
}

void* __fastcall construct_ogl_track_curve_base_10039510(void* receiver, void*, std::uint8_t kind,
    double first_station, double last_station, void* archive, void* first_control, void* last_control,
    void* first_section, void* last_section, double first_height, double last_height,
    std::uint8_t project, void* mix) {
    const CurveRequest geometry{receiver, archive, nullptr, {first_control, last_control},
        {first_section, last_section}, mix, {first_station, last_station}, {first_height, last_height},
        0.0, 0.0, {0, 0}, kind, project == 0, false};
    construct_curve_base(geometry);
    return receiver;
}

void __fastcall place_ogl_track_curve_1003afd0(void* receiver, void*, const void* archive,
    double first_station, double first_height, double first_slope, double last_station,
    double last_height, double last_slope, std::uint8_t straight) {
    position_curve(receiver, archive, {first_station, first_height, first_slope},
        {last_station, last_height, last_slope}, straight);
}

void __fastcall reduce_ogl_track_control_1003b700(void*, void*, double first_phase, double last_phase,
    float* start, float* delta, const void* row) {
    const auto result = reduce_control(first_phase, last_phase, row);
    put(start, 0, result.start);
    put(delta, 0, result.delta);
}

OglTrackOverlayBuilder* __fastcall construct_ogl_track_overlay_1003f0c0(
    OglTrackOverlayBuilder* builder, void*, void* context, void* archive,
    void* const* first, int first_count, void* const* second, int second_count) {
    put(builder, 0, archive);
    initialize_list(at(builder, samples), ogl_track_list_guard_1018eded, ogl_track_list_allocator_1018edf0);
    initialize_list(at(builder, low_components), ogl_track_list_guard_1018edee, ogl_track_list_allocator_1018ee00);
    initialize_list(at(builder, high_components), ogl_track_list_guard_1018edee, ogl_track_list_allocator_1018ee00);
    initialize_list(at(builder, low_edges), edge_list_guard_1018edd1, edge_list_allocator_1018ede0);
    initialize_list(at(builder, high_edges), edge_list_guard_1018edd1, edge_list_allocator_1018ede0);
    put(builder, 0x54, 0);
    put(builder, 0x58, 1);
    auto* const tree = at(builder, 0x5c);
    auto* const sentinel = at(builder, 0x60);
    construct_ogl_resource_chain_10055350(tree);
    put(builder, 0x70, sentinel);
    put(builder, 0x74, at(builder, samples));
    put(builder, 0x78, at(builder, samples));
    put(builder, 0x7c, done);
    put(builder, 0x98, overlay_profile_table_100670b8 + 0);
    put(builder, 0xa0, context);
    put(builder, 0x9c, builder);
    bool complete = true;
    const auto add_descriptors = [&](void* const* input, int count) {
        for (int i = 0; i < count; ++i) {
            auto* descriptor = input[i];
            const OglTrackTreeEntry candidate{
                static_cast<double>(static_cast<long double>(real(descriptor, 0x10)) + real(descriptor, 0xc)),
                descriptor};
            void* inserted;
            insert_ogl_track_tree_10042d00(tree, nullptr, &inserted, &candidate);
            if (inserted == sentinel) complete = false;
        }
    };
    add_descriptors(first, first_count);
    add_descriptors(second, second_count);
    if (complete) {
        void* begin;
        begin_ogl_texture_cache_10042cd0(tree, nullptr, &begin);
        put(builder, 0x70, begin);
    } else {
        clear_ogl_track_tree_10042f30(tree, nullptr, ptr(builder, 0x68));
        put<void*>(builder, 0x68, nullptr);
    }
    for (int offset = 0x80; offset != 0x8c; offset += 4) put<void*>(builder, offset, nullptr);
    return builder;
}

std::uint32_t __fastcall build_ogl_track_overlay_1003fab0(OglTrackOverlayBuilder* builder) {
    bool ok = true;
    while (ok) {
        if (!next_overlay(builder)) return 1;
        auto* overlay = current_overlay(builder);
        const int piece_count = word(overlay, 0x59);
        prepare_profile(builder, overlay);
        const Word run_size = static_cast<Word>(profile_count(ptr(overlay, 0x4d))) * 8 + 0x10;
        auto** run = static_cast<void**>(allocate(run_size));
        if (!run) continue;
        std::memset(run, 0, run_size);
        put(builder, 0x54, 0);
        put(builder, 0x58, piece_count);
        int count = 0;
        for (int i = 0; i < piece_count; put(builder, 0x54, ++i)) {
            if (!append_sample(builder, true)) continue;
            run[0] = ptr(ptr(builder, 0x78), 8);
            count = 1;
            while (append_sample(builder, false)) {
                run[count++] = ptr(ptr(builder, 0x78), 8);
                if (!append_component(builder)) break;
            }
        }
        if (!ptr(overlay, 0x4d)) {
            overlay = current_overlay(builder);
            if (count >= 3) ok = append_edge(builder, overlay, piece_count, run, count);
        }
        release_allocation(run);
    }
    clear_payloads(at(builder, low_edges), at(builder, low_edges), clear_edge);
    // The second edge loop in 1003FAB0 uses the first list's erase/count home.
    clear_payloads(at(builder, high_edges), at(builder, low_edges), clear_edge);
    clear_payloads(at(builder, low_components), at(builder, low_components), clear_component);
    clear_payloads(at(builder, high_components), at(builder, high_components), clear_component);
    clear_payloads(at(builder, samples), at(builder, samples), nullptr);
    return 0;
}

void __fastcall destroy_ogl_track_overlay_1003f370(OglTrackOverlayBuilder* builder) {
    for (int offset = 0x80; offset != 0x8c; offset += 4) {
        if (auto* buffer = ptr(builder, offset)) {
            release_allocation(buffer);
            put<void*>(builder, offset, nullptr);
        }
    }
    if (auto* root = ptr(builder, 0x68))
        clear_ogl_track_tree_10042f30(at(builder, 0x5c), nullptr, root);
    put<void*>(builder, 0x68, nullptr);
    put(builder, 0x5c, 0);
    for (int offset = high_edges; offset >= samples; offset -= 0x10) {
        auto* list = at(builder, offset);
        for (auto* node = ptr(list, 4); node != list; node = erase(list, node)) {}
    }
}

#define OGL_OVERLAY_OUTPUT(count_address, begin_address, end_address, offset)                       \
std::uint32_t __fastcall count_ogl_track_overlay_##count_address(const OglTrackOverlayBuilder* b) {  \
    return get<Word>(b, offset + 8);                                                               \
}                                                                                                  \
void** __fastcall begin_ogl_track_overlay_##begin_address(Builder* b, void*, void** output) {        \
    *output = ptr(b, offset + 4);                                                                   \
    return output;                                                                                 \
}                                                                                                  \
void** __fastcall end_ogl_track_overlay_##end_address(Builder* b, void*, void** output) {            \
    *output = at(b, offset);                                                                        \
    return output;                                                                                 \
}
OGL_OVERLAY_OUTPUT(100418b0, 100418c0, 100418d0, samples)
OGL_OVERLAY_OUTPUT(100418e0, 100418f0, 10041900, low_components)
OGL_OVERLAY_OUTPUT(10041910, 10041920, 10041930, high_components)
OGL_OVERLAY_OUTPUT(10041940, 10041950, 10041960, low_edges)
OGL_OVERLAY_OUTPUT(10041970, 10041980, 10041990, high_edges)
#undef OGL_OVERLAY_OUTPUT

} // namespace nr::graphics
