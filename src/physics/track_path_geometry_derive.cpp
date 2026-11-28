#include "track_path_geometry_dependencies.h"

#include "core/x87_integer.h"
#include "core/x87_trig.h"
#include "track_frame.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern float track_model_coefficients_007484d0[9];
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(
    TrackRangeFrame*, std::uint32_t, std::uint32_t, std::uint32_t);
void* __cdecl build_track_reset_axes_005f57f0(void*, void*, const void*);
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
// Native thiscall 00509D40: ECX is the receiver, EDX is unused, RET 4 pops mode.
void __fastcall derive_track_path_controls_00509d40(void*, void*, std::uint32_t);
}
#else
namespace nr2003::core {
long double __cdecl derive_wrap_0051700a(std::uint32_t)
    __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
}
#endif

namespace {
using Word = std::uint32_t;
using Index = std::int32_t;
using namespace nr2003::core;

// Native receiver addresses are row * 0x1c + member offset. The two seam
// rows live in the same allocation, not in separate scratch storage.
struct PathRow {
    Word prefix[2];
    float input_speed, speed_change, curvature, lateral, speed;
};

struct Vector { float x, y, z; };
struct Frame {
    Vector position;
    Word fields_0c[6];
    Vector normal;
    Word field_30;
    float axis_x, axis_y;
    Word fields_3c[4];
    Word surface, kind, token;
};
static_assert(sizeof(PathRow) == 0x1c && offsetof(PathRow, input_speed) == 8 &&
              offsetof(PathRow, lateral) == 0x14 && offsetof(PathRow, speed) == 0x18);
static_assert(sizeof(Frame) == 0x58 && offsetof(Frame, normal) == 0x24 &&
              offsetof(Frame, axis_x) == 0x34 && offsetof(Frame, surface) == 0x4c &&
              offsetof(Frame, token) == 0x54);

template<class T>
const T& constant(const void* storage) {
    using Alias [[gnu::may_alias]] = T;
    return *static_cast<const Alias*>(storage);
}

template<class T>
const volatile T& cell(const void* storage) {
    using Alias [[gnu::may_alias]] = T;
    return *static_cast<const volatile Alias*>(storage);
}

#if defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::server;
template<unsigned Address>
constexpr auto state = server_zero_state_00760000 + (Address - 0x00760000);
constexpr auto* count_home = state<0x00b8eb10>;
constexpr auto* density_home = state<0x00b8e884>;
constexpr auto* curvature_home = state<0x00b8eb18>;
constexpr auto* acceleration_home = state<0x00b8eb1c>;
constexpr auto* load_home = state<0x00b8eb2c>;
constexpr auto* lift_home = track_model_coefficients_007484d0 + 4;
constexpr auto* drag_home = track_model_coefficients_007484d0 + 5;
constexpr auto* resistance_home = track_model_coefficients_007484d0 + 8;
constexpr auto build_controls = derive_track_path_controls_00509d40;
constexpr auto export_offsets = derive_track_path_offsets_0050b940;
constexpr auto build_axes = build_track_reset_axes_005f57f0;
constexpr auto read_scale = model_frame_scale_00579a00;
constexpr auto read_offset = model_frame_offset_005799f0;
constexpr auto wrap_distance = track_position_wrap_00516b1a;

void sample_frame(Frame& frame, float distance, float lateral) {
    calculate_track_range_frame_005f5470(reinterpret_cast<TrackRangeFrame*>(&frame),
        __builtin_bit_cast(Word, distance), __builtin_bit_cast(Word, lateral), 0);
}

constexpr float spacing = 3.0f, half = 0.5f, five = 5.0f, zero = 0.0f;
constexpr float speed_scale = 36.0f;
constexpr float gravity = __builtin_bit_cast(float, 0xc11ccccdu);
constexpr float grade_gain = __builtin_bit_cast(float, 0xbbf7caa7u);
constexpr float load_gain = __builtin_bit_cast(float, 0x3a4a4588u);
constexpr float acceleration_bias = __builtin_bit_cast(float, 0x398ac368u);
constexpr float curvature_floor = __builtin_bit_cast(float, 0x3089705fu);
constexpr float negative_floor = __builtin_bit_cast(float, 0xb089705fu);
constexpr float candidate_limit = __builtin_bit_cast(float, 0x3a463bb9u);
constexpr float initial_best = __builtin_bit_cast(float, 0x3f419652u);
constexpr double jump_limit = __builtin_bit_cast(double, 0x3f6ef954e0000000ull);
constexpr double acceleration_jump = __builtin_bit_cast(double, 0x3f5ef954e0000000ull);
constexpr double second_sample_trigger = __builtin_bit_cast(double, 0x3f38c7771999999aull);
#else
using namespace nr::physics;
constexpr auto* count_home = track_frame_row_00b8faa0;
constexpr auto* density_home = track_path_density_00b8f814;
constexpr auto* curvature_home = track_path_field_00b8faa8;
constexpr auto* acceleration_home = track_path_field_00b8faac;
constexpr auto* load_home = track_path_field_00b8fabc;
constexpr auto* lift_home = track_path_field_00749478;
constexpr auto* drag_home = track_path_field_0074947c;
constexpr auto* resistance_home = track_path_field_00749488;
constexpr auto build_controls = derive_track_path_controls_0050a230;
constexpr auto export_offsets = derive_track_path_offsets_0050be30;
constexpr auto build_axes = build_track_reset_axes_005f5ce0;
constexpr auto read_scale = model_frame_scale_00579ef0;
constexpr auto read_offset = model_frame_offset_00579ee0;
constexpr auto wrap_distance = derive_wrap_0051700a;
void sample_frame(Frame& frame, float distance, float lateral) {
    calculate_track_frame_005f5960(&frame, distance, lateral, 0.0f);
}
constexpr auto& half = track_half_006ea44c;
constexpr auto& five = track_five_006ea514;
constexpr auto& zero = track_zero_006ea454;
const auto& spacing = constant<float>(track_path_constant_006f4098);
const auto& speed_scale = constant<float>(track_child_forward_scale_006f410c);
const auto& gravity = constant<float>(track_path_divisor_006f40b0);
const auto& grade_gain = constant<float>(track_pair_small_006e9814);
const auto& load_gain = constant<float>(track_path_constant_006f4108);
const auto& acceleration_bias = constant<float>(track_path_constant_006f4148);
const auto& curvature_floor = constant<float>(nr2003::network::particle_merge_minimum_006f412c);
const auto& negative_floor = constant<float>(track_path_constant_006f4128);
const auto& candidate_limit = constant<float>(track_path_constant_006f4130);
const auto& initial_best = constant<float>(track_path_constant_006f4134);
const auto& jump_limit = constant<double>(track_path_constant_006f4150);
const auto& acceleration_jump = constant<double>(track_path_constant_006f4138);
const auto& second_sample_trigger = constant<double>(track_path_constant_006f4140);
#endif

Index row_count() { return cell<Index>(count_home); }
volatile float* profile(const void* home) { return cell<volatile float*>(home); }

__forceinline void store(volatile float& home, long double value) {
    binding_store_float(const_cast<float*>(&home), value);
}

__forceinline float round_float(long double value) {
    float result;
    store(result, value);
    return result;
}

__forceinline Index rounded_index(long double value) {
    const auto row = round_float(value);
    Word index;
    binding_store_rounded_integer(index, binding_load_float(row));
    return static_cast<Index>(index);
}

__forceinline long double multiply(long double value, const volatile float& factor) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}

