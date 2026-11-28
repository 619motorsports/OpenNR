#include "track_path_geometry_dependencies.h"

#include "core/x87_trig.h"
#include "track_frame.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && sizeof(void*) == 4);

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(
    TrackRangeFrame*, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl normalize_track_vector_005f6580(float*);
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
long double __cdecl crt_power_006c5750(long double, long double);
bool __cdecl compare_track_path_range_0052edd0(float, float, float);
}
#else
namespace nr2003::core {
long double __cdecl controls_wrap_0051700a(std::uint32_t)
    __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
}
#endif

namespace {
using Word = std::uint32_t;
using Index = std::int32_t;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_subtract_float;
using nr2003::core::X87Order;

struct Row {
    Word prefix[2];
    float controls[3];
    float lateral_offset, speed;
};

struct Frame {
    float position[3];
    Word remainder[19];
};
static_assert(sizeof(Row) == 0x1c && offsetof(Row, controls) == 8 &&
              offsetof(Row, lateral_offset) == 0x14 && sizeof(Frame) == 0x58);

template<class T>
const volatile T& live(const void* address) {
    using Alias [[gnu::may_alias]] = T;
    return *static_cast<const volatile Alias*>(address);
}

template<class T>
const T& constant(const void* address) {
    using Alias [[gnu::may_alias]] = T;
    return *static_cast<const Alias*>(address);
}

#if defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::server;
template<unsigned Address>
constexpr auto state = server_zero_state_00760000 + (Address - 0x00760000);
constexpr auto* row_count_home = state<0x00b8eb10>;
constexpr auto* speed_home = state<0x00b8eb14>;
constexpr auto* lateral_home = state<0x00b8eb30>;
constexpr auto* load_home = state<0x00b8eb2c>;
constexpr auto* range_enabled = state<0x00bdae43>;
constexpr auto* first_range_start = state<0x00bdae48>;
constexpr auto* first_range_end = state<0x00bdae4c>;
constexpr auto* second_range_start = state<0x00bdae50>;
constexpr auto* second_range_end = state<0x00bdae54>;
constexpr auto wrap = track_position_wrap_00516b1a;
constexpr auto normalize = normalize_track_vector_005f6580;
constexpr auto solve_primary = solve_track_path_primary_0050ad10;
constexpr auto solve_secondary = solve_track_path_secondary_0050b040;
constexpr auto in_range = compare_track_path_range_0052edd0;
constexpr auto power = crt_power_006c5750;

// Server read-only image 006F3098 and 006F30C0..006F3107. The decimal
// weights in the image are binary32 constants widened verbatim to binary64.
constexpr float spacing = 3.0f;
constexpr double inverse_exponent = -8.0, exponent = 8.0, root_exponent = 0.125;
constexpr double outer = 0.01f, edge = 0.02f, shoulder = 0.04f;
constexpr double middle = 0.06f, inner = 0.07f, center = 0.08f;

void sample_frame(Frame& frame, float distance, float lateral) {
    calculate_track_range_frame_005f5470(reinterpret_cast<TrackRangeFrame*>(&frame),
        __builtin_bit_cast(Word, distance), __builtin_bit_cast(Word, lateral), 0);
}
#else
using namespace nr::physics;
constexpr auto* row_count_home = nr2003::core::track_frame_row_00b8faa0;
constexpr auto* speed_home = track_path_field_00b8faa4;
constexpr auto* lateral_home = track_path_field_00b8fac0;
constexpr auto* load_home = track_path_field_00b8fabc;
constexpr auto* range_enabled = track_path_field_00bdbdd3;
constexpr auto* first_range_start = track_path_field_00bdbdd8;
constexpr auto* first_range_end = track_path_field_00bdbddc;
constexpr auto* second_range_start = track_path_field_00bdbde0;
constexpr auto* second_range_end = track_path_field_00bdbde4;
constexpr auto wrap = nr2003::core::controls_wrap_0051700a;
constexpr auto normalize = normalize_track_vector_005f6a70;
constexpr auto solve_primary = solve_track_path_primary_0050b200;
constexpr auto solve_secondary = solve_track_path_secondary_0050b530;
constexpr auto in_range = compare_track_path_range_0052f2c0;
constexpr auto power = evaluate_track_path_power;

const auto& spacing = constant<float>(track_path_constant_006f4098);
const auto& root_exponent = constant<double>(track_path_constant_006f40c0);
const auto& center = constant<double>(track_path_constant_006f40c8);
const auto& inner = constant<double>(track_path_constant_006f40d0);
const auto& middle = constant<double>(track_path_constant_006f40d8);
const auto& shoulder = constant<double>(track_path_constant_006f40e0);
const auto& edge = constant<double>(track_path_constant_006f40e8);
const auto& exponent = constant<double>(track_path_constant_006f40f0);
const auto& outer = constant<double>(track_path_constant_006f40f8);
const auto& inverse_exponent = constant<double>(track_path_constant_006f4100);

void sample_frame(Frame& frame, float distance, float lateral) {
    calculate_track_frame_005f5960(&frame, distance, lateral, 0.0f);
}
#endif

Index row_count() {
    return live<Index>(row_count_home);
}

float rounded(long double value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

double rounded_double(long double value) {
    double result;
    __asm__ volatile("fstpl %0" : "=m"(result) : "t"(value) : "st");
    return result;
}

long double multiply_double(long double value, const double& factor) {
    __asm__ volatile("fmull %1" : "+t"(value) : "m"(factor));
    return value;
}

long double add_double(long double value, const double& addend) {
    __asm__ volatile("faddl %1" : "+t"(value) : "m"(addend));
    return value;
}

float wrapped_station(Index index) {
    auto distance = static_cast<long double>(index);
    __asm__ volatile("fmuls %1" : "+t"(distance) : "m"(spacing));
    return rounded(wrap(__builtin_bit_cast(Word, rounded(distance))));
}

void sample_seed(Frame& frame, const Row* rows, Index from_end) {
    const auto station = wrapped_station(row_count() - from_end);
    sample_frame(frame, station, rounded(binding_load_float(rows[row_count() - from_end].lateral_offset)));
}

struct Sweep {
    Frame next, frame, first;
    float incoming[3], direction[3];

    void seed(const Row* rows) {
        sample_seed(next, rows, 1);
        sample_seed(frame, rows, 3);
        for (unsigned i = 0; i < 3; ++i)
            binding_store_float(incoming + i, binding_subtract_float(
                binding_load_float(next.position[i]), frame.position[i]));
        normalize(incoming);
        sample_seed(next, rows, 2);
    }

    void advance() {
        // Keep the first sample's cache token for the next frame query; the
        // other two frames receive copies, not rotated scratch storage.
        __builtin_memcpy(incoming, direction, sizeof(incoming));
        __builtin_memcpy(&next, &frame, sizeof(frame));
        __builtin_memcpy(&frame, &first, sizeof(first));
    }
};

void extend_profile(const void* home) {
    for (Index from_end = 2; from_end >= 1; --from_end) {
        auto* const profile = live<Word*>(home);
        const auto count = row_count();
        profile[count - from_end] = profile[count - 3];
    }
}

const double& tap_weight(Index offset) {
    switch (offset < 0 ? -offset : offset) {
    case 0: return center;
    case 1: case 2: case 3: return inner;
    case 4: case 5: case 6: return middle;
    case 7: return shoulder;
    case 8: return edge;
    default: return outer;
    }
}

void smooth_speed(const Row* rows, Index last) {
    for (Index station = 1; station <= last; ++station) {
        double weighted_sum = 0.0, weight_sum = 0.0;
        for (Index offset = -9; offset <= 9; ++offset) {
            const auto index = station + offset;
            if (offset <= 0 ? index < 1 : index > last)
                continue;
            const auto input = __builtin_bit_cast(float, live<Word>(&rows[index].controls[0]));
            const auto weight = rounded_double(multiply_double(
                power(binding_load_float(input), inverse_exponent), tap_weight(offset)));
            const auto weighted = multiply_double(power(binding_load_float(input), exponent), weight);
            // The first tap assigns, rather than adding to the initial +0.
            if (offset == -9) {
                weighted_sum = rounded_double(weighted);
                weight_sum = weight;
            } else {
                weighted_sum = rounded_double(add_double(weighted, weighted_sum));
                weight_sum = rounded_double(add_double(weight, weight_sum));
            }
        }
        auto mean = static_cast<long double>(weighted_sum);
        __asm__ volatile("fdivl %1" : "+t"(mean) : "m"(weight_sum));
        const auto speed = power(mean, root_exponent);
        binding_store_float(live<float*>(speed_home) + station, speed);
    }
}

struct Range { float start, end; };

Range reset_range(Word mode) {
    if (live<std::uint8_t>(range_enabled)) {
        if (mode >= 3 && mode <= 5)
            return {live<float>(first_range_start), live<float>(first_range_end)};
        if (mode >= 6 && mode <= 8)
            return {live<float>(second_range_start), live<float>(second_range_end)};
    }
    return {0.0f, 0.0f};
}

void copy_controls(Row& target, const Row& source) {
    __builtin_memcpy(target.controls, source.controls, sizeof(target.controls));
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 00509D40; the fastcall spelling preserves ECX and the single stack word.
void __fastcall derive_track_path_controls_00509d40(void* receiver, void*, Word mode) {
#else
namespace nr::physics {
// Main 0050A230; the fastcall spelling preserves ECX and the single stack word.
void __fastcall derive_track_path_controls_0050a230(void* receiver, void*, Word mode) {
#endif
    auto* const rows = static_cast<Row*>(receiver);
    Sweep sweep;
    // The initial frame cache tokens come from native scratch homes. Later
    // frame queries intentionally keep the cache tokens installed by the callee.
    __asm__ volatile("" : "=m"(sweep.next), "=m"(sweep.frame), "=m"(sweep.first));
    sweep.seed(rows);

    for (Index station = row_count() - 3; station > 0; --station) {
        const auto distance = wrapped_station(station - 1);
        sample_frame(sweep.first, distance, rounded(binding_load_float(rows[station - 1].lateral_offset)));
        const auto speed = solve_primary(mode, sweep.first.position, &sweep.frame, sweep.next.position,
            sweep.incoming, rows[station].controls, station, sweep.direction);
        if (mode != 11)
            binding_store_float(rows[station].controls, speed);
        sweep.advance();
    }
    extend_profile(lateral_home);
    extend_profile(load_home);
    if (mode != 11)
        smooth_speed(rows, row_count() - 3);

    sweep.seed(rows);
    const auto range = reset_range(mode);
    float carried_speed = -1.0f;
    for (Index station = row_count() - 3; station > 0; --station) {
        const auto distance = wrapped_station(station - 1);
        sample_frame(sweep.first, distance, rounded(binding_load_float(rows[station - 1].lateral_offset)));
        if (in_range(distance, range.start, range.end))
            carried_speed = -1.0f;
        carried_speed = rounded(solve_secondary(mode, sweep.first.position, &sweep.frame, sweep.next.position,
            sweep.incoming, rows[station].controls, station, sweep.direction,
            live<float*>(speed_home)[station], carried_speed));
        sweep.advance();
    }

    sweep.seed(rows);
    float carried_input = carried_speed;
    for (Index station = row_count() - 3; station > 0; --station) {
        // FCOMP / TEST AH,41h stops on greater or unordered, not equality.
        const auto order = binding_compare_float(binding_load_float(carried_input), carried_speed);
        if (order == X87Order::greater || order == X87Order::unordered)
            break;
        const auto distance = wrapped_station(station - 1);
        const auto lateral = rows[station - 1].lateral_offset;
        if (in_range(distance, range.start, range.end))
            break;
        sample_frame(sweep.first, distance, lateral);
        carried_input = carried_speed;
        carried_speed = rounded(solve_secondary(mode, sweep.first.position, &sweep.frame, sweep.next.position,
            sweep.incoming, rows[station].controls, station, sweep.direction,
            live<float*>(speed_home)[station], carried_input));
        sweep.advance();
    }

    copy_controls(rows[0], rows[1]);
    for (Index station = row_count() - 3; station < row_count() - 1; ++station)
        copy_controls(rows[station + 1], rows[station]);
    for (Index seam = 0; seam < 2; ++seam)
        copy_controls(rows[row_count() + seam], rows[seam]);
}
}
