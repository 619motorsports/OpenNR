#include "track_coordinates.h"
#include "track_initialization.h"
#include "core/recorded_model_activation.h"
#include "core/session_model_geometry.h"
#include "core/x87_trig.h"
#include "menus/audio_buffer_layout.h"
#include "menus/audio_tick.h"
#include "menus/sound_curves.h"
#include "core/x87_integer.h"

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_TRACK_SURFACE)
namespace nr2003::server {
using nr::physics::track_five_006ea514;
using nr::physics::track_one_006e97d8;
using nr::physics::track_surface_noise_006f41d8;
using nr::physics::track_zero_006ea454;
extern float track_surface_resolution_00bb9610;
float track_surface_scale_0074b3d4 = 1.0f;
extern float track_length_00bac988;
extern std::int32_t track_segment_count_00bac990;
extern std::uint8_t* track_segments_00bce7a4;
std::uint32_t __cdecl transform_replay_vector_005f6830(float*, const float*, const float*);
#else
namespace nr::physics {
#endif
namespace {
using Word = std::uint32_t;
using Signed = std::int32_t;

struct SurfaceRecord {
    std::uintptr_t address;
    SurfaceRecord operator+(Word offset) const { return {address + offset}; }
    SurfaceRecord pointer(Word offset) const { return {number<Word>(offset)}; }
    template<class Scalar = float> const volatile Scalar& field(Word offset) const {
        return *reinterpret_cast<const volatile Scalar*>(address + offset);
    }
    template<class Scalar = float> Scalar number(Word offset) const {
        return field<Scalar>(offset);
    }
};

__forceinline unsigned compare(long double left, float right) {
    unsigned short flags;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(flags) : "t"(left), "m"(right) : "st");
    return flags;
}

__forceinline bool above(long double left, float right) {
    return (compare(left, right) & 0x4100u) == 0;
}

struct Edge { SurfaceRecord record; bool interpolate; };

template<Word Stride>
__forceinline Edge select_edge(SurfaceRecord first, Signed count, const volatile float& progress,
                               const volatile float& lateral, volatile float& threshold) {
    for (Signed index = count - 1; index >= 0; --index) {
        const auto row = first + Stride * index;
        threshold = static_cast<float>(static_cast<long double>(progress) * row.number(8) + row.number(0));
        if (above(lateral, threshold)) return {row, index != count - 1};
    }
    return {first, false};
}
}

#if defined(NR2003_SERVER_TRACK_SURFACE)
// Server 005139BA..00513C32 uses its own scale and resolution.
__declspec(noinline) void __cdecl adjust_track_surface_005139ba(void*, Word, float, float, float, float*, float*) {
    const auto& resolution = static_cast<const volatile float&>(track_surface_resolution_00bb9610);
    const auto& scale = static_cast<const volatile float&>(track_surface_scale_0074b3d4);
#else
// Main 00513EAA..00514122: curve and noise materials share the height output.
__declspec(noinline) void __cdecl adjust_track_surface_00513eaa(void*, Word, float, float, float, float*, float*) {
    const auto& resolution = static_cast<const volatile float&>(track_surface_resolution_00bba5a0);
    const auto& scale = static_cast<const volatile float&>(track_surface_scale_0074c36c);
#endif
    auto* const home = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    auto* const value = reinterpret_cast<volatile float*>(home);
    const Word material = home[1];
    if (material - 1 > 7) return;

    if (material > 4) {
        value[4] = static_cast<float>(static_cast<long double>(value[2]) * track_five_006ea514);
        nr2003::core::binding_store_rounded_integer(home[2], value[4]);
        value[4] = static_cast<float>(static_cast<long double>(value[3]) * track_five_006ea514);
        nr2003::core::binding_store_rounded_integer(home[3], value[4]);
        const Word row = home[2] & 15;
        const Word column = home[3] & 15;
        const long double gain = scale;
        const auto* const noise = static_cast<const volatile Word*>(track_surface_noise_006f41d8);
        auto* const height = reinterpret_cast<volatile float*>(home[5]);
        const float sample = __builtin_bit_cast(float, noise[16 * row + column]);
        *height = static_cast<float>(gain * sample + *height);
        return;
    }

    const SurfaceRecord segment{home[0]};
    auto& progress = value[4];
    const auto& lateral = value[3];
    long double correction = track_zero_006ea454;
    if (segment.number<Signed>(0x1540) > 0) {
        value[2] = static_cast<float>(static_cast<long double>(resolution) * value[2]);
        nr2003::core::binding_store_rounded_integer(home[1], value[2]);
        auto index = static_cast<Signed>(home[1] - segment.number<Word>(0x1538));
        if (index < 0) index = 0;
        const auto samples = segment.number<Signed>(0x153c);
        if (index >= samples) index = static_cast<Signed>(static_cast<Word>(samples) - 1);
        if ((compare(progress, track_zero_006ea454) & 0x0500u) == 0x0100u) home[4] = 0;
        else if (above(progress, track_one_006e97d8)) home[4] = 0x3f800000u;

        const auto count = segment.number<Signed>(0x1540);
        *reinterpret_cast<volatile std::uint8_t*>(home + 2) = 0;
        const auto first = segment.pointer(0x1544);
        const auto edge = count == 1 ? Edge{first, false} : select_edge<20>(first, count, progress, lateral, value[1]);
        if (edge.interpolate) {
            const long double distance = static_cast<long double>(lateral) - value[1];
            const long double width = static_cast<long double>(progress) * edge.record.number(12) + edge.record.number(4);
            const auto sample = edge.record.pointer(16) + 8u * index;
            correction = distance / width * sample.number(4) + sample.number(0);
        } else {
            correction = (edge.record.pointer(16) + 8u * index).number(0);
        }
    }

    if (const auto count = segment.number<Signed>(0x1548); count > 0) {
        const auto first = segment.pointer(0x154c);
        const auto edge = count == 1 ? Edge{first, false} : select_edge<32>(first, count, progress, lateral, value[2]);
        long double factor;
        if (edge.interpolate) {
            const long double distance = static_cast<long double>(lateral) - value[2];
            const long double width = static_cast<long double>(progress) * edge.record.number(12) + edge.record.number(4);
            long double fraction = distance / width;
            // Keep space for four live caller values on the x87 stack.
            __asm__ volatile("" : "+t"(fraction));
            const long double delta = static_cast<long double>(progress) * edge.record.number(28) + edge.record.number(20);
            factor = fraction * delta + static_cast<long double>(progress) * edge.record.number(24);
        } else {
            factor = static_cast<long double>(progress) * edge.record.number(24);
        }
        correction *= factor + edge.record.number(16);
    }
    const long double gain = scale;
    auto* const height = reinterpret_cast<volatile float*>(home[5]);
    *height = static_cast<float>(gain * correction + *height);
}

namespace {
using nr::physics::TrackSurfaceFrame;
using nr::physics::TrackSurfacePoint;
using namespace nr2003::core;

constexpr Word segment_stride = 0x1550;
constexpr Word material_stride = 0x24;
constexpr Word band_stride = 0x48;

__forceinline const volatile float& float_word(const Word& word) {
    return *reinterpret_cast<const volatile float*>(&word);
}

#if defined(NR2003_SERVER_TRACK_SURFACE)
auto* volatile& sampler_segments = track_segments_00bce7a4;
const volatile Signed& sampler_count = track_segment_count_00bac990;
const volatile float& sampler_length = track_length_00bac988;
const auto& sampler_negative_one = model_bank_property_detail::bank_negative_one_006e94a8;
__forceinline const volatile float& sampler_one() { return float_word(session_one_006e87d8); }
__forceinline const volatile float& sampler_zero() { return float_word(session_zero_006e9454); }
__forceinline const volatile float& sampler_half() { return float_word(session_half_006e944c); }
constexpr auto sampler_transform = transform_replay_vector_005f6830;
#define SAMPLER_ADJUST adjust_track_surface_005139ba
#else
auto* volatile& sampler_segments = track_segments_00bcf734;
const volatile Signed& sampler_count = track_segment_count_00bad920;
const volatile float& sampler_length = track_length_value_00bad918;
const auto& sampler_negative_one = nr2003::menus::exponential_curve_negative_one_006ea4a8;
__forceinline const volatile float& sampler_one() { return track_one_006e97d8; }
__forceinline const volatile float& sampler_zero() { return track_zero_006ea454; }
__forceinline const volatile float& sampler_half() { return track_half_006ea44c; }
constexpr auto sampler_transform = nr2003::menus::transform_audio_voice_vector_005f6d20;
#define SAMPLER_ADJUST adjust_track_surface_00513eaa
#endif

__forceinline volatile Word& raw_float(float& value) {
    return reinterpret_cast<volatile Word&>(value);
}

// Keep the destination and source order, including when both carry a NaN.
__forceinline long double sum_pop(long double destination, long double source) {
    __asm__ volatile("faddp %%st, %%st(1)" : "=t"(source) : "0"(source), "u"(destination) : "st(1)");
    return source;
}

__forceinline long double difference_pop(long double destination, long double source) {
    __asm__ volatile("fsubrp %%st, %%st(1)" : "=t"(source) : "0"(source), "u"(destination) : "st(1)");
    return source;
}

__forceinline long double product_pop(long double destination, long double source) {
    __asm__ volatile("fmulp %%st, %%st(1)" : "=t"(source) : "0"(source), "u"(destination) : "st(1)");
    return source;
}

__forceinline long double reciprocal(long double denominator) {
    __asm__ volatile("fdivrs %1" : "+t"(denominator) : "m"(sampler_one()));
    return denominator;
}

__forceinline long double opposite(long double value) {
    __asm__ volatile("fchs" : "+t"(value));
    return value;
}

__forceinline long double square(long double value) {
    __asm__ volatile("fmul %%st, %%st" : "+t"(value));
    return value;
}

__forceinline X87Order compare_live(long double left, const volatile float& right) {
    unsigned short flags;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(flags) : "t"(left), "m"(right));
    return static_cast<X87Order>(flags & 0x4500u);
}

__forceinline bool greater_than_end(long double distance, long double end) {
    unsigned short flags;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(flags) : "t"(distance), "u"(end) : "st", "st(1)");
    return (flags & 0x4100u) == 0;
}

__forceinline long double product(const volatile float& left, const volatile float& right) {
    return binding_multiply_float(binding_load_float(left), right);
}

template<unsigned Axis>
__forceinline void project_axis(float& result, const volatile TrackSurfaceFrame& frame) {
    if constexpr (Axis == 1) {
        const auto x = product(frame.tangent_x, frame.basis[Axis]);
        const auto y = product(frame.basis[Axis + 3], frame.tangent_y);
        binding_store_float(&result, sum_pop(x, y));
    } else {
        const auto y = product(frame.basis[Axis + 3], frame.tangent_y);
        const auto x = product(frame.basis[Axis], frame.tangent_x);
        binding_store_float(&result, sum_pop(y, x));
    }
}

template<unsigned Axis>
__forceinline void lateral_axis(float& result, const volatile TrackSurfaceFrame& frame) {
    const auto y = Axis == 1 ? product(frame.tangent_x, frame.basis[Axis + 3])
                             : product(frame.basis[Axis + 3], frame.tangent_x);
    const auto x = product(frame.basis[Axis], frame.tangent_y);
    binding_store_float(&result, difference_pop(y, x));
}

__forceinline void finish_projection(float& result, long double z, long double x,
                                     const float (&axis)[3], const TrackSurfacePoint& q,
                                     const volatile float& origin) {
    const auto zx = sum_pop(z, x);
    const auto y = product(axis[1], q.y);
    binding_store_float(&result, binding_add_float(sum_pop(zx, y), origin));
}

__forceinline long double segment_distance(SurfaceRecord segment, const float& progress) {
    return binding_add_float(product(progress, segment.field(8)), segment.field(4));
}

__forceinline SurfaceRecord locate_sample_segment(SurfaceRecord row, std::uintptr_t base, Signed count,
                                                 float& progress, float& distance_word) {
    auto distance = segment_distance(row, progress);
    binding_copy_float(&distance_word, distance);
    if (binding_compare_float(binding_load_float(progress), sampler_one()) == X87Order::greater) {
        binding_copy_float(&distance_word, distance);
        auto end = binding_add_float(binding_load_float(row.field(4)), row.field(8));
        if (greater_than_end(distance, end)) {
            const auto limit = base + static_cast<Word>(count) * segment_stride;
            do {
                row = row + segment_stride;
                if (row.address >= limit) {
                    distance = binding_subtract_float(distance, sampler_length);
                    row = {base};
                }
                end = binding_add_float(binding_load_float(row.field(8)), row.field(4));
            } while (greater_than_end(distance, end));
            binding_copy_float(&distance_word, distance);
        }
        binding_store_float(&progress, binding_multiply_float(binding_subtract_float(distance, row.field(4)), row.field(0xc)));
    }
    if (binding_compare_float(binding_load_float(progress), sampler_zero()) == X87Order::less) {
        distance = segment_distance(row, progress);
        unsigned short flags;
        __asm__ volatile("fcoms %3; fsts %1; fnstsw %%ax"
            : "=a"(flags), "=m"(distance_word) : "t"(distance), "m"(row.field(4)));
        if ((flags & 0x0500u) == 0x0100u) {
            do {
                row = row + -segment_stride;
                if (row.address < base) {
                    distance = binding_add_float(distance, sampler_length);
                    row = {base + static_cast<Word>(count) * segment_stride - segment_stride};
                }
            } while (compare_live(distance, row.field(4)) == X87Order::less);
            binding_copy_float(&distance_word, distance);
        }
        binding_store_float(&progress, binding_multiply_float(binding_subtract_float(distance, row.field(4)), row.field(0xc)));
    }
    return row;
}

__forceinline bool advance_material(SurfaceRecord edge, const float& world_x, const float& world_y,
                                    const float& progress, const float& lateral) {
    long double gap;
    if (edge.number<Word>(8) != 0) {
        const auto x = binding_multiply_float(binding_subtract_float(binding_load_float(world_x), edge.field(0x14)), edge.field(0x20));
        const auto y = binding_multiply_float(binding_subtract_float(binding_load_float(world_y), edge.field(0x18)), edge.field(0x1c));
        gap = difference_pop(x, y);
    } else {
        gap = binding_subtract_float(binding_add_float(product(progress, edge.field(0x10)), edge.field(0xc)), lateral);
    }
    // The material walk tests C0 alone: unordered advances too.
    return (static_cast<unsigned>(binding_compare_float(gap, sampler_zero())) & 0x0100u) != 0;
}

__forceinline long double band_edge(SurfaceRecord band, const float& progress) {
    return binding_add_float(product(progress, band.field(4)), band.field(0));
}

__forceinline long double band_quadratic(SurfaceRecord band, Word offset, Word constant, const float& progress) {
    const auto value = binding_add_float(product(progress, band.field(offset)), band.field(offset + 4));
    return binding_add_float(binding_multiply_float(value, progress), band.field(constant));
}

__forceinline long double band_cubic(SurfaceRecord band, Word offset, const float& progress) {
    const auto value = band_quadratic(band, offset, offset + 8, progress);
    return binding_add_float(binding_multiply_float(value, progress), band.field(offset + 12));
}

__forceinline long double normal_inverse(const float& squared_length) {
    const Word seed = (0xbe7ffffdu - reinterpret_cast<const volatile Word&>(squared_length)) >> 1;
    long double inverse;
    // First correction squares the float seed before multiplying by half-length;
    // the next three multiply half-length by the live estimate twice.
    __asm__ volatile(
        "flds %[length]; fmuls %[half]; flds %[seed]; fmuls %[seed];\n\t"
        "fmul %%st(1), %%st; fsubrs %[three_halves]; fmuls %[seed];\n\t"
        "fld %%st(1); fmul %%st(1), %%st; fmul %%st(1), %%st; fsubrs %[three_halves]; fmulp %%st, %%st(1);\n\t"
        "fld %%st(1); fmul %%st(1), %%st; fmul %%st(1), %%st; fsubrs %[three_halves]; fmulp %%st, %%st(1);\n\t"
        "fxch %%st(1); fmul %%st(1), %%st; fmul %%st(1), %%st; fsubrs %[three_halves];\n\t"
        "fmul %%st(1), %%st; fxch %%st(1); fstp %%st(0)"
        : "=t"(inverse)
        : [length] "m"(squared_length), [half] "m"(sampler_half()), [seed] "m"(seed),
          [three_halves] "m"(nr::physics::track_three_halves_006ea494)
        : "st(1)", "st(2)");
    return inverse;
}

__forceinline void sample_normal(TrackSurfacePoint& normal, const volatile TrackSurfaceFrame& frame,
                                 SurfaceRecord row, SurfaceRecord band, const float& progress,
                                 const float& lateral, const float& inv_width, const float& fraction) {
    const auto cross = opposite(binding_multiply_float(band_cubic(band, 0x30, progress), inv_width));
    const auto scale = row.number<Word>(0) == 1 ? binding_load_float(row.field(0xc)) :
        reciprocal(binding_multiply_float(binding_subtract_float(binding_load_float(row.field(0x44)), lateral), row.field(0x50)));
    const auto slope_delta = binding_multiply_float(band_quadratic(band, 0x40, 0x38, progress), fraction);
    const auto slope = band_quadratic(band, 0x28, 0x20, progress);
    const auto blend = sum_pop(slope_delta, slope);
    const auto shift = binding_add_float(product(fraction, band.field(0xc)), band.field(4));
    const auto along = opposite(product_pop(scale, sum_pop(blend, product_pop(shift, cross))));

    const auto along_x = binding_multiply_float(along, frame.tangent_x);
    const auto cross_x = binding_multiply_float(cross, frame.tangent_y);
    binding_store_float(&normal.x, difference_pop(along_x, cross_x));
    const auto along_y = binding_multiply_float(along, frame.tangent_y);
    const auto cross_y = binding_multiply_float(cross, frame.tangent_x);
    const auto raw_y = sum_pop(along_y, cross_y);
    binding_copy_float(&normal.y, raw_y);
    const auto raw_x = binding_load_float(normal.x);
    const auto yy = square(raw_y);
    const auto xx = square(raw_x);
    float squared_length;
    binding_store_float(&squared_length, binding_add_float(sum_pop(yy, xx), sampler_one()));
    const auto inverse = normal_inverse(squared_length);
    binding_store_float(&normal.x, binding_multiply_float(inverse, normal.x));
    binding_store_float(&normal.y, binding_multiply_float(inverse, normal.y));
    binding_store_float(&normal.z, inverse);
}
}

