#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended x87 compiler rule.
#endif

#include "x87_integer.h"
#include "x87_trig.h"
#include <cstdint>

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
#include "physics/track_path_startup_state.h"

namespace nr::physics {
extern std::uint8_t track_path_field_00bd7914[];
}

namespace nr2003::core {
// This binding has a void-decorated name but returns in ST0.
long double __cdecl pit_path_wrap_0051700a(std::uint32_t)
    __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");

namespace {
#else
namespace nr2003::server {
#endif
using Byte = std::uint8_t;
using Word = std::uint32_t;

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
extern Byte server_zero_state_00760000[0x84f000];
long double __cdecl track_position_wrap_00516b1a(Word);
void __thiscall no_action_005291c0(Byte*, Word);
#endif

namespace {
template<class T> struct [[gnu::packed, gnu::may_alias]] Packed { T value; };

template<class T>
volatile T& field(Byte* object, unsigned offset) {
    return reinterpret_cast<volatile Packed<T>*>(object + offset)->value;
}

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
constexpr auto* path_sample_scale = nr::physics::track_path_field_00bd7914;
constexpr auto* path_sample_count = track_frame_row_00b8faa0;
constexpr auto* panic_path = nr::physics::track_path_field_00bd7878;
constexpr auto wrap_position = pit_path_wrap_0051700a;

void __thiscall no_action_005296b0(Byte*, Word) {} // Stock RET 4.
constexpr auto path_no_action = no_action_005296b0;
#else
template<Word Address>
constexpr auto* state = server_zero_state_00760000 + (Address - 0x00760000);

constexpr auto* path_sample_scale = state<0x00bd6984>;
constexpr auto* path_sample_count = state<0x00b8eb10>;
constexpr auto* panic_path = state<0x00bd68e8>;
constexpr auto wrap_position = track_position_wrap_00516b1a;
constexpr auto path_no_action = no_action_005291c0;
#endif

using core::X87Order;
using core::binding_add_float;
using core::binding_compare_float;
using core::binding_load_float;
using core::binding_multiply_float;
using core::binding_store_float;
using core::binding_subtract_float;
using core::binding_subtract_from_float;

template<Word Bits>
constexpr float stock_float = __builtin_bit_cast(float, Bits);

constexpr auto minimum_speed = stock_float<0x3d7e1da8>; // 006E9450
constexpr auto path_lookahead_scale_006f3bfc = stock_float<0x42accccd>;

Byte* path_row(Byte* path, unsigned member, Word index) {
    return field<Byte*>(path, member) + index * 0x1cu;
}

Byte* geometry_row(Byte* path, Word index) {
    return field<Byte*>(path, 0x18) + index * 0x40u;
}

Word rounded_path_index(long double scaled) {
    float sample;
    binding_store_float(&sample, scaled);
    Word index;
    core::binding_store_rounded_integer(index, binding_load_float(sample));
    return index;
}

Word sample_path(long double distance) {
    float position;
    binding_store_float(&position, distance);
    const auto wrapped = wrap_position(__builtin_bit_cast(Word, position));
    return rounded_path_index(binding_multiply_float(wrapped, field<float>(path_sample_scale, 0)));
}

// 00526E00: the left and right limits subtract the offset in opposite directions.
void __thiscall path_lateral_limits_00526e00(Byte* path, Byte*, float* first, float* second,
                                            Word index, float offset) {
    auto* const left = path_row(path, 0x10, index);
    binding_store_float(first, binding_subtract_float(binding_load_float(field<float>(left, 0x14)), offset));
    auto* const right = path_row(path, 0x14, index);
    binding_store_float(second, binding_subtract_from_float(binding_load_float(field<float>(right, 0x14)), offset));
}

void __thiscall path_lateral_weights_00526e40(Byte* path, Byte*, float* first, float* second,
                                             Word index, float offset) {
    auto* const center = path_row(path, 0xc, index);
    const auto difference = binding_subtract_from_float(binding_load_float(field<float>(center, 0x14)), offset);
    if (binding_compare_float(difference, stock_float<0>) == X87Order::greater) {
        field<Word>(reinterpret_cast<Byte*>(first), 0) = 0;
        const auto factor = binding_load_float(field<float>(geometry_row(path, index), 0x10));
        binding_store_float(second, factor * difference);
    } else {
        field<Word>(reinterpret_cast<Byte*>(second), 0) = 0;
        const auto factor = binding_load_float(field<float>(geometry_row(path, index), 8));
        binding_store_float(first, factor * difference);
    }
}

long double path_forward_delta(Byte* rows, Word destination, Word origin) {
    auto delta = binding_subtract_float(binding_load_float(field<float>(rows, destination * 0x1cu)),
                                       field<float>(rows, origin * 0x1cu));
    if (binding_compare_float(delta, stock_float<0>) == X87Order::less) {
        const auto count = field<Word>(path_sample_count, 0);
        delta = binding_add_float(delta, field<float>(rows, count * 0x1cu));
    }
    return delta;
}

void __thiscall path_forward_distances_00526eb0(Byte* path, Byte* car, float position,
                                                float* first, float* second, float* third) {
    const auto scale = binding_load_float(field<float>(path_sample_scale, 0));
    const auto destination = rounded_path_index(binding_multiply_float(scale, position)) + 1u;
    auto* const first_rows = field<Byte*>(path, 0x10);
    const auto first_origin = field<Word>(car, 0x186e) + 1u;
    binding_store_float(first, path_forward_delta(first_rows, destination, first_origin));
    const auto second_origin = field<Word>(car, 0x186e) + 1u;
    auto* const second_rows = field<Byte*>(path, 0xc);
    binding_store_float(second, path_forward_delta(second_rows, destination, second_origin));
    const auto third_origin = field<Word>(car, 0x186e) + 1u;
    auto* const third_rows = field<Byte*>(path, 0x14);
    binding_store_float(third, path_forward_delta(third_rows, destination, third_origin));
}

long double __thiscall path_lateral_00526fb0(Byte* path, Byte*, Word index, Word, float offset) {
    auto* const geometry = geometry_row(path, index);
    auto* const center = path_row(path, 0xc, index);
    const auto base = binding_load_float(field<float>(center, 0x14));
    const auto first = binding_multiply_float(binding_load_float(field<float>(geometry, 4)), offset);
    const auto partial = base + first;
    const auto second = binding_multiply_float(binding_load_float(field<float>(geometry, 0xc)), offset);
    const auto lateral = partial + second;
    if (binding_compare_float(lateral, stock_float<0x447a0000>) == X87Order::greater) return stock_float<0x447a0000>;
    if (binding_compare_float(lateral, stock_float<0xc47a0000>) == X87Order::less) return stock_float<0xc47a0000>;
    return lateral;
}

long double __thiscall path_yaw_rate_00527020(Byte* path, Byte* car, Word index) {
    auto* const geometry = geometry_row(path, index);
    const auto y = binding_multiply_float(binding_load_float(field<float>(geometry, 0x18)), field<float>(car, 0x1bb1));
    const auto x = binding_multiply_float(binding_load_float(field<float>(geometry, 0x14)), field<float>(car, 0x1bad));
    auto* const center = path_row(path, 0xc, index);
    return binding_multiply_float(binding_add_float(y + x, field<float>(center, 0xc)), field<float>(car, 0x1872));
}

long double projected_position(Byte* car, long double time) {
    return binding_add_float(binding_multiply_float(time, field<float>(car, 0x1872)), field<float>(car, 0x186a));
}

long double weighted_offsets(Byte* row, unsigned x_member, unsigned y_member, const float& x, const float& y) {
    const auto y_weight = binding_multiply_float(binding_load_float(field<float>(row, y_member)), y);
    const auto x_weight = binding_multiply_float(binding_load_float(field<float>(row, x_member)), x);
    return y_weight + x_weight;
}

} // namespace

void __thiscall path_steering_00527190(Byte* path, Byte* car, float* lateral, float* heading, float* advance) {
    float x, y;
    const auto sum_x = binding_add_float(binding_load_float(field<float>(car, 0x184e)), field<float>(car, 0x1bad));
    auto index = field<Word>(car, 0x186e);
    auto* geometry = geometry_row(path, index);
    binding_store_float(&x, sum_x);
    binding_store_float(&y, binding_add_float(binding_load_float(field<float>(car, 0x1852)), field<float>(car, 0x1bb1)));
    const auto lateral_offset = weighted_offsets(geometry, 4, 0xc, x, y);
    binding_store_float(lateral, binding_add_float(lateral_offset, field<float>(path_row(path, 0xc, index), 0x14)));

    index = field<Word>(car, 0x186e);
    geometry = geometry_row(path, index);
    const auto yaw = weighted_offsets(geometry, 0x14, 0x18, x, y);
    binding_store_float(heading, binding_add_float(yaw, field<float>(path_row(path, 0xc, index), 0xc)));

    const auto time = binding_add_float(binding_load_float(field<float>(car, 0x184a)), stock_float<0x40a00000>);
    index = sample_path(projected_position(car, time));
    geometry = geometry_row(path, index);
    auto* const center = path_row(path, 0xc, index);
    const auto lookahead = weighted_offsets(geometry, 0x1c, 0x20, x, y);
    binding_store_float(advance, binding_add_float(lookahead, field<float>(center, 0x10)));
}

namespace {

long double adjusted_path_speed(Byte* path, Word index, const float& x, const float& y) {
    const auto base = binding_load_float(field<float>(path_row(path, 0xc, index), 8));
    const auto modifiers = weighted_offsets(geometry_row(path, index), 0x24, 0x28, x, y);
    return modifiers + base * base;
}

// The three speed callbacks share this suffix; Panic/Limp scale the square root.
template<bool ReducedSpeed>
void finish_path_speed(Byte* car, float* target) {
    auto* const target_bytes = reinterpret_cast<Byte*>(target);
    auto speed = binding_multiply_float(binding_load_float(field<float>(car, 0x187a)), field<float>(target_bytes, 0));
    __asm__ volatile("fsqrt" : "+t"(speed));
    if constexpr (ReducedSpeed) speed = binding_multiply_float(speed, stock_float<0x3f733333>); // 006EF53C
    core::binding_copy_float(target, speed);
    const auto difference = binding_subtract_float(speed, field<float>(car, 0x1872));
    auto change = binding_subtract_float(binding_multiply_float(difference, stock_float<0x3eaaaaab>),
                                        field<float>(car, 0x1aca));
    if (binding_compare_float(change, field<float>(car, 0x1972)) == X87Order::greater)
        change = binding_load_float(field<float>(car, 0x1972));
    binding_store_float(car + 0x189a, change);
    const auto projected = binding_add_float(binding_multiply_float(binding_load_float(field<float>(car, 0x1b75)),
        stock_float<0x40400000>), field<float>(car, 0x1872));
    if (binding_compare_float(projected, field<float>(target_bytes, 0)) == X87Order::less)
        binding_store_float(target, projected);
}

} // namespace

void __thiscall path_speed_005272a0(Byte* path, Byte* car, float* target) {
    float x, y;
    binding_store_float(&x, binding_add_float(binding_load_float(field<float>(car, 0x184e)), field<float>(car, 0x1bad)));
    binding_store_float(&y, binding_add_float(binding_load_float(field<float>(car, 0x1852)), field<float>(car, 0x1bb1)));
    auto time = binding_add_float(binding_load_float(field<float>(car, 0x1846)), field<float>(car, 0x1b8d));
    time = binding_add_float(time, stock_float<0x40400000>);
    const auto index = sample_path(projected_position(car, time));
    binding_store_float(target, adjusted_path_speed(path, index, x, y));

    auto* const target_bytes = reinterpret_cast<Byte*>(target);
    if (binding_compare_float(binding_load_float(field<float>(car, 0x187a)), stock_float<0x3f7ae148>) == X87Order::less) {
        const auto base_time = binding_load_float(field<float>(car, 0x1846));
        const auto delay = binding_subtract_float(1.0L, field<float>(car, 0x187a));
        auto extended_time = binding_add_float(binding_multiply_float(delay, stock_float<0x42100000>),
                                               field<float>(car, 0x1b8d));
        extended_time = binding_add_float(extended_time + base_time, stock_float<0x40400000>);
        const auto next = sample_path(projected_position(car, extended_time));
        const auto adjusted = adjusted_path_speed(path, next, x, y);
        if (binding_compare_float(adjusted, field<float>(target_bytes, 0)) == X87Order::less)
            binding_store_float(target, adjusted);
    }
    if (binding_compare_float(binding_load_float(field<float>(target_bytes, 0)), minimum_speed) == X87Order::less)
        field<Word>(target_bytes, 0) = 0x3d7e1da8;

    finish_path_speed<false>(car, target);
}

namespace {

void reduced_path_speed(Byte* path, Byte* car, float* target) {
    float x, y;
    binding_store_float(&x, binding_add_float(binding_load_float(field<float>(car, 0x184e)), field<float>(car, 0x1bad)));
    binding_store_float(&y, binding_add_float(binding_load_float(field<float>(car, 0x1852)), field<float>(car, 0x1bb1)));
    const auto time = binding_add_float(binding_load_float(field<float>(car, 0x1846)), stock_float<0x40400000>);
    const auto index = sample_path(projected_position(car, time));
    const auto adjusted = adjusted_path_speed(path, index, x, y);
    core::binding_copy_float(target, adjusted);
    if (binding_compare_float(adjusted, minimum_speed) == X87Order::less)
        field<Word>(reinterpret_cast<Byte*>(target), 0) = 0x3d7e1da8;
    finish_path_speed<true>(car, target);
}

void __thiscall panic_path_speed_00528c50(Byte* path, Byte* car, float* target) {
    reduced_path_speed(path, car, target);
}

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
void __thiscall limp_path_speed_00528d90(Byte* path, Byte* car, float* target) {
    reduced_path_speed(path, car, target);
}
#endif

void __thiscall path_heading_axes_005274b0(Byte* path, Byte* car, float* sine, float* cosine) {
    const auto index = field<Word>(car, 0x186e);
    const auto slope = binding_load_float(field<float>(path_row(path, 0xc, index), 0xc));
    float angle, rounded_cosine, rounded_sine;
    binding_store_float(&angle, core::binding_atan(slope, 1.0L));
    core::binding_sincos(angle, rounded_cosine, rounded_sine);
    binding_store_float(sine, binding_load_float(rounded_sine));
    binding_store_float(cosine, binding_load_float(rounded_cosine));
}

// The position samples use truncation, unlike the controller's nearest-row lookups.
long double interpolate_path_distance(Byte* path, Word position, Byte** rows_out) {
    const auto wrapped = wrap_position(position);
    const auto scaled = binding_multiply_float(wrapped, field<float>(path_sample_scale, 0));
    const auto index = static_cast<std::int32_t>(core::binding_truncate_integer(scaled));
    auto* const rows = field<Byte*>(path, 0xc);
    *rows_out = rows;
    auto* const row = rows + static_cast<Word>(index) * 0x1cu;
    const auto delta = binding_subtract_float(binding_load_float(field<float>(row, 0x3c)), field<float>(row, 0x20));
    const auto fraction = scaled - static_cast<long double>(index);
    return binding_add_float(delta * fraction, field<float>(row, 0x20));
}

long double __thiscall path_signed_distance_00527500(Byte* path, Byte* car, Word destination) {
    Byte* rows;
    float origin;
    binding_store_float(&origin, interpolate_path_distance(path, field<Word>(car, 0x186a), &rows));
    const auto delta = binding_subtract_float(interpolate_path_distance(path, destination, &rows), origin);
    const auto half = binding_multiply_float(binding_load_float(field<float>(rows, 4)), stock_float<0x3f000000>);
    unsigned short status;
    __asm__ volatile("fcom %%st(1); fnstsw %%ax" : "=a"(status) : "t"(delta), "u"(half));
    if ((status & 0x4500u) == 0) return binding_subtract_float(delta, field<float>(rows, 4));
    const auto lower = -half;
    __asm__ volatile("fcom %%st(1); fnstsw %%ax" : "=a"(status) : "t"(delta), "u"(lower));
    if ((status & 0x4500u) == 0x100) return binding_add_float(delta, field<float>(rows, 4));
    return delta;
}

long double __thiscall path_lookahead_005275d0(Byte*, Byte* car) {
    return binding_multiply_float(binding_load_float(field<float>(car, 0x1ba9)), path_lookahead_scale_006f3bfc);
}

void __thiscall path_geometry_axes_005275f0(Byte* path, Byte*, Word index, float* first, float* second) {
    binding_store_float(first, binding_load_float(field<float>(geometry_row(path, index), 0xc)));
    binding_store_float(second, binding_load_float(field<float>(geometry_row(path, index), 4)));
}

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
void __thiscall begin_race_path_00528c30(Byte*, Byte*) {} // Stock RET 4.
#endif
void __thiscall begin_pit_path_005293c0(Byte*, Byte*) {} // Stock RET 4.
void __thiscall begin_panic_path_00528c40(Byte*, Byte*) {} // Stock RET 4.
#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
void __thiscall begin_limp_path_00528d80(Byte*, Byte*) {} // Stock RET 4.
#endif
Byte* __thiscall path_center_rows_00529290(Byte* path) { return field<Byte*>(path, 0xc); }
void __thiscall path_step_005292a0(Byte*, Word) {} // Stock RET 4.
long double __thiscall path_geometry_value_005292b0(Byte* path, Byte*, Word index) {
    return binding_load_float(field<float>(geometry_row(path, index), 0));
}
Word __thiscall path_geometry_kind_005292c0(Byte* path, Word index) {
    return field<Word>(geometry_row(path, index), 0x3c) & 3u;
}
Word __thiscall path_geometry_flag_005292e0(Byte* path, Word index) {
    return (field<Word>(geometry_row(path, index), 0x3c) & 4u) != 0;
}
template<unsigned Member>
std::int32_t __thiscall path_geometry_index(Byte* path, Word index) {
    return field<std::int16_t>(geometry_row(path, index), Member);
}
} // namespace

// Main 00526960 / Server 00526470 rebind ECX to Panic before the identity tail.
Byte* __thiscall path_reference_00526470(Byte*, Byte*) { return panic_path; }
Byte __thiscall path_is_spline_00529270(Byte*) { return 1; }
#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
long double __thiscall path_overlay_lookahead_00529280(Byte*, Word) {
    return binding_load_float(path_lookahead_scale_006f3bfc);
}
#endif

long double __thiscall path_segment_speed_00527070(Byte* path, Byte*, Word index) {
    return binding_load_float(field<float>(path_row(path, 0xc, index), 0x18));
}

long double __thiscall path_speed_ratio_00527480(Byte* path, Byte* car) {
    const auto index = field<Word>(car, 0x186e);
    auto limit = binding_load_float(field<float>(path_row(path, 0xc, index), 0x18));
    __asm__ volatile("fdivrs %1" : "+t"(limit) : "m"(field<float>(car, 0x1872)));
    return limit;
}

Byte* __thiscall path_identity_00527620(Byte* path, Byte*) { return path; }

namespace {
static_assert(sizeof(Word) == sizeof(void*));

long double __thiscall panic_path_lookahead_00529380(Byte*, Byte*);
#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
long double __thiscall limp_path_lookahead_00529390(Byte*, Byte*);
#endif

// Race/Pit and Panic/Limp share 24 of their 27 native entries.
#define PATH_SPLINE_METHODS(begin, speed, lookahead) \
    reinterpret_cast<Word>(&begin), \
    reinterpret_cast<Word>(path_no_action), \
    reinterpret_cast<Word>(&path_center_rows_00529290), \
    reinterpret_cast<Word>(&path_lateral_limits_00526e00), \
    reinterpret_cast<Word>(&path_lateral_weights_00526e40), \
    reinterpret_cast<Word>(&path_forward_distances_00526eb0), \
    reinterpret_cast<Word>(&path_lateral_00526fb0), \
    reinterpret_cast<Word>(&path_yaw_rate_00527020), \
    reinterpret_cast<Word>(&path_segment_speed_00527070), \
    reinterpret_cast<Word>(&path_step_005292a0), \
    reinterpret_cast<Word>(&path_steering_00527190), \
    reinterpret_cast<Word>(&speed), \
    reinterpret_cast<Word>(&path_is_spline_00529270), \
    reinterpret_cast<Word>(&path_speed_ratio_00527480), \
    reinterpret_cast<Word>(&path_heading_axes_005274b0), \
    reinterpret_cast<Word>(&path_signed_distance_00527500), \
    reinterpret_cast<Word>(&path_geometry_value_005292b0), \
    reinterpret_cast<Word>(&lookahead), \
    reinterpret_cast<Word>(&path_geometry_axes_005275f0), \
    reinterpret_cast<Word>(&path_identity_00527620), \
    reinterpret_cast<Word>(&path_reference_00526470), \
    reinterpret_cast<Word>(&path_geometry_kind_005292c0), \
    reinterpret_cast<Word>(&path_geometry_flag_005292e0), \
    reinterpret_cast<Word>(&path_geometry_index<0x34>), /* 00529300 */ \
    reinterpret_cast<Word>(&path_geometry_index<0x36>), /* 00529320 */ \
    reinterpret_cast<Word>(&path_geometry_index<0x38>), /* 00529340 */ \
    reinterpret_cast<Word>(&path_geometry_index<0x3a>) /* 00529360 */

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
const Word race_path_methods_006f3dc0[28] = {
    PATH_SPLINE_METHODS(begin_race_path_00528c30, path_speed_005272a0, path_lookahead_005275d0), 0
};
#endif

struct PanicPathTable {
    Word methods[27];
    float lookahead;
};
static_assert(sizeof(PanicPathTable) == 0x70);

// Main 006F4E30 / Server 006F3E30: 27 methods followed by lookahead data.
const PanicPathTable panic_path_methods_006f3e30 = {
    {PATH_SPLINE_METHODS(begin_panic_path_00528c40, panic_path_speed_00528c50, panic_path_lookahead_00529380)},
    stock_float<0x42819999>
};

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
const Word limp_path_methods_006f3ea0[28] = {
    PATH_SPLINE_METHODS(begin_limp_path_00528d80, limp_path_speed_00528d90, limp_path_lookahead_00529390), 0
};
#endif

// Main 006F5060 / Server 006F4060: shared by the two Pit receivers.
const Word pit_path_methods_006f4060[28] = {
    PATH_SPLINE_METHODS(begin_pit_path_005293c0, path_speed_005272a0, path_lookahead_005275d0), 0
};
#undef PATH_SPLINE_METHODS

long double __thiscall panic_path_lookahead_00529380(Byte*, Byte*) {
    return binding_load_float(panic_path_methods_006f3e30.lookahead);
}

#if !defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
long double __thiscall limp_path_lookahead_00529390(Byte*, Byte*) {
    return binding_load_float(panic_path_methods_006f3e30.lookahead);
}

char race_path_name_0074ac24[] = "Race";
char limp_path_name_0074ac34[] = "Limp";
#endif

char panic_path_name_0074ac2c[] = "Panic";
char pit0_path_name_0074ac60[] = "Pit0";
char pit1_path_name_0074ac68[] = "Pit1";

void initialize_path(Byte* path, char* name, Word id, const Word* methods) {
    field<char*>(path, 4) = name;
    field<Word>(path, 8) = id;
    field<Word>(path, 0x18) = 0;
    field<const Word*>(path, 0) = methods;
}
} // namespace

#if defined(NR2003_MAIN_VEHICLE_STATE_RACE_PIT)
} // namespace

// Slot 20 of the Pit table returns this receiver; the track loader builds its rows.
void __cdecl cpp_initializer_00526270() {
    initialize_path(panic_path, panic_path_name_0074ac2c, 8, panic_path_methods_006f3e30.methods);
}

void __cdecl cpp_initializer_00526380() {
    initialize_path(nr::physics::track_path_field_00bd78bc, pit0_path_name_0074ac60, 0, pit_path_methods_006f4060);
}

void __cdecl cpp_initializer_005263c0() {
    initialize_path(nr::physics::track_path_field_00bd78a0, pit1_path_name_0074ac68, 0, pit_path_methods_006f4060);
}
} // namespace nr2003::core
#else
// Server CRT 2260–2262 and 2266–2267. The objects remain in live Server state.
void __cdecl cpp_initializer_00525d40() {
    initialize_path(state<0x00bd69c4>, race_path_name_0074ac24, 7, race_path_methods_006f3dc0);
}

void __cdecl cpp_initializer_00525d80() {
    initialize_path(state<0x00bd68e8>, panic_path_name_0074ac2c, 8, panic_path_methods_006f3e30.methods);
}

void __cdecl cpp_initializer_00525dc0() {
    initialize_path(state<0x00bd69f8>, limp_path_name_0074ac34, 9, limp_path_methods_006f3ea0);
}

void __cdecl cpp_initializer_00525e90() {
    initialize_path(state<0x00bd692c>, pit0_path_name_0074ac60, 0, pit_path_methods_006f4060);
}

void __cdecl cpp_initializer_00525ed0() {
    initialize_path(state<0x00bd6910>, pit1_path_name_0074ac68, 0, pit_path_methods_006f4060);
}
} // namespace nr2003::server
#endif