__forceinline Index frame_index(const float& distance) {
    return rounded_index(multiply(binding_load_float(cell<float>(density_home)), distance));
}

__forceinline long double divide(long double value, const volatile float& divisor) {
    __asm__ volatile("fdivs %1" : "+t"(value) : "m"(divisor));
    return value;
}

__forceinline bool greater(long double left, const double& right) {
    unsigned short status;
    __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return (status & 0x4100u) == 0;
}

__forceinline bool compare_pair(long double left, long double right, X87Order order) {
    unsigned short status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(left), "u"(right) : "st", "st(1)");
    return (status & 0x4500u) == static_cast<unsigned short>(order);
}

void smooth_curvature(volatile PathRow* rows, Index& count, bool race_line) {
    Index previous = count - 1;
    for (Index i = 0; i < count; previous = i++) {
        const auto prior = binding_load_float(rows[previous].curvature);
        auto& current = rows[i].curvature;
        if (greater(__builtin_fabsl(binding_subtract_float(prior, current)), jump_limit)) {
            const auto next = binding_load_float(rows[(i + 1) % count].curvature);
            store(current, multiply(next + prior, half));
            count = row_count();
        }
        if (race_line) {
            // The side home is a word copy of the smoothed, not normalized, curvature.
            using WordBits = Word __attribute__((may_alias));
            auto* const target = reinterpret_cast<volatile WordBits*>(profile(curvature_home));
            target[i] = reinterpret_cast<const volatile WordBits&>(current);
            count = row_count();
        }
    }
}

