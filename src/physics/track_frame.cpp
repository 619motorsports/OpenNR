#include "track_frame.h"
#include "track_path_geometry.h"
#include "core/x87_integer.h"
#include "core/x87_trig.h"
#if !defined(NR2003_SERVER_TRACK_FRAME)
#include "core/crt_x87.h"
#endif
#include <atomic>

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error The track frame requires its Clang i386 strict80 compiler rule.
#endif
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
static_assert(sizeof(void*) == 4);

#if defined(NR2003_SERVER_TRACK_FRAME)
namespace nr2003::server {
struct TrackRangeFrame;
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl calculate_track_range_frame_005f5470(
    TrackRangeFrame*, std::uint32_t, std::uint32_t, std::uint32_t);
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
extern volatile std::int32_t crt_fast_math_00f9e23c;
long double __cdecl finish_asin_error_006d6d19(unsigned, std::uint64_t, std::uint16_t, long double);
}
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t track_frame_row_00b8faa0[];
long double __cdecl distance_wrap_0051700a(std::uint32_t)
    __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");

// Main 00414B10 compares the extended sum to the other car's distance.
bool compare_track_progress(const volatile float& left, const volatile float& right, const float& margin) {
    const auto sum = binding_add_float(binding_load_float(margin), right);
    const auto order = binding_compare_float(sum, left);
    return order == X87Order::less;
}
}
#endif

namespace {
std::uint32_t build_groove_samples(const volatile std::int32_t& count,
                                  const float* const volatile& x_components,
                                  const float* const volatile& y_components,
                                  float* magnitudes, float* normalized_x) {
    using nr2003::core::binding_load_float;
    using nr2003::core::binding_store_float;
    constexpr float minimum = 0x1.12e0bep-30f;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto* const xs = x_components;
        const auto* const ys = y_components;
        const auto x = binding_load_float(xs[i]);
        const auto y = binding_load_float(ys[i]);
        const auto y_squared = y * y;
        const auto x_squared = x * x;
        std::uint32_t rounded;
        binding_store_float(&rounded, __builtin_sqrtl(y_squared + x_squared));
        reinterpret_cast<volatile std::uint32_t*>(magnitudes)[i] = rounded;
        const auto magnitude = __builtin_bit_cast(float, rounded);
        if (magnitude < minimum) {
            reinterpret_cast<volatile std::uint32_t*>(normalized_x)[i] = 0;
        } else {
            binding_store_float(normalized_x + i, binding_load_float(x_components[i]) / magnitude);
        }
    }
    return 1;
}

struct RacelinePoint {
    float lateral;
    float curvature;
    std::uint32_t other[5];
};
static_assert(sizeof(RacelinePoint) == 0x1c);

using nr2003::core::binding_add_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::X87Order;

inline long double multiply_float(long double value, const volatile float& factor) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}

inline long double multiply_double(long double value, const double& factor) {
    __asm__ volatile("fmull %1" : "+t"(value) : "m"(factor));
    return value;
}

inline void store_double(volatile double& target, long double value) {
    __asm__ volatile("fstpl %0" : "=m"(target) : "t"(value) : "st");
}

using PathWord = std::uint32_t;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_subtract_float;

struct PathDistanceRow {
    float weighted_distance, distance, speed, field_0c, curvature, lateral, divisor;
};
static_assert(sizeof(PathDistanceRow) == 0x1c && offsetof(PathDistanceRow, weighted_distance) == 0 &&
              offsetof(PathDistanceRow, lateral) == 0x14 && offsetof(PathDistanceRow, divisor) == 0x18);

struct PathDistancePosition { float x, y, z; };
struct PathDistanceFrame {
    PathDistancePosition position;
    PathWord scratch[18];
    PathWord coordinate_hint;
};
static_assert(sizeof(PathDistanceFrame) == 0x58 && offsetof(PathDistanceFrame, coordinate_hint) == 0x54);

inline volatile PathDistanceRow& distance_row(std::uintptr_t path, PathWord row) {
    return *reinterpret_cast<volatile PathDistanceRow*>(path + row * sizeof(PathDistanceRow));
}

inline void publish_path_word(volatile float& field, PathWord value) {
    reinterpret_cast<volatile PathWord&>(field) = value;
}

inline void store_path_float(volatile float& field, long double value) {
    binding_store_float(const_cast<float*>(&field), value);
}

inline PathWord round_path_word(long double value) {
    PathWord word;
    binding_store_float(&word, value);
    return word;
}

#if defined(NR2003_SERVER_TRACK_FRAME)
inline const volatile std::int32_t& path_distance_row_count() {
    return *reinterpret_cast<const volatile std::int32_t*>(
        nr2003::server::server_zero_state_00760000 + (0x00b8eb10 - 0x00760000));
}

inline void sample_path_distance_frame(PathDistanceFrame& frame, PathWord distance, PathWord lateral) {
    nr2003::server::calculate_track_range_frame_005f5470(
        reinterpret_cast<nr2003::server::TrackRangeFrame*>(&frame), distance, lateral, 0);
}
constexpr auto wrap_path_distance = nr2003::server::track_position_wrap_00516b1a;
#else
inline const volatile std::int32_t& path_distance_row_count() {
    return *reinterpret_cast<const volatile std::int32_t*>(nr2003::core::track_frame_row_00b8faa0);
}

inline void sample_path_distance_frame(PathDistanceFrame& frame, PathWord distance, PathWord lateral) {
    nr::physics::calculate_track_frame_005f5960(
        &frame, __builtin_bit_cast(float, distance), __builtin_bit_cast(float, lateral), 0.0f);
}
constexpr auto wrap_path_distance = nr2003::core::distance_wrap_0051700a;
#endif

inline void keep_stack_coordinate_hint(PathDistanceFrame& frame) {
    // The first call on each frame reads the existing stack word. Do not seed it.
    __asm__ volatile("" : "=m"(frame.coordinate_hint));
}

