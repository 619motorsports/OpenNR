#include "../platform/msvc_alias.h"
#include "rendserv_control_services.h"
#include "../core/x87_trig.h"
#include "../runtime/rts_startup.h"

#include <cmath>
#include <cstring>
#include <new>

namespace nr::graphics {
namespace {
using nr2003::core::binding_store_float;

using Byte = std::byte;

template<class T>
T read_at(const void* object, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

struct MeshPair {
    RendservRefCounted* materials[2];
    void* patches[4];
    Byte channels[0x200];
};
NR_ASSERT_LAYOUT_32((sizeof(MeshPair) == 0x218 && offsetof(MeshPair, channels) == 0x18), "");

using nr2003::core::binding_atan;
using nr2003::core::binding_cos;
using nr2003::core::binding_sin;
using nr2003::core::binding_tan;

struct SegmentFrame {
    Byte prefix[0xc];
    std::uint32_t curved;
    double x0, y0, yaw0, x1, y1, yaw1;
};
NR_ASSERT_LAYOUT_32((offsetof(SegmentFrame, yaw1) == 0x38), "");

#pragma pack(push, 1)
struct SegmentBoundary {
    Byte prefix[0xc];
    float lateral[2];
    std::uint8_t flat;
    double height0;
    float bank0;
    Byte gap[4];
    double height1;
    float bank1;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(SegmentBoundary, height0) == 0x15 && offsetof(SegmentBoundary, bank1) == 0x2d), "");

using MethodTable = const void* const*;
struct PatchPosition { float x, y, z, w; };
struct SegmentPatch {
    MethodTable table;
    float x[5], y[5], z[5], w[5];
    struct Channel { float origin, delta; } uv[8][2][2];
    std::uint8_t kind;
    Byte gap[3];
    PatchPosition corners[4];
    float lateral0, lateral1;
};
struct CurvedPatch {
    SegmentPatch patch;
    float first, last;
};
NR_ASSERT_LAYOUT_32((sizeof(SegmentPatch) == 0x1a0 && offsetof(SegmentPatch, uv) == 0x54 &&
              offsetof(SegmentPatch, kind) == 0x154 && offsetof(SegmentPatch, corners) == 0x158 &&
              sizeof(CurvedPatch) == 0x1a8), "");

using Word = std::uint32_t;
void __fastcall skip_patch_10024020(void*, void*, Word, Word) {}
void __fastcall skip_curved_patch_10024030(void*, void*, Word, Word) {}
std::uint32_t __fastcall skip_project_10024040(void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    return 0;
}
std::uint32_t __fastcall skip_curved_project_10024050(
    void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    return 0;
}
void* __fastcall delete_curved_patch_10023120(void*, void*, std::uint32_t);
const void* const curved_table_10035390[]{
    reinterpret_cast<const void*>(skip_curved_project_10024050),
    reinterpret_cast<const void*>(skip_curved_patch_10024030),
    reinterpret_cast<const void*>(delete_curved_patch_10023120),
};
const void* const patch_table_100353a8[]{
    reinterpret_cast<const void*>(skip_project_10024040),
    reinterpret_cast<const void*>(skip_patch_10024020),
};

void* __fastcall delete_curved_patch_10023120(void* storage, void*, std::uint32_t flags) {
    static_cast<CurvedPatch*>(storage)->patch.table = curved_table_10035390;
    if (flags & 1) ::_memFree(storage);
    return storage;
}

float round_float(long double value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

double round_double(long double value) {
    volatile double result = static_cast<double>(value);
    return result;
}

long double root_x87(long double value) {
    return __builtin_sqrtl(value);
}

long double magnitude(long double value) { return __builtin_fabsl(value); }
long double distance_xy(long double x, long double y) { return root_x87(x * x + y * y); }

struct SegmentEdge {
    double lateral0, height0, slope0;
    double lateral1, height1, slope1;
    bool flat;
};

struct XY { float x, y; };

void sample_patch_1001dd20(SegmentPatch& patch, const SegmentFrame& frame, const SegmentEdge& edge) {
    const float c0 = round_float(binding_cos(frame.yaw0));
    const auto sine0 = binding_sin(frame.yaw0);
    const auto cosine1 = binding_cos(frame.yaw1);
    const auto sine1 = binding_sin(frame.yaw1);
    const float s0 = round_float(sine0), c1 = round_float(cosine1), s1 = round_float(sine1);
    const float n0 = round_float(-sine0), n1 = round_float(-sine1);
    const XY origin0{round_float(frame.x0), round_float(frame.y0)};
    const XY origin1{round_float(frame.x1), round_float(frame.y1)};
    const XY start{
        round_float(origin0.x + static_cast<long double>(n0) * edge.lateral0),
        round_float(origin0.y + static_cast<long double>(round_float(static_cast<long double>(c0) * edge.lateral0))),
    };
    const XY finish{
        round_float(origin1.x + static_cast<long double>(round_float(static_cast<long double>(n1) * edge.lateral1))),
        round_float(origin1.y + cosine1 * edge.lateral1),
    };
    patch.w[0] = patch.w[1] = patch.w[2] = patch.w[3] = 0.0f;
    patch.w[4] = 1.0f;
    const float z0 = round_float(edge.height0), z1 = round_float(edge.height1);
    patch.x[4] = start.x;
    patch.y[4] = start.y;
    patch.corners[0] = {start.x, start.y, z0, 1.0f};
    patch.corners[3] = {finish.x, finish.y, z1, 1.0f};
    long double left_derivative, right_derivative;
    if (!frame.curved || edge.flat) {
        patch.x[0] = patch.x[1] = patch.x[2] = 0.0f;
        patch.y[0] = patch.y[1] = patch.y[2] = 0.0f;
        patch.x[3] = round_float(static_cast<long double>(finish.x) - start.x);
        patch.y[3] = round_float(static_cast<long double>(finish.y) - start.y);
        patch.corners[1] = patch.corners[0];
        patch.corners[2] = patch.corners[3];
        const auto chord = distance_xy(round_float(static_cast<long double>(origin0.x) - origin1.x),
                                       round_float(static_cast<long double>(origin0.y) - origin1.y));
        left_derivative = chord * edge.slope0;
        right_derivative = chord * edge.slope1;
    } else {
        const XY other_start{
            round_float(origin0.x + static_cast<long double>(n0) * edge.lateral1),
            round_float(origin0.y + static_cast<long double>(round_float(static_cast<long double>(c0) * edge.lateral1))),
        };
        const XY other_finish{
            round_float(origin1.x + static_cast<long double>(n1) * edge.lateral0),
            round_float(origin1.y + static_cast<long double>(round_float(cosine1 * edge.lateral0))),
        };
        constexpr double pi = 3.141592653587892, circle = 6.283185307175784;
        auto sweep = magnitude(static_cast<long double>(frame.yaw1) - frame.yaw0);
        if (sweep > pi) sweep = circle - sweep;
        const auto half = 0.5L * sweep;
        const auto half_sine = magnitude(binding_sin(half));
        const auto bend = 1.0L - magnitude(binding_cos(round_double(half)));
        const double chord0 = round_double(distance_xy(static_cast<long double>(other_finish.x) - start.x,
                                                       static_cast<long double>(other_finish.y) - start.y));
        const double chord1 = round_double(distance_xy(static_cast<long double>(finish.x) - other_start.x,
                                                       static_cast<long double>(finish.y) - other_start.y));
        const auto divisor = (half_sine * half_sine) * 3.0L;
        const auto handle0 = (bend * chord0 + bend * chord0) / divisor;
        const auto handle1 = (bend * chord1 + bend * chord1) / divisor;

        const auto first_x = start.x + static_cast<long double>(c0) * handle0;
        const auto first_y = round_float(start.y + static_cast<long double>(round_float(s0 * handle0)));
        const auto second_x = round_float(other_finish.x - c1 * handle0);
        const auto second_y = round_float(other_finish.y - static_cast<long double>(round_float(s1 * handle0)));
        const auto last_first_x = round_float(other_start.x + c0 * handle1);
        const auto last_first_y = other_start.y + s0 * handle1;
        const auto last_second_x = round_float(finish.x - c1 * handle1);
        const auto last_second_y = round_float(finish.y - s1 * handle1);

        auto coefficients = [](float a, long double b, float c, float d, bool round_a, bool round_b, bool round_c) {
            const long double ta = round_a ? round_float(3.0L * a) : 3.0L * a;
            const long double tb = round_b ? round_float(3.0L * b) : 3.0L * b;
            const long double tc = round_c ? round_float(3.0L * c) : 3.0L * c;
            struct Polynomial { long double cubic, square, linear; };
            return Polynomial{((tb - a) - tc) + d, (ta - 6.0L * b) + tc, tb - ta};
        };
        const auto ax = coefficients(start.x, first_x, second_x, other_finish.x, true, false, true);
        const auto ay = coefficients(start.y, first_y, second_y, other_finish.y, false, true, true);
        const auto bx = coefficients(other_start.x, last_first_x, last_second_x, finish.x, true, false, false);
        const auto by = coefficients(other_start.y, last_first_y, last_second_y, finish.y, false, false, true);
        auto difference = [](float (&result)[5], auto a, auto b, float a0, float b0, bool round_linear) {
            const auto cubic = round_float(a.cubic), square = round_float(a.square), linear = round_float(a.linear);
            result[0] = round_float(static_cast<long double>(round_float(b.cubic)) - cubic);
            result[1] = round_float((static_cast<long double>(round_float(b.square)) + cubic) - square);
            result[2] = round_float(((round_linear ? round_float(b.linear) : b.linear) + square) - linear);
            result[3] = round_float((static_cast<long double>(b0) + linear) - a0);
        };
        difference(patch.x, ax, bx, start.x, other_start.x, false);
        difference(patch.y, ay, by, start.y, other_start.y, true);
        patch.corners[1] = {round_float(first_x), first_y,
                            round_float(edge.height0 + handle0 * edge.slope0), 1.0f};
        patch.corners[2] = {last_second_x, last_second_y,
                            round_float(edge.height1 - handle1 * edge.slope1), 1.0f};
        const auto inverse = 1.0L / (half_sine + half_sine);
        left_derivative = (chord0 * inverse * sweep) * edge.slope0;
        right_derivative = (inverse * chord1 * sweep) * edge.slope1;
    }
    const double rounded_left = round_double(left_derivative);
    const auto drop = static_cast<long double>(edge.height0) - edge.height1;
    const auto rise = static_cast<long double>(edge.height1) - edge.height0;
    patch.z[0] = 0.0f;
    patch.z[1] = round_float((rounded_left + right_derivative) + (drop + drop));
    patch.z[2] = round_float(rise * 3.0L - ((rounded_left + static_cast<long double>(rounded_left)) + right_derivative));
    patch.z[3] = round_float(rounded_left);
    patch.z[4] = z0;
}

double lateral_fraction(double target, float left, float right) {
    const auto span = static_cast<long double>(right) - left;
    return span < 1.0e-15 ? 0.0 : round_double((static_cast<long double>(target) - left) / span);
}

void set_uv_1001e450(SegmentPatch::Channel& channel, const double* corners, double first, double last) {
    if (!corners) {
        channel = {};
        return;
    }
    const auto origin = static_cast<long double>(first) * corners[3] + (1.0L - first) * corners[0];
    channel.origin = round_float(origin);
    channel.delta = round_float((static_cast<long double>(last) * corners[2] + (1.0L - last) * corners[1]) - origin);
}

void set_patch_uv(SegmentPatch& patch, const void* first_profile, const void* second_profile,
                  double first_start, double first_end, double second_start, double second_end) {
    constexpr unsigned channels[]{0x40, 0x40, 0x10, 0x30, 0x50, 0x60};
    const void* profiles[]{first_profile, second_profile};
    const double start[]{first_start, second_start}, end[]{first_end, second_end};
    for (unsigned group = 0; group < 6; ++group) {
        for (unsigned side = 0; side < 2; ++side) {
            for (unsigned component = 0; component < 2; ++component) {
                const auto* uv = profiles[side]
                    ? read_at<const double*>(profiles[side], channels[group] + component * 4) : nullptr;
                set_uv_1001e450(patch.uv[group][side][component], uv, start[side], end[side]);
            }
        }
    }
}

SegmentEdge boundary_edge(const SegmentBoundary& boundary, long double lift0, long double lift1, bool tangent) {
    return {boundary.lateral[0], tangent ? boundary.height0 : round_double(lift0 + boundary.height0),
            tangent ? round_double(binding_tan(boundary.bank0)) : boundary.bank0,
            boundary.lateral[1], tangent ? boundary.height1 : round_double(lift1 + boundary.height1),
            tangent ? round_double(binding_tan(boundary.bank1)) : boundary.bank1, boundary.flat != 0};
}

void extend_curved_uv_1001e4b0(CurvedPatch& curve) {
    const float span = round_float(static_cast<long double>(curve.last) - curve.first);
    for (unsigned side = 0; side < 2; ++side) {
        for (auto& group : curve.patch.uv) {
            auto& uv = group[side][0];
            const auto end = static_cast<long double>(uv.origin) + uv.delta;
            const auto delta = round_float(end - uv.origin);
            const auto first = end - (static_cast<long double>(curve.last) / span) * delta;
            const auto last = ((1.0L - curve.first) / span) * delta + uv.origin;
            uv.origin = round_float(first);
            uv.delta = round_float(last - first);
        }
    }
}

void prepare_patch(SegmentPatch& patch, std::uint8_t kind, double cross0, double cross1) {
    patch.table = patch_table_100353a8;
    patch.kind = kind;
    patch.lateral0 = round_float(cross0);
    patch.lateral1 = round_float(cross1);
    for (auto& point : patch.corners) point = {0.0f, 0.0f, 0.0f, 1.0f};
}

void build_planar_patch_1001cf60(SegmentPatch& patch, std::uint8_t kind, double cross0, double cross1,
                                const SegmentFrame& frame, const void* first_profile, const void* second_profile,
                                const SegmentBoundary& left, const SegmentBoundary& right,
                                double lift0, double lift1, bool rotate) {
    prepare_patch(patch, kind, cross0, cross1);
    auto adjustment0 = static_cast<long double>(lift0), adjustment1 = static_cast<long double>(lift1);
    if ((lift0 != 0.0 || lift1 != 0.0) && rotate) {
        const auto angle0 = binding_atan(static_cast<long double>(left.height0) - right.height0,
                                        static_cast<long double>(left.lateral[0]) - right.lateral[0]);
        const auto angle1 = binding_atan(static_cast<long double>(left.height1) - right.height1,
                                        static_cast<long double>(left.lateral[1]) - right.lateral[1]);
        cross0 = round_double(binding_sin(angle0) * lift0 + cross0);
        cross1 = round_double(binding_sin(angle1) * lift1 + cross1);
        adjustment0 = magnitude(binding_cos(angle0)) * lift0;
        adjustment1 = magnitude(binding_cos(angle1)) * lift1;
        lift0 = round_double(adjustment0);
        lift1 = round_double(adjustment1);
    }

    const double a = lateral_fraction(cross0, left.lateral[0], right.lateral[0]);
    const auto span = static_cast<long double>(right.lateral[1]) - left.lateral[1];
    const auto b = span < 1.0e-15 ? 0.0L : (static_cast<long double>(cross1) - left.lateral[1]) / span;
    const auto reverse_a = 1.0L - a, reverse_b = 1.0L - b;
    double start_z[4], end_z[4];
    sample_patch_1001dd20(patch, frame, boundary_edge(left, adjustment0, adjustment1, false));
    const float left_z[]{patch.z[1], patch.z[2], patch.z[3], patch.z[4]};
    sample_patch_1001dd20(patch, frame, boundary_edge(right, lift0, lift1, false));
    for (unsigned i = 0; i < 4; ++i) {
        start_z[i] = round_double(patch.z[i + 1] * static_cast<long double>(a) + left_z[i] * reverse_a);
        end_z[i] = round_double(patch.z[i + 1] * b + left_z[i] * reverse_b);
    }

    const SegmentEdge edge{
        cross0, round_double(round_double(right.height0 * static_cast<long double>(a) + left.height0 * reverse_a) +
                             static_cast<long double>(lift0)),
        round_double(binding_tan(right.bank0) * a + binding_tan(left.bank0) * reverse_a),
        cross1, round_double(round_double(right.height1 * b + left.height1 * reverse_b) +
                             static_cast<long double>(lift1)),
        round_double(binding_tan(right.bank1) * b + binding_tan(left.bank1) * reverse_b), kind != 0,
    };
    sample_patch_1001dd20(patch, frame, edge);
    patch.z[0] = round_float(static_cast<long double>(end_z[0]) - start_z[0]);
    for (unsigned i = 1; i < 4; ++i)
        patch.z[i] = round_float((static_cast<long double>(end_z[i]) - start_z[i]) + start_z[i - 1]);
    patch.z[4] = round_float(start_z[3]);
    set_patch_uv(patch, second_profile, first_profile, 0.0, 0.0, 1.0, 1.0);
}

// 1001E530. A missing archive channel leaves the corresponding storage alone.
void copy_pair_channels(MeshPair& pair, const void* profile, unsigned side) {
    constexpr struct { unsigned archive_offset, output_offset; } channels[]{
        {0x10, 0x58}, {0x14, 0x158}, {0x50, 0x98}, {0x54, 0x198},
        {0x60, 0xb8}, {0x64, 0x1b8}, {0x30, 0x78}, {0x34, 0x178},
    };
    auto* const bytes = reinterpret_cast<Byte*>(&pair);
    for (const auto channel : channels) {
        const auto* const source = read_at<const double*>(profile, channel.archive_offset);
        if (!source) continue;
        for (unsigned i = 0; i < 4; ++i)
            binding_store_float(bytes + channel.output_offset + side * 0x10 + i * 4, source[i]);
    }
}
} // namespace

extern "C" void* __fastcall rendserv_segment_patch_construct_1001cf60(
    void* storage, void*, std::uint8_t kind, double cross0, double cross1, void* frame,
    void* first_profile, void* second_profile, void* first_boundary, void* second_boundary,
    double lift0, double lift1, bool rotate) {
    auto& patch = *::new (storage) SegmentPatch;
    build_planar_patch_1001cf60(patch, kind, cross0, cross1, *static_cast<const SegmentFrame*>(frame),
                              first_profile, second_profile, *static_cast<const SegmentBoundary*>(first_boundary),
                              *static_cast<const SegmentBoundary*>(second_boundary), lift0, lift1, rotate);
    return storage;
}

extern "C" void* __fastcall rendserv_segment_boundary_patch_construct_1001d750(
    void* storage, void*, std::uint8_t kind, void* boundary, void* frame,
    void* profile, void* first_boundary, void* second_boundary) {
    auto& patch = *::new (storage) SegmentPatch;
    const auto& edge = *static_cast<const SegmentBoundary*>(boundary);
    const auto& left = *static_cast<const SegmentBoundary*>(first_boundary);
    const auto& right = *static_cast<const SegmentBoundary*>(second_boundary);
    prepare_patch(patch, kind, edge.lateral[0], edge.lateral[1]);
    const auto start = lateral_fraction(edge.lateral[0], left.lateral[0], right.lateral[0]);
    const auto end = lateral_fraction(edge.lateral[1], left.lateral[1], right.lateral[1]);
    sample_patch_1001dd20(patch, *static_cast<const SegmentFrame*>(frame), boundary_edge(edge, 0, 0, true));
    set_patch_uv(patch, profile, profile, start, end, start, end);
    return storage;
}

extern "C" void* __fastcall rendserv_segment_curved_patch_construct_1001ce90(
    void* storage, void*, double first, double last, std::uint8_t kind,
    double cross0, double cross1, void* frame, void* first_profile, void* second_profile,
    void* first_boundary, void* second_boundary, double lift0, double lift1, bool rotate) {
    auto& curve = *::new (storage) CurvedPatch;
    build_planar_patch_1001cf60(curve.patch, kind, cross0, cross1, *static_cast<const SegmentFrame*>(frame),
                              first_profile, second_profile, *static_cast<const SegmentBoundary*>(first_boundary),
                              *static_cast<const SegmentBoundary*>(second_boundary), lift0, lift1, rotate);
    curve.patch.table = curved_table_10035390;
    curve.first = round_float(first);
    curve.last = round_float(last);
    // The base constructor fills six groups; the adjustment reads eight.
    for (unsigned i = 6; i < 8; ++i)
        for (auto& side : curve.patch.uv[i]) side[0] = {};
    extend_curved_uv_1001e4b0(curve);
    return storage;
}

extern "C" void* __fastcall rendserv_segment_pair_construct_1001e530(
    void* storage, void*, RendservRefCounted* first, RendservRefCounted* second,
    void* left_start, void* right_start, void* left_end, void* right_end,
    void* first_profile, void* second_profile) {
    auto& pair = *::new (storage) MeshPair;
    pair.materials[1] = second;
    pair.patches[0] = left_start;
    pair.patches[1] = right_start;
    pair.patches[2] = left_end;
    pair.materials[0] = first;
    pair.patches[3] = right_end;
    if (first && first_profile) copy_pair_channels(pair, first_profile, 0);
    if (second && second_profile) copy_pair_channels(pair, second_profile, 1);
    return &pair;
}
} // namespace nr::graphics