void derive_acceleration(volatile PathRow* rows, Index& count) {
    Frame current, next;
    // The native caller does not seed either frame's initial token. The second
    // frame keeps its own subsequent tokens; each whole frame becomes current.
    __asm__ volatile("" : "=m"(current), "=m"(next));
    const auto first = frame_index(zero);
    sample_frame(current, 0.0f, round_float(binding_load_float(rows[first].lateral)));
    count = row_count();

    for (Index i = 0; i < count; ++i, count = row_count()) {
        auto following = (i + 1) % count;
        if (following == 0) following = 1;
        const auto distance = round_float(multiply(static_cast<long double>(following), spacing));
        const auto sampled = frame_index(distance);
        sample_frame(next, distance, round_float(binding_load_float(rows[sampled].lateral)));
        Vector axis{current.axis_x, current.axis_y, 0.0f}, across;
        build_axes(&axis, &across, &current.normal);

        const auto delta = [](const float& to, const float& from) {
            return round_float(binding_subtract_float(binding_load_float(to), from));
        };
        const auto dx = delta(next.position.x, current.position.x);
        const auto dy = delta(next.position.y, current.position.y);
        const auto dz = delta(next.position.z, current.position.z);
        const auto speed = rows[i].speed;
        const auto next_speed = round_float(binding_load_float(rows[following].speed));
        const auto scaled_speed = round_float(multiply(binding_load_float(speed), speed_scale));
        const auto at_speed = [](long double value, const float& v) {
            return multiply(multiply(value, v), v);
        };
        const auto load = at_speed(binding_load_float(profile(load_home)[i]), scaled_speed);
        const auto bank = multiply(binding_load_float(current.normal.z), gravity);
        const auto lift_at_speed = multiply(multiply(binding_load_float(scaled_speed), scaled_speed),
                                            cell<float>(lift_home));
        const auto supported = round_float(multiply((load - bank) - lift_at_speed, load_gain));
        const auto scaled_resistance = round_float(at_speed(read_scale(current.surface), scaled_speed));
        const auto resistance = divide(binding_add_float(read_offset(current.surface), scaled_resistance),
                                       cell<float>(resistance_home));
        auto* const output = profile(acceleration_home);
        const auto correction = multiply(resistance, supported);

        const auto square = [](const float& value) { return multiply(binding_load_float(value), value); };
        auto chord = (square(dz) + square(dy)) + square(dx);
        float chord_home;
        __asm__ volatile("fsqrt; fsts %1" : "+t"(chord), "=m"(chord_home));
        const auto speed_delta = binding_subtract_float(binding_load_float(next_speed), speed);
        const auto acceleration = (binding_load_float(speed) / chord) * speed_delta;
        const auto drag = at_speed(binding_load_float(cell<float>(drag_home)), speed);
        const auto grade = multiply(binding_load_float(axis.z), grade_gain);
        store(output[i], correction + binding_subtract_float((acceleration - drag) - grade, acceleration_bias));
        current = next;
    }
}

void smooth_acceleration(Index& count) {
    if (count <= 0) return;
    auto* values = profile(acceleration_home);
    const auto difference = [&values](Index from, Index to) {
        return binding_subtract_float(binding_load_float(values[to]), values[from]);
    };

    for (Index i = 0; i < count; ++i) {
        auto jump = __builtin_fabsl(difference(i, (i + 1) % count));
        const auto second = round_float(difference(i, (i + 2) % count));
        if (greater(jump, second_sample_trigger)) {
            const auto magnitude = __builtin_fabsl(binding_load_float(second));
            if (compare_pair(magnitude, jump, X87Order::greater)) jump = magnitude;
        }
        if (!greater(jump, acceleration_jump)) continue;

        auto best = binding_load_float(initial_best);
        Index span = 0, end = -1;
        for (Index offset = 2; offset < 8; ++offset) {
            const auto candidate = (i + offset) % count;
            const auto delta = __builtin_fabsl(difference(i, candidate));
            const auto rounded = round_float(delta);
            if (binding_compare_float(delta, candidate_limit) != X87Order::less) continue;
            if (!compare_pair(binding_load_float(rounded), best, X87Order::less)) break;
            best = binding_load_float(rounded);
            span = offset;
            end = candidate;
        }
        if (end < 0) continue;

        const auto step = round_float(difference(i, end) / static_cast<long double>(span));
        auto running = binding_load_float(values[i]);
        for (Index offset = 1; offset < span; ++offset) {
            running = binding_add_float(running, step);
            store(values[(i + offset) % count], running);
            count = row_count();
            values = profile(acceleration_home);
        }
    }
}

