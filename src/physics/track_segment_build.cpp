#include "track_initialization.h"
#include "core/x87_trig.h"
#include <cstring>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
static_assert(sizeof(void*) == 4);

namespace nr::physics {
// The legacy symbol advertises a third argument that the native caller never pushes.
void __cdecl build_polynomial(const void*, void*)
    __asm__("?build_track_field_005113ba@physics@nr@@YAXPBXPAXM@Z");
}

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
namespace nr2003::server {
extern std::uint8_t* track_segments_00bce7a4;

long double __cdecl crt_square_root_006c69b0(long double);
long double __cdecl crt_cosine_006c6900(long double);
long double __cdecl crt_sine_006c6850(long double);

long double __cdecl initialize_segment_st0(const void*, std::uint32_t, std::int32_t)
    __asm__("?initialize_track_segment_00510a10@server@nr2003@@YANPBXMH@Z");
#else
namespace nr::physics {

// Both public symbols advertise double but leave the unrounded result in ST0.
long double __cdecl initialize_segment_st0(const void*, std::uint32_t, std::int32_t)
    __asm__("?initialize_track_segment_00510f00@physics@nr@@YANPBXMH@Z");
#endif

namespace {
using nr2003::core::X87Order;
using nr2003::core::binding_add_double;
using nr2003::core::binding_add_float;
using nr2003::core::binding_compare_double;
using nr2003::core::binding_copy_float;
using nr2003::core::binding_load_double;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_double;
using nr2003::core::binding_subtract_from_double;

using Word = std::uint32_t;
using Signed = std::int32_t;
typedef Word AliasWord __attribute__((may_alias));
typedef Word PackedWord __attribute__((aligned(1), may_alias));
typedef Signed PackedSigned __attribute__((aligned(1), may_alias));

struct Segment {
    Word kind, start_distance_word;
    float length, inverse_length;
    Word turn_sign;
    float length_ratio;
    Word field_18, field_1c;
    float axis_x, axis_y;
    Word axis_z;
    float plane_offset, origin_x, origin_y;
    float position_x, position_y;
    float basis_y_or_abs_radius, basis_x_or_radius;
    float inverse_sweep, start_angle, sweep;
    Signed band_count, material_count;
    Word edge_count, first_edge, last_edge;
    std::uint8_t provider_fields[0x1540 - 0x68];
    Word first_sample_count;
    void* first_samples;
    Word second_sample_count;
    void* second_samples;
};
static_assert(sizeof(Segment) == 0x1550 && __builtin_offsetof(Segment, length) == 0x08 &&
              __builtin_offsetof(Segment, axis_x) == 0x20 && __builtin_offsetof(Segment, origin_x) == 0x30 &&
              __builtin_offsetof(Segment, sweep) == 0x50 && __builtin_offsetof(Segment, band_count) == 0x54 &&
              __builtin_offsetof(Segment, last_edge) == 0x64 && __builtin_offsetof(Segment, first_samples) == 0x1544 &&
              __builtin_offsetof(Segment, second_samples) == 0x154c);

struct DoubleWords { Word low, high; };

__forceinline Word read_word(const std::uint8_t* record, Word offset) {
    return *reinterpret_cast<const volatile PackedWord*>(record + offset);
}

__forceinline Signed read_count(const std::uint8_t* record, Word offset) {
    return *reinterpret_cast<const volatile PackedSigned*>(record + offset);
}

__forceinline DoubleWords capture_double(const std::uint8_t* record, Word offset) {
    return {read_word(record, offset), read_word(record, offset + 4)};
}

__forceinline double load_volatile_double(const volatile void* operand) {
    const auto* src = static_cast<const volatile unsigned char*>(operand);
    unsigned char raw[sizeof(double)];
    for (std::size_t i = 0; i < sizeof(double); ++i) raw[i] = src[i];
    double value;
    std::memcpy(&value, raw, sizeof(value));
    return value;
}

__forceinline void store_float(volatile float& field, long double value) {
    field = static_cast<float>(value);
}

__forceinline long double subtract_double(long double value, const volatile void* operand) {
    return value - static_cast<long double>(load_volatile_double(operand));
}

__forceinline long double multiply_double(long double value, const volatile void* operand) {
    return value * static_cast<long double>(load_volatile_double(operand));
}

__forceinline long double divide_double(long double value, const volatile void* operand) {
    return value / static_cast<long double>(load_volatile_double(operand));
}

__forceinline long double negate(long double value) {
    return -value;
}

// Custom x87 ABI edge case: MSVC 6.0 CRT _CIsqrt/_CIcos/_CIsin take input in ST(0) and return in ST(0).
template<void (__cdecl* Entry)()>
__forceinline long double call_st0(long double value) {
    __asm__ volatile("call %P[entry]" : "+t"(value)
        : [entry] "i"(Entry) : "eax", "ecx", "edx", "cc", "memory");
    return value;
}

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
auto* volatile& segment_base = track_segments_00bce7a4;
constexpr auto sqrt_st0 = crt_square_root_006c69b0;
constexpr auto cos_st0 = crt_cosine_006c6900;
constexpr auto sin_st0 = crt_sine_006c6850;
#else
auto* volatile& segment_base = track_segments_00bcf734;
constexpr auto sqrt_st0 = call_st0<track_x87_006c6ea0>;
constexpr auto cos_st0 = call_st0<track_x87_006c6df0>;
constexpr auto sin_st0 = call_st0<track_x87_006c6d40>;
#endif

using nr::physics::build_polynomial;
constexpr auto build_band = nr::physics::build_track_field_005115ea;
constexpr auto finish_bands = nr::physics::build_track_field_005114aa;
constexpr auto begin_materials = nr::physics::build_track_field_0051172a;
constexpr auto build_material = nr::physics::build_track_field_005117ba;
constexpr auto finish_materials = nr::physics::build_track_field_0051177a;
constexpr auto begin_edges = nr::physics::build_track_field_0051193a;
constexpr auto build_edge = nr::physics::build_track_field_00511c9a;
constexpr auto finish_edges = nr::physics::build_track_field_00511aca;

// The two images have identical literal bytes, including their nonstandard pi.
constexpr double one = 1.0;
constexpr double zero = 0.0;
constexpr double half_turn = 0x1.921fb54441c5fp+1;
constexpr double negative_half_turn = -half_turn;
constexpr double full_turn = 0x1.921fb54441c5fp+2;
constexpr double length_margin = 0x1.99999a0000000p-3;
constexpr float radius_compare = 3000.0f;

__forceinline long double squared_length(const double& dx, const double& dy) {
    const auto x_squared = multiply_double(binding_load_double(&dx), &dx);
    const auto y_squared = multiply_double(binding_load_double(&dy), &dy);
    return x_squared + y_squared;
}

__forceinline void build_straight(volatile Segment& segment, const DoubleWords& start_x, const DoubleWords& start_y,
                                  const DoubleWords& end_x, const DoubleWords& end_y, double& axis_x, double& axis_y) {
    double dx, dy, length;
    binding_store_double(&dx, subtract_double(binding_load_double(&end_x), &start_x));
    binding_store_double(&dy, subtract_double(binding_load_double(&end_y), &start_y));
    binding_store_double(&length, sqrt_st0(squared_length(dx, dy)));
    binding_store_double(&axis_x, divide_double(binding_load_double(&dx), &length));
    binding_store_double(&axis_y, divide_double(binding_load_double(&dy), &length));

    store_float(segment.length, binding_load_double(&length));
    store_float(segment.inverse_length, divide_double(binding_load_double(&one), &length));
    segment.turn_sign = 0;
    store_float(segment.length_ratio,
        divide_double(binding_add_double(binding_load_double(&length), &length_margin), &length));
    store_float(segment.position_x, binding_load_double(&axis_x));
    store_float(segment.position_y, binding_load_double(&axis_y));
    store_float(segment.basis_y_or_abs_radius, negate(binding_load_float(segment.position_y)));
    reinterpret_cast<volatile AliasWord&>(segment.basis_x_or_radius) =
        reinterpret_cast<const volatile AliasWord&>(segment.position_x);
    store_float(segment.position_x,
        binding_multiply_float(binding_load_float(segment.position_x), segment.inverse_length));
    store_float(segment.position_y,
        binding_multiply_float(binding_load_float(segment.position_y), segment.inverse_length));
    store_float(segment.origin_x, binding_load_double(&start_x));
    store_float(segment.origin_y, binding_load_double(&start_y));
}

__forceinline void build_arc(volatile Segment& segment, const std::uint8_t* input, double& axis_x, double& axis_y) {
    double sweep;
    binding_store_double(&sweep, subtract_double(binding_load_double(input + 0x38), input + 0x20));
    if (binding_compare_double(binding_load_double(&sweep), &half_turn) == X87Order::greater) {
        binding_store_double(&sweep, subtract_double(binding_load_double(&sweep), &full_turn));
    } else if (binding_compare_double(binding_load_double(&sweep), &negative_half_turn) == X87Order::less) {
        binding_store_double(&sweep, binding_add_double(binding_load_double(&full_turn), &sweep));
    }

    store_float(segment.start_angle, binding_load_double(input + 0x20));
    store_float(segment.sweep, binding_load_double(&sweep));
    store_float(segment.inverse_sweep, divide_double(binding_load_double(&one), &sweep));
    binding_store_double(&axis_x, cos_st0(binding_load_double(input + 0x20)));
    binding_store_double(&axis_y, sin_st0(binding_load_double(input + 0x20)));

    // Keep the arc's later reads: the output and input can alias the same backing storage.
    double dx, dy, chord_squared, diameter_term, radius, length, center_x, center_y;
    binding_store_double(&dx, subtract_double(binding_load_double(input + 0x28), input + 0x10));
    binding_store_double(&dy, subtract_double(binding_load_double(input + 0x30), input + 0x18));
    binding_store_double(&chord_squared, squared_length(dx, dy));
    const auto vertical = multiply_double(binding_load_double(&dy), &axis_x);
    const auto horizontal = multiply_double(binding_load_double(&dx), &axis_y);
    auto cross = vertical - horizontal;
    cross = cross + cross;
    binding_store_double(&diameter_term, cross);
    binding_store_double(&radius, divide_double(binding_load_double(&chord_squared), &diameter_term));
    binding_store_double(&length, multiply_double(binding_load_double(&sweep), &radius));
    binding_store_double(&center_x,
        binding_subtract_from_double(multiply_double(binding_load_double(&radius), &axis_y), input + 0x10));
    binding_store_double(&center_y, binding_add_double(multiply_double(binding_load_double(&radius), &axis_x), input + 0x18));

    store_float(segment.basis_x_or_radius, binding_load_double(&radius));
    store_float(segment.origin_x, binding_load_double(&center_x));
    store_float(segment.origin_y, binding_load_double(&center_y));
    store_float(segment.position_x, binding_load_double(&axis_y));
    const auto cosine = binding_load_double(&axis_x);
    float cosine_scratch;
    binding_copy_float(&cosine_scratch, cosine); // FST, not a reload before negation.
    store_float(segment.position_y, negate(cosine));
    segment.turn_sign = 0x3f800000u;
    if (binding_compare_double(binding_load_double(&sweep), &zero) == X87Order::less) {
        store_float(segment.position_x, negate(binding_load_float(segment.position_x)));
        store_float(segment.position_y, negate(binding_load_float(segment.position_y)));
        segment.turn_sign = 0xbf800000u;
    }
    auto absolute_radius = __builtin_fabsl(binding_load_double(&radius));
    store_float(segment.basis_y_or_abs_radius, absolute_radius);
    store_float(segment.length, binding_load_double(&length));
    store_float(segment.inverse_length, divide_double(binding_load_double(&one), &length));
    store_float(segment.length_ratio,
        divide_double(binding_add_double(binding_load_double(&length), &length_margin), &length));
    // No integer branch consumes the native FCOMP.
    const auto radius_for_status = binding_load_float(segment.basis_y_or_abs_radius);
    const volatile bool unused_radius_compare = radius_for_status < radius_compare;
    (void)unused_radius_compare;
}
}

// Main 00510F00..005113B9 / Server 00510A10..00510EC9.
long double __cdecl initialize_segment_st0(const void* definition, Word start_distance_word, Signed index) {
    const auto* const input = static_cast<const std::uint8_t*>(definition);
    const auto start_x = capture_double(input, 0x10);
    const auto start_y = capture_double(input, 0x18);
    const auto end_x = capture_double(input, 0x28);
    const auto end_y = capture_double(input, 0x30);
    const auto address = reinterpret_cast<std::uintptr_t>(segment_base) + static_cast<Word>(index) * sizeof(Segment);
    auto* const output = reinterpret_cast<Segment*>(address);
    volatile auto& segment = *output;

    segment.kind = read_word(input, 0x0c) == 0 ? 1 : 2;
    segment.material_count = read_count(input, 0x46);
    segment.band_count = read_count(input, 0x42);
    segment.edge_count = 0;
    segment.first_edge = 0xffffffffu;
    segment.last_edge = 0xffffffffu;
    segment.start_distance_word = start_distance_word;
    segment.field_1c = 0;
    segment.first_samples = nullptr;
    segment.first_sample_count = 0;
    segment.second_samples = nullptr;
    segment.second_sample_count = 0;

    double axis_x, axis_y;
    if (segment.kind == 1)
        build_straight(segment, start_x, start_y, end_x, end_y, axis_x, axis_y);
    else
        build_arc(segment, input, axis_x, axis_y);

    store_float(segment.axis_x, binding_load_double(&axis_x));
    store_float(segment.axis_y, binding_load_double(&axis_y));
    segment.axis_z = 0;
    const auto dot_x = multiply_double(binding_load_double(&axis_x), &start_x);
    const auto dot_y = multiply_double(binding_load_double(&axis_y), &start_y);
    const auto dot = dot_x + dot_y;
    float dot_scratch;
    binding_copy_float(&dot_scratch, dot);
    store_float(segment.plane_offset, negate(dot));

    build_polynomial(definition, output);
    for (Word band = 1; static_cast<Signed>(band) <= segment.band_count; ++band)
        build_band(definition, output, static_cast<Signed>(band));
    finish_bands(definition, output);
    begin_materials(definition, output);
    for (Word material = 1; static_cast<Signed>(material) <= segment.material_count; ++material)
        build_material(definition, output, static_cast<Signed>(material));
    finish_materials(definition, output);
    begin_edges(definition, output);
    for (Signed edge = 0; edge < read_count(input, 0x4a); ++edge)
        build_edge(definition, output, edge);
    finish_edges(definition, output);

    const auto start_distance = __builtin_bit_cast(float, start_distance_word);
    return binding_add_float(binding_load_float(start_distance), segment.length);
}

}