inline long double path_chord(const PathDistancePosition& next, const PathDistancePosition& previous) {
    const auto x = binding_subtract_float(binding_load_float(next.x), previous.x);
    const auto y = binding_subtract_float(binding_load_float(next.y), previous.y);
    const auto z = binding_subtract_float(binding_load_float(next.z), previous.z);
    auto length = (z * z + y * y) + x * x;
    __asm__ volatile("fsqrt" : "+t"(length));
    return length;
}

// Main 0050B8E0 and Server 0050B3F0 share the row layout and x87 spill points.
__forceinline double derive_path_distance(void* receiver, PathWord reference) {
    const auto path = reinterpret_cast<std::uintptr_t>(receiver);
    const auto& row_count = path_distance_row_count();
    PathDistanceFrame first_frame;
    const auto lateral = binding_load_float(distance_row(path, 0).lateral);
    publish_path_word(distance_row(path, 1).weighted_distance, 0);
    const auto initial_lateral = round_path_word(lateral);
    publish_path_word(distance_row(path, 1).distance, 0);
    keep_stack_coordinate_hint(first_frame);
    sample_path_distance_frame(first_frame, 0, initial_lateral);

    auto previous = first_frame.position;
    float elapsed = 0.0f;
    float traveled = 1.0f;
    if (row_count > 1) {
        static const float sample_spacing = 3.0f;
        PathDistanceFrame next_frame;
        keep_stack_coordinate_hint(next_frame);
        std::int32_t row = 1;
        do {
            auto& sample = distance_row(path, static_cast<PathWord>(row));
            auto& next = distance_row(path, static_cast<PathWord>(row) + 1);
            const auto distance = round_path_word(multiply_float(row, sample_spacing));
            const auto wrapped = round_path_word(wrap_path_distance(distance));
            const auto offset = round_path_word(binding_load_float(sample.lateral));
            sample_path_distance_frame(next_frame, wrapped, offset);

            const auto chord = path_chord(next_frame.position, previous);
            const volatile float* divisor = &sample.divisor;
            if (reference != 0) {
                const auto& alternate = distance_row(reference, static_cast<PathWord>(row)).divisor;
                if (binding_compare_float(binding_load_float(sample.speed), alternate) == X87Order::greater)
                    divisor = &alternate;
            }
            const auto increment = chord / binding_load_float(*divisor);
            store_path_float(elapsed, binding_add_float(increment, elapsed));
            const auto elapsed_word = __builtin_bit_cast(PathWord, elapsed);
            const auto total = binding_add_float(chord, traveled);
            publish_path_word(next.weighted_distance, elapsed_word);
            ++row;
            store_path_float(traveled, total);
            publish_path_word(next.distance, __builtin_bit_cast(PathWord, traveled));
            previous = next_frame.position;
        } while (row < row_count);
    }

    const auto closing = path_chord(first_frame.position, previous);
    auto& lap = distance_row(path, 0).distance;
    store_path_float(lap, binding_load_float(traveled) + closing);

    auto count = static_cast<PathWord>(row_count);
    store_path_float(distance_row(path, count + 1).weighted_distance,
                     binding_load_float(distance_row(path, 1).weighted_distance));
    const auto first_seam = binding_load_float(distance_row(path, 2).distance);
    count = static_cast<PathWord>(row_count);
    store_path_float(distance_row(path, count + 1).distance, binding_add_float(first_seam - closing, lap));
    count = static_cast<PathWord>(row_count);
    store_path_float(distance_row(path, count + 2).weighted_distance,
                     binding_load_float(distance_row(path, 2).weighted_distance));
    const auto second_seam = binding_load_float(distance_row(path, 3).distance);
    count = static_cast<PathWord>(row_count);
    store_path_float(distance_row(path, count + 2).distance, binding_add_float(second_seam - closing, lap));

    // The public result is a binary32 accumulator loaded directly into ST0.
    double result;
    __asm__ volatile("flds %1" : "=t"(result) : "m"(elapsed));
    return result;
}

inline X87Order compare_double(long double value, const double& boundary) {
    std::uint16_t status;
    __asm__ volatile("fcoml %2; fnstsw %%ax"
                     : "=a"(status) : "t"(value), "m"(boundary));
    return static_cast<X87Order>(status & 0x4500u);
}

long double raceline_opacity(long double sample, const volatile float& curvature,
                             const volatile float& time_scale) {
    static const double sample_scale = 0x1.08385df1e8838p+7;
    static const double curvature_scale = 0x1.411bacf914c1bp+10;
    static const double zero = 0.0, half = 0.5, one = 1.0, negative_one = -1.0;

    const auto scaled = multiply_double(sample, sample_scale);
    double rounded_sample;
    std::uint16_t status;
    __asm__ volatile("fcoml %3; fstl %1; fnstsw %%ax"
                     : "=a"(status), "=m"(rounded_sample) : "t"(scaled), "m"(zero));
    long double opacity;
    if ((status & 0x4100u) == 0) {
        double rounded_curvature;
        store_double(rounded_curvature, multiply_double(binding_load_float(curvature), curvature_scale));
        float first_time;
        binding_store_float(&first_time, binding_load_float(time_scale));
        auto ratio = multiply_float(binding_load_float(time_scale), first_time);
        __asm__ volatile("fdivrl %1" : "+t"(ratio) : "m"(rounded_curvature));
        const auto weighted = multiply_double(multiply_double(ratio, rounded_sample), rounded_sample);
        opacity = multiply_double(nr2003::core::binding_exp(-weighted), half);
        __asm__ volatile("fsubrl %1" : "+t"(opacity) : "m"(one));
    } else {
        const auto exponent = multiply_double(scaled * scaled, negative_one);
        opacity = multiply_double(nr2003::core::binding_exp(exponent), half);
    }
    if (compare_double(opacity, zero) == X87Order::less) return 0.0L;
    if (compare_double(opacity, one) == X87Order::greater) return 1.0L;
    return opacity;
}