#if defined(NR2003_SERVER_TRACK_SURFACE)
// Server 005161AA..00516847.
__declspec(noinline) Word __cdecl sample_track_surface_005161aa(
#else
// Main 0051669A..00516D37.
__declspec(noinline) Word __cdecl sample_track_surface_0051669a(
#endif
    const TrackSurfaceFrame* frame, Signed count, const TrackSurfacePoint* offsets, TrackSurfacePoint* transformed,
    TrackSurfacePoint* samples, TrackSurfacePoint*, Word* materials) {
    const volatile auto& model = *frame;
    const Word segment_index = model.token & 0x7fffu;
    const auto track_distance = binding_load_float(model.distance);
    const SurfaceRecord seed{reinterpret_cast<std::uintptr_t>(sampler_segments) + segment_index * segment_stride};
    auto local_distance = binding_subtract_float(track_distance, seed.field(4));
    if (compare_live(local_distance, sampler_negative_one) == X87Order::less)
        local_distance = binding_add_float(local_distance, sampler_length);
    const auto initial_progress = binding_multiply_float(local_distance, seed.field(0xc));
    const bool curved = seed.number<Word>(0) == 2;
    float origin_progress;
    binding_store_float(&origin_progress, initial_progress);

    auto curvature = binding_load_float(sampler_one());
    if (curved) {
        float radius;
        binding_store_float(&radius, binding_subtract_float(binding_load_float(seed.field(0x44)), model.lateral));
        raw_float(radius) = raw_float(radius) & 0x7fffffffu;
        curvature = binding_compare_float(binding_load_float(radius), float_word(nr2003::menus::audio_fade_step_006ea4cc))
                    == X87Order::greater
            ? binding_divide_float(binding_load_float(seed.field(0x40)), radius)
            : binding_load_float(float_word(nr::physics::track_constant_006ea478[0]));
    }
    const auto* const hints = reinterpret_cast<const volatile std::uint8_t*>(&model.token);
    float longitudinal[3], lateral_axis_coefficients[3];
    const auto projected_y = product(model.basis[3], model.tangent_y);
    const auto projected_x = product(model.tangent_x, model.basis[0]);
    const Signed band_hint = hints[2];
    const Signed material_hint = hints[3];
    binding_store_float(&longitudinal[0], sum_pop(projected_y, projected_x));
    project_axis<1>(longitudinal[1], model);
    project_axis<2>(longitudinal[2], model);
    lateral_axis<0>(lateral_axis_coefficients[0], model);
    lateral_axis<1>(lateral_axis_coefficients[1], model);
    lateral_axis<2>(lateral_axis_coefficients[2], model);
    curvature = binding_multiply_float(curvature, seed.field(0xc));
    binding_store_float(&longitudinal[0], product_pop(binding_load_float(longitudinal[0]), curvature));
    binding_store_float(&longitudinal[1], product_pop(binding_load_float(longitudinal[1]), curvature));
    binding_store_float(&longitudinal[2], binding_multiply_float(curvature, longitudinal[2]));

    // This is the incoming sixth word itself, not a pointer to a normal or a copy.
    auto* const normal_home = reinterpret_cast<TrackSurfacePoint* volatile*>(
        static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 0x1c);
    for (Signed i = 0; i < count; ++i) {
        auto& world = transformed[i];
        const auto& q = offsets[i];
        sampler_transform(&world.x, frame->basis, &q.x);

        float progress, lateral, distance;
        const auto z = product(longitudinal[2], q.z);
        const auto x = product(longitudinal[0], q.x);
        const auto base = reinterpret_cast<std::uintptr_t>(sampler_segments);
        const Signed segments = sampler_count;
        finish_projection(progress, z, x, longitudinal, q, origin_progress);
        const auto lateral_z = product(lateral_axis_coefficients[2], q.z);
        const auto lateral_x = product(lateral_axis_coefficients[0], q.x);
        finish_projection(lateral, lateral_z, lateral_x, lateral_axis_coefficients, q, model.lateral);
        const auto row = locate_sample_segment(seed, base, segments, progress, distance);

        const auto world_x = binding_add_float(binding_load_float(model.origin.x), world.x);
        const auto world_y = binding_add_float(binding_load_float(model.origin.y), world.y);
        const auto world_z = binding_add_float(binding_load_float(model.origin.z), world.z);
        binding_store_float(&world.x, world_x);
        binding_store_float(&world.y, world_y);
        binding_store_float(&world.z, world_z);

        float plane_x, plane_y;
        raw_float(plane_x) = raw_float(world.x);
        const auto plane_y_extended = binding_load_float(world.y);
        const Signed material_end = row.number<Signed>(0x58);
        binding_store_float(&plane_y, plane_y_extended);
        auto edge = row + (0x578u + material_stride * static_cast<Word>(material_hint < material_end ? material_hint : material_end));
        while (advance_material(edge, plane_x, plane_y, progress, lateral)) edge = edge + material_stride;
        do { edge = edge + -material_stride; } while (!advance_material(edge, plane_x, plane_y, progress, lateral));
        auto& material = static_cast<volatile Word&>(materials[i]);
        material = edge.number<Word>(0);

        const Signed band_end = row.number<Signed>(0x54);
        auto band = row + (0x68u + band_stride * static_cast<Word>(band_hint < band_end ? band_hint : band_end));
        while (binding_compare_float(band_edge(band, progress), lateral) == X87Order::less) band = band + band_stride;
        do { band = band + -band_stride; } while (binding_compare_float(band_edge(band, progress), lateral) == X87Order::greater);

        auto& sample = samples[i];
        float inv_width, fraction;
        const auto width = binding_add_float(product(progress, band.field(0xc)), band.field(8));
        const Word sample_x = raw_float(world.x);
        binding_store_float(&inv_width, reciprocal(width));
        const auto edge_y = band_edge(band, progress);
        raw_float(sample.x) = sample_x;
        const Word sample_y = raw_float(world.y);
        const auto from_edge = binding_subtract_from_float(edge_y, lateral);
        raw_float(sample.y) = sample_y;
        binding_store_float(&fraction, binding_multiply_float(from_edge, inv_width));
        const auto height = band_cubic(band, 0x18, progress);
        const auto delta = binding_multiply_float(band_cubic(band, 0x30, progress), fraction);
        binding_store_float(&sample.z, sum_pop(height, delta));

        // The stock cdecl adjuster receives the f32 spills by raw word copies.
        const Word material_id = material;
        const auto segment_address = row.address;
        auto* const sample_height = &sample.z;
        __asm {
            push normal_home
            push sample_height
            push dword ptr progress
            push dword ptr lateral
            push dword ptr distance
            push material_id
            push segment_address
            call SAMPLER_ADJUST
            add esp, 0x1c
        }
        if (auto* const normals = *normal_home)
            sample_normal(normals[i], model, row, band, progress, lateral, inv_width, fraction);
    }
    return model.token;
}
#undef SAMPLER_ADJUST

#if defined(NR2003_SERVER_TRACK_SURFACE)
// The Server word at 006E9494 is identical to the shared, read-only track constant.
using nr::physics::track_three_halves_006ea494;
#define DISTANCE_SCALE_SEGMENTS track_segments_00bce7a4
#define DISTANCE_SCALE_HALF session_half_006e944c
#define DISTANCE_SCALE_ZERO session_zero_006e9454
// Server [0051696A, 00516A1B).
__declspec(naked) float __cdecl track_surface_distance_scale_0051696a(const TrackSurfaceFrame*) {
#else
#define DISTANCE_SCALE_SEGMENTS track_segments_00bcf734
#define DISTANCE_SCALE_HALF track_half_006ea44c
#define DISTANCE_SCALE_ZERO track_zero_006ea454
// Main [00516E5A, 00516F0B).
__declspec(naked) float __cdecl track_surface_distance_scale_00516e5a(const TrackSurfaceFrame*) {
#endif
    __asm {
        push ecx
        mov edx, dword ptr [esp + 8]
        mov eax, dword ptr [edx + 0x54]
        and eax, 0x7fff
        // Keep the stock register-destination encodings.
        _emit 0x8b // mov ecx, eax
        _emit 0xc8
        shl ecx, 4
        _emit 0x03 // add ecx, eax
        _emit 0xc8
        lea ecx, [ecx + 4*ecx]
        lea eax, [eax + 4*ecx]
        mov ecx, dword ptr [DISTANCE_SCALE_SEGMENTS]
        shl eax, 4
        _emit 0x03 // add eax, ecx
        _emit 0xc1
        cmp dword ptr [eax], 2
        jne not_curved

        fld dword ptr [edx]
        fsub dword ptr [eax + 0x30]
        fld dword ptr [edx + 4]
        fsub dword ptr [eax + 0x34]
        mov edx, 0xbe7ffffd
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        // The rounded squared distance replaces saved ECX. Keep the disp8=0 operands.
        _emit 0xd9 // fstp dword ptr [esp]
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        _emit 0x8b // mov ecx, dword ptr [esp]
        _emit 0x4c
        _emit 0x24
        _emit 0x00
        fstp st(0)
        fstp st(0)
        _emit 0xd9 // fld dword ptr [esp]
        _emit 0x44
        _emit 0x24
        _emit 0x00
        fmul dword ptr [DISTANCE_SCALE_HALF]
        _emit 0x2b // sub edx, ecx
        _emit 0xd1
        shr edx, 1
        // Reinterpret the unsigned seed in the incoming pointer's stack word.
        mov dword ptr [esp + 8], edx
        fld dword ptr [esp + 8]
        fmul dword ptr [esp + 8]
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul dword ptr [esp + 8]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [track_three_halves_006ea494]
        fmulp st(1), st(0)
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(2)
        fsubr dword ptr [track_three_halves_006ea494]
        fmulp st(1), st(0)
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(1)
        fmul dword ptr [eax + 0x10]
        fstp st(1)
        pop ecx
        ret

    not_curved:
        fld dword ptr [DISTANCE_SCALE_ZERO]
        pop ecx
        ret
    }
}
#undef DISTANCE_SCALE_SEGMENTS
#undef DISTANCE_SCALE_HALF
#undef DISTANCE_SCALE_ZERO

}