Index normalize_rows(volatile PathRow* rows, Index count) {
    for (Index i = 0; i < count; ++i, count = row_count()) {
        auto& row = rows[i];
        store(row.speed_change, divide(binding_load_float(row.speed_change), row.input_speed));
        const auto input = binding_load_float(row.input_speed);
        store(row.curvature, binding_load_float(row.curvature) / (input * input));

        const auto lookback = multiply(binding_load_float(row.speed), five);
        const auto distance = multiply(static_cast<long double>(i), spacing) - lookback;
        const auto wrapped = wrap_distance(__builtin_bit_cast(Word, round_float(distance)));
        const auto neighbor = rounded_index(multiply(wrapped, cell<float>(density_home)));
        const auto past = binding_load_float(rows[neighbor].speed);
        const auto current = binding_load_float(row.speed);
        store(row.curvature, ((current * current) / (past * past)) * binding_load_float(row.curvature));

        if (binding_compare_float(binding_load_float(row.curvature), zero) == X87Order::greater) {
            if (binding_compare_float(binding_load_float(row.curvature), curvature_floor) == X87Order::less)
                row.curvature = curvature_floor;
        } else if (binding_compare_float(binding_load_float(row.curvature), negative_floor) == X87Order::greater) {
            row.curvature = negative_floor;
        }
    }
    return count;
}

void derive(void* receiver, Index mode) {
    auto* const rows = static_cast<volatile PathRow*>(receiver);
    const auto copy = [rows](Index to, Index from, float PathRow::*field) {
        store(rows[to].*field, binding_load_float(rows[from].*field));
    };
    for (Index i = 0; i < 2; ++i) {
        copy(row_count() + i, i, &PathRow::input_speed);
        copy(row_count() + i, i, &PathRow::speed_change);
        copy(row_count() + i, i, &PathRow::lateral);
    }
    build_controls(receiver, nullptr, static_cast<Word>(mode));
    export_offsets(receiver, nullptr, static_cast<Word>(mode));

    auto count = row_count();
    const bool race_line = mode == 11;
    smooth_curvature(rows, count, race_line);
    if (race_line) {
        derive_acceleration(rows, count);
        smooth_acceleration(count);
    }

    // Install both seam rows before lookback, then refresh only the two
    // normalized fields afterwards. Lateral was seeded before the builders.
    copy(count, 0, &PathRow::input_speed);
    copy(row_count(), 0, &PathRow::speed_change);
    copy(row_count(), 0, &PathRow::curvature);
    copy(row_count(), 0, &PathRow::speed);
    copy(row_count() + 1, 1, &PathRow::input_speed);
    copy(row_count() + 1, 1, &PathRow::speed_change);
    copy(row_count() + 1, 1, &PathRow::curvature);
    copy(row_count() + 1, 1, &PathRow::speed);
    count = normalize_rows(rows, row_count());
    copy(count, 0, &PathRow::speed_change);
    copy(row_count(), 0, &PathRow::curvature);
    copy(row_count() + 1, 1, &PathRow::speed_change);
    copy(row_count() + 1, 1, &PathRow::curvature);
}
}

// Main 0050BFE0 and Server 0050BAF0 share the mode and seam-row logic.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void __thiscall TrackPathGeometry::derive_0050baf0(std::int32_t mode) {
    derive(this, mode);
}
}
#else
namespace nr::physics {
void __thiscall TrackPathGeometry::derive_0050bfe0(std::int32_t mode) {
    derive(this, mode);
}
}
#endif