void update_raceline_window(const volatile float& next, float& slot, float& sum) {
    const auto incoming = binding_load_float(next);
    auto difference = binding_load_float(slot);
    __asm__ volatile("fsubr %%st(1), %%st" : "+t"(difference) : "u"(incoming));
    binding_store_float(&sum, binding_add_float(difference, sum));
    binding_store_float(&slot, incoming);
}

std::uint32_t raceline_float_word(const float& source) {
    return reinterpret_cast<const volatile std::uint32_t&>(source);
}

// 005BCA01..005BCC25 / 005BC511..005BC735. The positions and opacity
// columns are native binary64 scalars, not pixels; the MIP loader owns the image.
void encode_raceline_columns(const void* path, const float* samples,
                            double* positions, double* opacity,
                            const volatile std::int32_t& sample_count,
                            const volatile float& time_scale) {
    static const float average = 0x1.24924ap-3f;
    auto count = sample_count;
    const auto* const points = reinterpret_cast<const RacelinePoint*>(
        reinterpret_cast<std::uintptr_t>(path) + 0x14);
    constexpr int window_size = 7;
    float sample_sum = 0.0f, lateral_sum = 0.0f;
    float sample_window[window_size], lateral_window[window_size];
    int leading = 0, oldest = 0;
    if (count > window_size) {
        leading = count - 3;
        for (int slot = 0; slot != window_size; ++slot) {
            reinterpret_cast<std::uint32_t&>(sample_window[slot]) = raceline_float_word(samples[leading]);
            binding_store_float(&sample_sum, binding_add_float(binding_load_float(sample_sum), samples[leading]));
            const auto& lateral = points[leading].lateral;
            binding_store_float(&lateral_window[slot], binding_load_float(lateral));
            count = sample_count;
            binding_store_float(&lateral_sum, binding_add_float(binding_load_float(lateral), lateral_sum));
            if (++leading >= count) leading = 0;
        }
    }
    for (int i = 0; i < count; ++i) {
        long double sample;
        float lateral;
        if (count > window_size) {
            sample = multiply_float(binding_load_float(sample_sum), average);
            binding_store_float(&lateral, multiply_float(binding_load_float(lateral_sum), average));
            update_raceline_window(samples[leading], sample_window[oldest], sample_sum);
            update_raceline_window(points[leading].lateral, lateral_window[oldest], lateral_sum);
            if (++oldest == window_size) oldest = 0;
            if (++leading >= count) leading = 0;
        } else {
            sample = binding_load_float(samples[i]);
            reinterpret_cast<std::uint32_t&>(lateral) = raceline_float_word(points[i].lateral);
        }
        store_double(opacity[i], raceline_opacity(sample, points[leading].curvature, time_scale));
        store_double(positions[i], binding_load_float(lateral));
        count = sample_count;
    }
}

constexpr float groove_zero = 0.0f, groove_one = 1.0f, groove_half = 0.5f;

inline X87Order groove_compare(long double value, const float& boundary) {
    std::uint16_t status;
    __asm__ volatile("fcoms %2; fnstsw %%ax"
                     : "=a"(status) : "t"(value), "m"(boundary));
    return static_cast<X87Order>(status & 0x4500u);
}

inline long double reciprocal(long double value) {
    __asm__ volatile("fdivrs %1" : "+t"(value) : "m"(groove_one));
    return value;
}

// Preserve destination and source order for NaN payloads.
inline long double groove_add_pop(long double destination, long double source) {
    long double result;
    __asm__ volatile("faddp %%st, %%st(1)" : "=t"(result)
                     : "0"(source), "u"(destination) : "st(1)");
    return result;
}

inline long double groove_multiply_pop(long double destination, long double source) {
    long double result;
    __asm__ volatile("fmulp %%st, %%st(1)" : "=t"(result)
                     : "0"(source), "u"(destination) : "st(1)");
    return result;
}

float groove_side(long double gap, float reference, const volatile float& side_reference) {
    constexpr float falloff = 5.0f;
    auto delta = nr2003::core::binding_subtract_float(binding_load_float(reference), side_reference);
    if (groove_compare(delta, groove_zero) == X87Order::less) delta = 0.0L;
    auto factor = binding_load_float(falloff);
    __asm__ volatile("fdivs %1" : "+t"(factor) : "m"(reference));
    auto limit = reciprocal(binding_add_float(groove_multiply_pop(delta, factor), groove_one));
    if (groove_compare(limit, groove_one) == X87Order::greater) limit = 1.0L;
    float width;
    __asm__ volatile("fmul %%st(1), %%st" : "+t"(limit) : "u"(gap));
    binding_store_float(&width, binding_add_float(limit, groove_one));
    if (nr2003::core::binding_compare_float(binding_load_float(width), groove_one) == X87Order::less)
        return groove_one;
    return width;
}

constexpr int controller_sample_count = 130;
constexpr float controller_sample_spacing = 200.0f;
constexpr float controller_response_scale = 0x1.268316p-7f;

inline const volatile float& controller_field(const void* object, unsigned offset) {
    return *reinterpret_cast<const volatile float*>(static_cast<const unsigned char*>(object) + offset);
}

inline long double reverse_subtract_float(long double subtrahend, const volatile float& minuend) {
    __asm__ volatile("fsubrs %1" : "+t"(subtrahend) : "m"(minuend));
    return subtrahend;
}

inline long double divide_float(long double numerator, const volatile float& denominator) {
    __asm__ volatile("fdivs %1" : "+t"(numerator) : "m"(denominator));
    return numerator;
}

inline long double twice(long double value) {
    __asm__ volatile("fadd %%st(0), %%st(0)" : "+t"(value));
    return value;
}

inline void copy_extended_to_float(float& output, long double value) {
    __asm__ volatile("fsts %0" : "=m"(output) : "t"(value));
}

inline float controller_spill(long double value) {
    return __builtin_bit_cast(float, round_path_word(value));
}

