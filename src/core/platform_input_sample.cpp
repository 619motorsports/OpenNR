#include "platform_input.h"
#include <atomic>
#include <cstring>

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::core {
namespace {
float axis_float(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

std::uint32_t axis_bits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

bool small_span(std::int32_t span, std::int32_t center) {
    return static_cast<long double>(span) / center < axis_float(input_span_threshold_006e9824);
}
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

std::int32_t magnitude(std::uint32_t value) {
    const auto sign = 0u - (value >> 31);
    return static_cast<std::int32_t>((value ^ sign) - sign);
}
}

// NR2003.exe 005D04D0, 444 bytes. Retain the captured extrema and original coefficient reloads.
void __cdecl input_update_axis_005d04d0(std::int32_t axis) {
    const auto mapped = input_axis_indices_00f5d4a8[axis];
    const auto maximum = input_maximum_00f5d2d0[axis];
    auto sample = input_raw_centers_00f5d460[mapped];
    std::uint32_t minimum;
    bool small;
    if (static_cast<std::int32_t>(maximum) >= 0) {
        minimum = input_minimum_00f5d210[axis];
        if (static_cast<std::int32_t>(minimum) >= 0) {
            const auto center = input_center_00f5d290[axis];
            small = small_span(static_cast<std::int32_t>(maximum - minimum),
                static_cast<std::int32_t>(center ? center : 1));
            goto span_ready;
        }
        if (static_cast<std::int32_t>(maximum) > 0) goto crossed_zero;
    }
    minimum = input_minimum_00f5d210[axis];
    if (static_cast<std::int32_t>(minimum) > 0) {
    crossed_zero:
        minimum = input_minimum_00f5d210[axis];
        small = static_cast<std::int32_t>(maximum - minimum) < 32;
    } else {
        const auto center = input_center_00f5d290[axis];
        small = small_span(static_cast<std::int32_t>(minimum - maximum),
            static_cast<std::int32_t>(center ? center : 1));
    }
span_ready:
    if (sample == 0xffffffffu || small) {
        input_samples_00f5d418[axis] = 0;
        return;
    }
    const auto low = input_low_limit_00f5d250[axis];
    if (static_cast<std::int32_t>(sample) < static_cast<std::int32_t>(low)) sample = low;
    const auto high = input_high_limit_00f5d310[axis];
    if (static_cast<std::int32_t>(sample) > static_cast<std::int32_t>(high)) sample = high;
    const auto input = static_cast<long double>(static_cast<std::int32_t>(sample));
    auto quadratic = input * axis_float(input_quadratic_00f5d354[axis]);
    quadratic += axis_float(input_linear_00f5d394[axis]);
    const auto curve = quadratic * input + axis_float(input_constant_00f5d3d4[axis]);
    const auto result = static_cast<float>(curve);
    input_samples_00f5d418[axis] = axis_bits(result);

    const bool flip = (input_curve_mask_00f5d350 & (1u << (static_cast<unsigned>(axis) & 31))) != 0;
    if (flip) {
        const auto center = input_center_00f5d290[axis];
        if (magnitude(maximum - center) < magnitude(minimum - center))
            input_samples_00f5d418[axis] = axis_bits(static_cast<float>(1.0L - result));
    }

    const auto output = axis_float(input_samples_00f5d418[axis]);
    if (output > 1.0f) {
        input_samples_00f5d418[axis] = axis_bits(1.0f);
    } else if (output < (flip ? 0.0f : -1.0f)) {
        input_samples_00f5d418[axis] = axis_bits(flip ? 0.0f : -1.0f);
    }
}

// NR2003.exe 005D0440: read axes before folding button edges into the latches.
void __cdecl poll_platform_input_005d0440() {
    if (!platform_active_00f5d4f0) return;
    static std::atomic_flag poll_busy = ATOMIC_FLAG_INIT;
    if (poll_busy.test_and_set(std::memory_order_acquire)) return;
    input_query_axes_005d1ff0(const_cast<std::uint32_t*>(input_raw_centers_00f5d460), input_mask_00f5d20c);
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5d208); ++axis)
        input_update_axis_005d04d0(axis);
    const auto previous = input_buttons_00f5d4e8;
    const auto raw = input_query_buttons_005d20a0();
    const auto seen = input_sample_tick_00f5d458 | (input_start_tick_00f5d4a4 ^ raw);
    const auto buttons = raw & seen;
    input_sample_tick_00f5d458 = seen;
    input_buttons_00f5d4e8 = buttons;
    const auto changed = previous ^ buttons;
    input_button_changes_00f5d4ec |= changed & buttons;
    input_previous_buttons_00f5d4a0 |= changed & previous;
    poll_busy.clear(std::memory_order_release);
}

}

#else
namespace nr2003::server {

extern volatile std::uint8_t platform_active_00f5c560;
extern volatile std::uint32_t input_count_00f5c278;
extern volatile std::uint32_t input_mask_00f5c27c;
extern volatile std::uint32_t input_sample_tick_00f5c4c8;
extern std::uint32_t input_raw_centers_00f5c4d0[16];
extern volatile std::uint32_t input_previous_buttons_00f5c510;
extern volatile std::uint32_t input_start_tick_00f5c514;
extern volatile std::uint32_t input_buttons_00f5c558;
extern volatile std::uint32_t input_button_changes_00f5c55c;

void __cdecl input_query_axes_005d1b00(std::uint32_t*, std::uint32_t);
void __cdecl input_update_axis_005cffe0(std::int32_t);
std::uint32_t __cdecl input_query_buttons_005d1bb0();

// Server.exe 005CFF50: ignore buttons held at reset until their first transition.
void __cdecl poll_platform_input_005cff50() {
    if (!platform_active_00f5c560) return;

    input_query_axes_005d1b00(input_raw_centers_00f5c4d0, input_mask_00f5c27c);
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5c278); ++axis)
        input_update_axis_005cffe0(axis);

    const auto previous = input_buttons_00f5c558;
    const auto raw = input_query_buttons_005d1bb0();
    const auto reset_buttons = input_start_tick_00f5c514;
    const auto seen = input_sample_tick_00f5c4c8 | (reset_buttons ^ raw);
    const auto buttons = raw & seen;
    input_sample_tick_00f5c4c8 = seen;
    input_buttons_00f5c558 = buttons;
    const auto changed = previous ^ buttons;
    input_button_changes_00f5c55c |= changed & buttons;
    input_previous_buttons_00f5c510 |= changed & previous;
}

}
#endif