// Main 0051A420 / Server 00519F30.
__declspec(noinline) long double controller_response(const void* configuration, float sample) {
    constexpr float load_scale = 0x1.ddd5fcp+15f;
    constexpr float area_scale = 0x1.921fbp-1f;
    constexpr float area_conversion = 0x1.523fe8p-11f;
    constexpr float one_sixth = 0x1.555556p-3f;
    constexpr float ratio_scale = 60.0f;
    constexpr float ratio_bias = 0x1.19999ap+0f;
    constexpr float quadratic_scale = 0x1.12e0bep-30f;
    constexpr float speed_conversion = 0x1.a7bb44p+6f;
    constexpr float response_quadratic = 0x1.5f8588p-21f;
    constexpr float response_linear = 0x1.8f747cp-9f;
    constexpr float response_bias = 0x1.9ed916p+3f;

    auto load = multiply_float(binding_load_float(controller_field(configuration, 0x20)), load_scale);
    __asm__ volatile("fdivrs %1" : "+t"(load) : "m"(controller_field(configuration, 0x1c)));
    const auto diameter = binding_load_float(controller_field(configuration, 0x28));
    auto area = multiply_float(diameter * diameter, area_scale);
    area = multiply_float(area, controller_field(configuration, 0x24));
    area = multiply_float(area, area_conversion);
    const auto scaled_sample = multiply_float(binding_load_float(sample), one_sixth);
    const auto response_input = controller_spill(
        multiply_float(scaled_sample, controller_field(configuration, 0x18)));

    const auto ratio = load / area;
    auto speed_term = multiply_float(ratio * ratio, ratio_scale);
    speed_term = binding_add_float(speed_term, ratio_bias);
    speed_term = multiply_float(speed_term, quadratic_scale);
    speed_term = multiply_float(speed_term, sample);
    speed_term = multiply_float(speed_term, sample);
    speed_term = multiply_float(speed_term, speed_conversion);

    auto response_term = multiply_float(binding_load_float(response_input), response_quadratic);
    response_term = binding_add_float(response_term, response_linear);
    response_term = multiply_float(response_term, response_input);
    response_term = binding_add_float(response_term, response_bias);
    return speed_term + response_term;
}

inline long double scale_controller_response(long double response, const void* configuration) {
    response = multiply_float(response, controller_field(configuration, 0x1c));
    return multiply_float(response, controller_response_scale);
}

struct ControllerPeak { unsigned char bytes[4]; };

inline bool exceeds_controller_peak(long double candidate, const ControllerPeak& peak) {
    std::uint16_t status;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status) : "t"(candidate), "m"(peak));
    return (status & 0x4100u) == 0;
}
} // namespace

#if defined(NR2003_SERVER_TRACK_FRAME)
namespace nr2003::server {
#else
namespace nr2003::core {
#endif

// Main 0051A4A0 / Server 00519FB0. Keep the rounded products in the solve.
void __cdecl derive_controller_coefficients(void* controller, const void* configuration) {
    constexpr float three = 3.0f;
    auto* const coefficients = static_cast<float*>(controller);
    const auto a = binding_load_float(controller_field(configuration, 0x00));
    const auto b = binding_load_float(controller_field(configuration, 0x08));
    const auto c = binding_load_float(controller_field(configuration, 0x0c));
    const auto d = binding_load_float(controller_field(configuration, 0x10));
    const auto end_value = binding_load_float(controller_field(configuration, 0x14));
    const auto a_squared = controller_spill(a * a);
    const auto b_squared = controller_spill(b * b);
    const auto d_squared = controller_spill(d * d);
    const auto a_cubed = controller_spill(binding_load_float(a_squared) * a);
    const auto b_cubed = controller_spill(binding_load_float(b_squared) * b);
    const auto d_cubed = controller_spill(binding_load_float(d_squared) * d);
    const auto d_squared_c = controller_spill(binding_load_float(d_squared) * c);
    const auto b_cubed_end = controller_spill(binding_load_float(b_cubed) * end_value);
    const auto b_squared_d = controller_spill(binding_load_float(b_squared) * d);
    const auto d_cubed_c = controller_spill(binding_load_float(d_cubed) * c);
    const auto separation_squared = controller_spill(
        binding_add_float(reverse_subtract_float(twice(d * b), b_squared), d_squared));
    const auto twice_d = controller_spill(twice(d));

    auto constant_numerator = binding_load_float(b_squared) * end_value;
    constant_numerator -= twice((d * c) * b);
    constant_numerator = binding_add_float(constant_numerator, d_squared_c);
    constant_numerator = multiply_float(constant_numerator, a_cubed);
    auto middle_term = twice(binding_load_float(b_cubed_end));
    const auto mixed_term = multiply_float(binding_load_float(b_squared_d) * c, three);
    middle_term = binding_add_float(middle_term - mixed_term, d_cubed_c);
    constant_numerator -= multiply_float(middle_term, a_squared);
    auto end_term = reverse_subtract_float(
        multiply_float(binding_load_float(d_squared_c) * b, three), b_cubed_end);
    end_term += twice(binding_load_float(d_cubed_c));
    constant_numerator += (end_term * b) * a;
    auto initial_term = multiply_float(
        binding_load_float(controller_field(configuration, 0x04)), separation_squared);
    initial_term = multiply_float(initial_term, b_squared);
    constant_numerator -= initial_term * d;

    auto constant_denominator = reverse_subtract_float(
        multiply_float(twice(b) + d, a_squared), a_cubed);
    const auto endpoint_term = (binding_add_float(b, twice_d) * b) * a;
    constant_denominator = binding_subtract_float(constant_denominator + endpoint_term, b_squared_d);
    constant_denominator = multiply_float(constant_denominator, separation_squared);
    const auto constant = controller_spill(constant_numerator / constant_denominator);

    const auto three_b = multiply_float(b, three);
    const auto d_squared_b = binding_load_float(d_squared) * b;
    publish_path_word(coefficients[3], __builtin_bit_cast(PathWord, constant));
    const auto linear_mix = reverse_subtract_float(multiply_float(d_squared_b, three), b_cubed);
    auto linear_numerator = multiply_float(linear_mix + twice(binding_load_float(d_cubed)), constant);
    linear_numerator = binding_subtract_float(linear_numerator, b_cubed_end);
    const auto linear_end = multiply_float(binding_subtract_float(three_b, twice_d), d_squared);
    linear_numerator += linear_end * c;
    const auto linear_denominator = (binding_load_float(separation_squared) * d) * b;
    auto linear_value = linear_numerator / linear_denominator;
    __asm__ volatile("fchs" : "+t"(linear_value));
    const auto linear = controller_spill(linear_value);

    const auto three_b_squared = multiply_float(binding_load_float(b_squared), three);
    publish_path_word(coefficients[2], __builtin_bit_cast(PathWord, linear));
    float rounded_three_b_squared;
    copy_extended_to_float(rounded_three_b_squared, three_b_squared);
    auto quadratic_numerator = multiply_float(binding_subtract_float(three_b_squared, d_squared), linear) * d;
    auto quadratic_end = binding_load_float(coefficients[3]) - end_value;
    quadratic_end = multiply_float(multiply_float(quadratic_end, b_squared), three);
    quadratic_numerator += quadratic_end;
    const auto quadratic_denominator = multiply_float(
        binding_load_float(twice_d) - three_b, d_squared) * b;
    const auto quadratic = controller_spill(quadratic_numerator / quadratic_denominator);
    publish_path_word(coefficients[1], __builtin_bit_cast(PathWord, quadratic));
    auto leading = divide_float(binding_add_float(twice(binding_load_float(quadratic) * b), coefficients[2]),
                                rounded_three_b_squared);
    __asm__ volatile("fchs" : "+t"(leading));
    binding_store_float(coefficients, leading);
}

// Main 0051A3C0 / Server 00519ED0.
void __cdecl build_controller_response(void* controller, const void* configuration) {
    auto* const samples = reinterpret_cast<float*>(static_cast<unsigned char*>(controller) + 0x230);
    for (int i = 0; i < controller_sample_count; ++i) {
        const auto sample = controller_spill(multiply_float(i, controller_sample_spacing));
        binding_store_float(samples + i, scale_controller_response(
            controller_response(configuration, sample), configuration));
    }
}

// Main 0051A680 / Server 0051A190.
void __cdecl build_corrected_controller_response(void* controller, const void* configuration) {
    constexpr float peak_angle_scale = 0x1.acee94p-4f;
    constexpr float peak_unit_scale = 0x1.5f6644p-10f;
    auto* const bytes = static_cast<unsigned char*>(controller);
    auto* const samples = reinterpret_cast<float*>(bytes + 0x1c);
    auto& peak = *reinterpret_cast<ControllerPeak*>(bytes + 0x572);
    __asm__ volatile("movl $0, %0" : "=m"(peak));
    for (int i = 0; i < controller_sample_count; ++i) {
        const auto sample = controller_spill(multiply_float(i, controller_sample_spacing));
        const auto response = controller_response(configuration, sample);
        auto correction = multiply_float(binding_load_float(sample), controller_field(controller, 0));
        correction = multiply_float(binding_add_float(correction, controller_field(controller, 4)), sample);
        correction = multiply_float(binding_add_float(correction, controller_field(controller, 8)), sample);
        correction = binding_add_float(correction, controller_field(controller, 0xc));
        const auto corrected = scale_controller_response(correction + response, configuration);
        copy_extended_to_float(samples[i], corrected);

        const auto baseline = scale_controller_response(response, configuration);
        const auto difference = multiply_float(corrected - baseline, sample);
        const auto candidate = multiply_float(multiply_float(difference, peak_angle_scale), peak_unit_scale);
        if (exceeds_controller_peak(candidate, peak))
            binding_store_float(&peak, candidate);
    }
}
}

// Classify the binary64 copy, not the extended argument.
#if defined(NR2003_SERVER_TRACK_FRAME)
namespace nr2003::server {
long double __cdecl crt_asin_006c6a70(long double input) {
#else
namespace nr2003::core {
long double __cdecl crt_asin_006c6f60(long double input) {
#endif
    constexpr std::uint64_t sign = 0x8000000000000000ull, one = 0x3ff0000000000000ull;
    constexpr std::uint64_t infinity = 0x7ff0000000000000ull, quiet = 0x0008000000000000ull;
    constexpr std::uint16_t default_control = 0x027f, inexact = 0x20;
    std::uint64_t argument;
    std::uint16_t control;
    __asm__ volatile("fstl %0; fstcw %1" : "=m"(argument), "=m"(control) : "t"(input));
    const auto magnitude = argument & ~sign;
    if (magnitude < infinity && control != default_control) {
        const auto working = static_cast<std::uint16_t>((control & 0x0300u) | 0x007fu);
        __asm__ volatile("fldcw %0" : : "m"(working) : "memory");
    }

    unsigned error = 0;
    if (magnitude < one) {
        const auto sum = 1.0L + input;
        const auto difference = 1.0L - input;
        input = nr2003::core::binding_atan(input, __builtin_elementwise_sqrt(sum * difference));
    } else if (magnitude == one) {
        constexpr long double half_pi = 0xc.90fdaa22168c235p-3L;
        input = (argument & sign) ? -half_pi : half_pi;
    } else if (magnitude <= infinity) {
        input = -__builtin_nanl("");
        error = 1;
    } else if (argument & quiet) {
        error = 7;
    } else {
        constexpr double addend = 1.0;
        __asm__ volatile("faddl %1" : "+t"(input) : "m"(addend));
        error = 1;
    }

#if defined(NR2003_SERVER_TRACK_FRAME)
    const bool fast = nr2003::server::crt_fast_math_00f9e23c != 0;
#else
    const bool fast = static_cast<const volatile std::int32_t&>(nr2003::core::crt_x87_fast_mode_00f9f1cc) != 0;
#endif
    if (!fast) {
        if (!error && control != default_control && (control & inexact)) {
            std::uint16_t status;
            __asm__ volatile("fstsw %0" : "=a"(status) : "t"(input));
            if (status & inexact) error = 8;
        }
        if (error) {
#if defined(NR2003_SERVER_TRACK_FRAME)
            return nr2003::server::finish_asin_error_006d6d19(error, argument, control, input);
#else
            struct MathError {
                unsigned type;
                const char* name;
                std::uint64_t argument;
                std::uint64_t unused;
                double result;
            };
            static_assert(offsetof(MathError, result) == 0x18);
            MathError frame{error, "asin", argument, 0, 0};
            __asm__ volatile("fstpl %0" : "=m"(frame.result) : "t"(input) : "st");
            nr2003::core::crt_x87_error_dispatch_006d7209(0x0e, &frame, &control);
            input = frame.result;
#endif
        }
    }
    if (control != default_control)
        __asm__ volatile("fldcw %1" : "+t"(input) : "m"(control) : "memory");
    return input;
}
}

namespace {
#if defined(NR2003_SERVER_TRACK_FRAME)
constexpr auto track_asin = nr2003::server::crt_asin_006c6a70;
#else
constexpr auto track_asin = nr2003::core::crt_asin_006c6f60;
#endif

long double clamp_groove_curve(long double curve, const float& ceiling) {
    if (groove_compare(curve, groove_zero) == X87Order::less) return 0.0L;
    if (groove_compare(curve, ceiling) == X87Order::greater) return binding_load_float(ceiling);
    return curve;
}

long double groove_first_curve(const float& normalized_x, float inv_widths, float left) {
    constexpr double inverse_pi = 0x1.45f306dc9d611p-2;
    const auto angle = track_asin(binding_load_float(normalized_x));
    const auto offset = binding_add_float(multiply_double(angle, inverse_pi), groove_half);
    const auto fraction = multiply_float(binding_load_float(inv_widths), left);
    return clamp_groove_curve(multiply_float(groove_add_pop(offset, fraction), groove_half), groove_one);
}

long double groove_second_curve(float magnitude, float inv_widths) {
    constexpr float threshold = __builtin_bit_cast(float, 0x3a83126fu);
    constexpr float magnitude_scale = 0x1.08385ep+7f;
    constexpr float width_scale = 0x1.599998p+1f;
    constexpr float width_bias = 0.55f, ceiling = 0.45f;
    constexpr double decay = -0x1.3333333333333p-1;
    if (nr2003::core::binding_compare_float(binding_load_float(magnitude), threshold) != X87Order::greater)
        return 0.0L;
    const auto amplitude = multiply_float(
        nr2003::core::binding_subtract_float(binding_load_float(magnitude), threshold), magnitude_scale);
    const auto width = binding_add_float(multiply_float(binding_load_float(inv_widths), width_scale), width_bias);
    auto scaled = groove_multiply_pop(amplitude, width);
    __asm__ volatile("fld %%st(0); fmul %%st(1), %%st; fstp %%st(1)"
                     : "+t"(scaled) : : "st(1)");
    auto curve = nr2003::core::binding_exp(multiply_double(scaled, decay));
    __asm__ volatile("fsubrs %1" : "+t"(curve) : "m"(groove_one));
    return clamp_groove_curve(multiply_float(curve, ceiling), ceiling);
}

// Main 005BC3FD..005BC871 / Server 005BBF0D..005BC381.
void encode_groove_columns(const void* raceline, const void* minrace, const void* maxrace,
    const float* magnitudes, const float* normalized_x, double* const (&columns)[5],
    const volatile std::int32_t& sample_count, const float* const volatile& references,
    const float* const volatile& left_references, const float* const volatile& right_references) {
    const auto points = [](const void* path) {
        return reinterpret_cast<const RacelinePoint*>(reinterpret_cast<std::uintptr_t>(path) + 0x14);
    };
    const auto* const center = points(raceline);
    const auto* const left_points = points(minrace);
    const auto* const right_points = points(maxrace);
    constexpr int window = 3;
    constexpr float average = __builtin_bit_cast(float, 0x3eaaaaabu);
    constexpr float minimum_reference = __builtin_bit_cast(float, 0x358637bdu);
    constexpr float missing_side = 1.8f;
    auto count = sample_count;
    int leading = 0, oldest = 0;
    float magnitude_sum = 0.0f, lateral_sum = 0.0f;
    float magnitude_window[window], lateral_window[window];
    if (count > window) {
        leading = count - 1;
        for (int slot = 0; slot != window; ++slot) {
            reinterpret_cast<std::uint32_t&>(magnitude_window[slot]) = raceline_float_word(magnitudes[leading]);
            binding_store_float(&magnitude_sum,
                binding_add_float(binding_load_float(magnitude_sum), magnitudes[leading]));
            const auto& lateral = center[leading].lateral;
            binding_store_float(&lateral_window[slot], binding_load_float(lateral));
            const auto position = binding_load_float(lateral);
            count = sample_count;
            binding_store_float(&lateral_sum, binding_add_float(position, lateral_sum));
            if (++leading >= count) leading = 0;
        }
    }
    if (count <= 0) return;
    count = sample_count;
    int i = 0;
    do {
        float magnitude, lateral;
        if (count > window) {
            binding_store_float(&magnitude, multiply_float(binding_load_float(magnitude_sum), average));
            binding_store_float(&lateral, multiply_float(binding_load_float(lateral_sum), average));
            update_raceline_window(magnitudes[leading], magnitude_window[oldest], magnitude_sum);
            update_raceline_window(center[leading].lateral, lateral_window[oldest], lateral_sum);
            if (++oldest == window) oldest = 0;
            if (++leading >= sample_count) leading = 0;
        } else {
            binding_store_float(&magnitude, binding_load_float(magnitudes[i]));
            binding_store_float(&lateral, binding_load_float(center[i].lateral));
        }

        float reference;
        std::uint16_t status;
        const auto& current_reference = references[i];
        __asm__ volatile("flds %2; fsts %0; fcomps %3; fnstsw %%ax"
                         : "=m"(reference), "=a"(status)
                         : "m"(current_reference), "m"(minimum_reference) : "st");
        if ((status & 0x4500u) == 0x0100u) reference = minimum_reference;

        float left = missing_side, right = missing_side;
        if (minrace) {
            const auto* const values = left_references;
            auto gap = binding_load_float(left_points[i].lateral);
            __asm__ volatile("fsubrs %1" : "+t"(gap) : "m"(lateral));
            left = groove_side(gap, reference, values[i]);
        }
        if (maxrace) {
            const auto position = binding_load_float(right_points[i].lateral);
            const auto* const values = right_references;
            right = groove_side(nr2003::core::binding_subtract_float(position, lateral),
                                reference, values[i]);
        }
        float inv_widths;
        binding_store_float(&inv_widths, reciprocal(binding_add_float(binding_load_float(right), left)));
        const auto first_curve = groove_first_curve(normalized_x[i], inv_widths, left);
        store_double(columns[3][i], groove_second_curve(magnitude, inv_widths));
        store_double(columns[0][i], binding_load_float(lateral));
        store_double(columns[1][i], first_curve);
        store_double(columns[2][i], binding_load_float(right));
        store_double(columns[4][i], binding_load_float(left));
        count = sample_count;
    } while (++i < count);
}
}

#if defined(NR2003_SERVER_TRACK_FRAME)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
#if defined(NR2003_SERVER_TRACK_FRAME)
double __fastcall derive_track_path_distance_0050b3f0(void* receiver, void*, std::uint32_t reference) {
    return derive_path_distance(receiver, reference);
}
#else
double __fastcall derive_track_path_distance_0050b8e0(void* receiver, void*, std::uint32_t reference) {
    return derive_path_distance(receiver, reference);
}
#endif

void __cdecl fill_track_raceline_columns(const void* path, const float* samples,
    double* positions, double* opacity, const volatile std::int32_t& count,
    const volatile float& time_scale) {
    encode_raceline_columns(path, samples, positions, opacity, count, time_scale);
}

void __cdecl fill_track_groove_columns(const void* raceline, const void* minrace, const void* maxrace,
    const float* magnitudes, const float* normalized_x, double* const (&columns)[5],
    const volatile std::int32_t& count, const float* const volatile& references,
    const float* const volatile& left_references, const float* const volatile& right_references) {
    encode_groove_columns(raceline, minrace, maxrace, magnitudes, normalized_x, columns,
                         count, references, left_references, right_references);
}

// Main 006C5018 / Server 006C4B28 use the same truncation and restore the caller's x87 control.
std::uint32_t truncate_track_load_scalar(const volatile float& value) {
    return static_cast<std::uint32_t>(
        nr2003::core::binding_truncate_integer(nr2003::core::binding_load_float(value)));
}

// Main 0050C8F2 / Server 0050C402: the floor argument rounds to binary64.
std::uint32_t track_path_row_count(nr::physics::TrackPathLength length, nr::physics::TrackPathFloor floor,
                                   const volatile float& density) {
    double product;
    store_double(product, multiply_float(length(), density));
    return static_cast<std::uint32_t>(nr2003::core::binding_truncate_integer(floor(product))) + 1u;
}

bool normalize_track_path_sum(volatile float& sum, const volatile float& divisor,
                              const volatile std::uint8_t& base_loaded) {
    auto value = binding_load_float(sum);
    __asm__ volatile("fdivs %1" : "+t"(value) : "m"(divisor));
    const bool loaded = base_loaded != 0;
    binding_store_float(const_cast<float*>(&sum), -value);
    return loaded;
}

void scale_track_path_reference(volatile float& output, const volatile float& sample,
                                const volatile float& scale) {
    binding_store_float(const_cast<float*>(&output), multiply_float(binding_load_float(sample), scale));
}

// Main 0050DDB0 / Server 0050D8C0. Keep the elapsed value in x87 until the final argument store.
void format_track_path_values(nr::physics::TrackPathFormatter format, char* output, const char* pattern,
                              const char* none, const char* const volatile* names,
                              const volatile std::int32_t& selection, const volatile float& sample,
                              const volatile float& smoothing) {
    constexpr float distance_scale = 0x1.c71c72p-6f, minute_scale = 0x1.111112p-6f;
    auto elapsed = multiply_float(binding_load_float(sample), distance_scale);
    const auto minutes = static_cast<std::uint32_t>(
        nr2003::core::binding_truncate_integer(multiply_float(elapsed, minute_scale)));
    const auto seconds = __builtin_bit_cast(std::int32_t, minutes * 60u);
    const auto index = selection;
    __asm__ volatile("fisubl %1" : "+t"(elapsed) : "m"(seconds));
    const char* const name = index < 0 ? none : names[index];
    double remainder;
    store_double(remainder, elapsed);
    format(output, pattern, static_cast<double>(binding_load_float(smoothing)), index, name,
           __builtin_bit_cast(std::int32_t, minutes), remainder);
}
}

#if defined(NR2003_SERVER_TRACK_FRAME)
namespace nr2003::server {

using Word = std::uint32_t;

// Server 005BC7D0 rounds the magnitude before testing it or dividing.
Word __cdecl build_track_groove_samples_005bc7d0(const void*, float* magnitudes, float* normalized_x) {
    const auto* const track = server_zero_state_00760000 + (0x00b8eb10 - 0x00760000);
    return build_groove_samples(*reinterpret_cast<const volatile std::int32_t*>(track),
        *reinterpret_cast<const float* const volatile*>(track + 8),
        *reinterpret_cast<const float* const volatile*>(track + 12), magnitudes, normalized_x);
}

std::uint32_t __cdecl calculate_track_coordinates_00514c0a(
    float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*,
    Word, Word, Word);

// Server 005F5470..005F54FC. Coordinates replace the receiver's argument word.
__declspec(noinline) void __cdecl calculate_track_range_frame_005f5470(
    TrackRangeFrame* receiver_arg, Word distance_arg, Word lateral_arg, Word height_arg) {
    // Keep these stack arguments live for callers in this translation unit.
    __asm__ volatile("" : : "m"(receiver_arg), "m"(distance_arg), "m"(lateral_arg), "m"(height_arg));
    auto* const home = reinterpret_cast<volatile Word*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    const auto offset = home[2];
    const auto distance = home[1];
    auto* const frame = reinterpret_cast<volatile Word*>(home[0]);
    const auto previous_token = frame[0x54 / 4];
    float integer_y;
    auto* const output = reinterpret_cast<float*>(const_cast<Word*>(frame));
    const auto token = calculate_track_coordinates_00514c0a(
        output + 6, output + 7, output + 8, output + 12, output + 9,
        output + 10, output + 11, output + 13, output + 14,
        reinterpret_cast<float*>(const_cast<Word*>(home)), &integer_y, distance, offset, previous_token);

    const long double height = __builtin_bit_cast(float, home[3]);
    frame[0x54 / 4] = token;
    frame[0] = frame[0x18 / 4];
    const auto y = frame[0x1c / 4];
    const auto late_distance = home[1];
    const auto late_offset = home[2];
    frame[1] = y;
    const long double z = height + __builtin_bit_cast(float, frame[0x20 / 4]);
    frame[0x3c / 4] = late_distance;
    frame[0x40 / 4] = late_offset;
    *reinterpret_cast<volatile float*>(frame + 2) = static_cast<float>(z);

    const auto x = core::binding_truncate_integer(__builtin_bit_cast(float, home[0]));
    const long double next_y = integer_y;
    frame[0x4c / 4] = static_cast<Word>(x);
    frame[0x50 / 4] = static_cast<Word>(core::binding_truncate_integer(next_y));
}

}
#else
namespace nr::physics {

// Main 005BCCC0 uses the same sample loop.
std::uint32_t __cdecl build_track_groove_samples_005bccc0(const void*, float* magnitudes, float* normalized_x) {
    const auto* const track = nr2003::core::main_zero_state_00761000 + (0x00b8faa0 - 0x00761000);
    return build_groove_samples(*reinterpret_cast<const volatile std::int32_t*>(track),
        *reinterpret_cast<const float* const volatile*>(track + 8),
        *reinterpret_cast<const float* const volatile*>(track + 12), magnitudes, normalized_x);
}

namespace track_frame_abi {
using Word = std::uint32_t;

// The coordinate provider receives the two input floats as untouched stack words.
Word __cdecl calculate_track_coordinates_words_005150fa(
    float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*,
    Word, Word, Word)
    __asm__("?calculate_track_coordinates_005150fa@physics@nr@@YAIPAM0000000000MMI@Z");
}

namespace {
using Word = std::uint32_t;

using x87_abi::FtolRegisters;
using x87_abi::legacy_ftol_006c5018;

__forceinline long double frame_float(Word value) {
    return static_cast<long double>(__builtin_bit_cast(float, value));
}
}

// Main 006C5018..006C503E. Convert ST0 with truncation, then restore caller rounding.
extern "C" __declspec(noinline) FtolRegisters __attribute__((regcall))
ftol_006c5018(long double value) {
    const int rounding = __builtin_flt_rounds();
    __builtin_set_flt_rounds(0);
    const auto integer = __builtin_llrintl(value);
    __builtin_set_flt_rounds(rounding);
    const auto bits = static_cast<unsigned long long>(integer);
    return {static_cast<Word>(bits), 0, static_cast<Word>(bits >> 32)};
}

// Main 005F5960..005F59EB. The coordinate provider overwrites the receiver's public argument home.
__declspec(noinline) void __cdecl calculate_track_frame_005f5960(
    void* receiver_arg, float distance_arg, float lateral_arg, float height_arg) {
    // Keep these stack arguments live for callers in this translation unit.
    __asm__ volatile("" : : "m"(receiver_arg), "m"(distance_arg), "m"(lateral_arg), "m"(height_arg));
    auto* const homes = reinterpret_cast<volatile Word*>(
        static_cast<unsigned char*>(__builtin_frame_address(0)) + 8);
    const Word offset = homes[2];
    std::atomic_signal_fence(std::memory_order_seq_cst);
    const Word distance = homes[1];
    std::atomic_signal_fence(std::memory_order_seq_cst);
    auto* const frame = reinterpret_cast<volatile Word*>(homes[0]);
    const Word previous_state = frame[0x54 / 4];
    volatile Word integer_y;
    auto* const outputs = reinterpret_cast<float*>(const_cast<Word*>(frame));
    const Word state = track_frame_abi::calculate_track_coordinates_words_005150fa(
        outputs + 6, outputs + 7, outputs + 8, outputs + 12,
        outputs + 9, outputs + 10, outputs + 11, outputs + 13, outputs + 14,
        reinterpret_cast<float*>(const_cast<Word*>(homes)),
        reinterpret_cast<float*>(const_cast<Word*>(&integer_y)),
        distance, offset, previous_state);

    const long double height = frame_float(homes[3]);
    frame[0x54 / 4] = state;
    const Word x = frame[0x18 / 4];
    frame[0] = x;
    const Word y = frame[0x1c / 4];
    const Word late_distance = homes[1];
    const Word late_offset = homes[2];
    frame[1] = y;
    const long double z = height + frame_float(frame[0x20 / 4]);
    frame[0x3c / 4] = late_distance;
    frame[0x40 / 4] = late_offset;
    __atomic_store_n(frame + 2, __builtin_bit_cast(Word, static_cast<float>(z)), __ATOMIC_RELEASE);

    const auto integer_x = legacy_ftol_006c5018(frame_float(homes[0]));
    const long double y_for_conversion = frame_float(integer_y);
    frame[0x4c / 4] = integer_x.low;
    const auto converted_y = legacy_ftol_006c5018(y_for_conversion);
    frame[0x50 / 4] = converted_y.low;
}

}
#endif

