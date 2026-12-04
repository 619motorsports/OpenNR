#pragma once

#include <cstdint>

namespace nr2003::menus {
std::int32_t __cdecl query_renderer_c8_005d3510();
std::int32_t __cdecl query_renderer_cc_005d3520();
std::int32_t __cdecl query_renderer_d0_005d3530();
std::uint8_t __cdecl query_renderer_d4_005d3540();
std::uint8_t __cdecl query_renderer_d8_005d3550();
std::int32_t __cdecl query_renderer_dc_005d3560();
// Tail-dispatches without changing the provider's return registers; the native caller tests AL.
std::uint8_t __cdecl query_renderer_188_005d4eb0();
std::uint32_t __cdecl forward_renderer_158_005d4ec0(std::uint32_t value);
// Tail-dispatches without spilling the provider's x87 ST0 result.
double __cdecl query_renderer_190_005d4fa0();
std::int32_t __cdecl classify_float_magnitude_00565b10(float value);
// Returns the EAX word left by the fourth slot-zero call.
std::uint32_t __cdecl dispatch_four_classified_floats_00566240(
    const void* receiver_holder, const void* float_source);
// Returns the last slot-zero result, or the incoming EAX word if all slots are null.
std::uint32_t __cdecl dispatch_optional_classified_floats_00566050(
    const void* receiver_holder, const void* float_source);
// Returns the EAX word left by the final classified-float dispatch.
std::uint32_t __cdecl render_route_zero_005660f0(
    const void* receiver_holder, const void* epoch_receiver);
// Maps [input min, input max] to [angle min, angle max] and returns radians in ST0.
float __cdecl clamp_and_scale_gauge_angle_0056f040(const float* bounds, float value);
// Returns the final secondary slot +8 result, or zero if that call is skipped.
std::uint32_t __cdecl dispatch_gauge_angles_0056edd0(
    const void* receiver_holder, const void* gauge_bounds, float first, float second,
    float third, float fourth, float fifth, float sixth);
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::int32_t __cdecl query_renderer_c8_005d3020();
std::int32_t __cdecl query_renderer_cc_005d3030();
std::int32_t __cdecl query_renderer_d0_005d3040();
std::uint8_t __cdecl query_renderer_d4_005d3050();
std::uint8_t __cdecl query_renderer_d8_005d3060();
std::int32_t __cdecl query_renderer_dc_005d3070();
// Tail-dispatches without changing the provider's return registers; the native caller tests AL.
std::uint8_t __cdecl query_renderer_188_005d49c0();
std::uint32_t __cdecl forward_renderer_158_005d49d0(std::uint32_t value);
// Tail-dispatches without spilling the provider's x87 ST0 result.
double __cdecl query_renderer_190_005d4ab0();
std::int32_t __cdecl classify_float_magnitude_00565620(float value);
// Returns the EAX word left by the fourth slot-zero call.
std::uint32_t __cdecl dispatch_four_classified_floats_00565d50(
    const void* receiver_holder, const void* float_source);
// Returns the last slot-zero result, or the incoming EAX word if all slots are null.
std::uint32_t __cdecl dispatch_optional_classified_floats_00565b60(
    const void* receiver_holder, const void* float_source);
// Returns the EAX word left by the final classified-float dispatch.
std::uint32_t __cdecl render_route_zero_00565c00(
    const void* receiver_holder, const void* epoch_receiver);
// Maps [input min, input max] to [angle min, angle max] and returns radians in ST0.
float __cdecl clamp_and_scale_gauge_angle_0056eb50(const float* bounds, float value);
// Returns the final secondary slot +8 result, or zero if that call is skipped.
std::uint32_t __cdecl dispatch_gauge_angles_0056e8e0(
    const void* receiver_holder, const void* gauge_bounds, float first, float second,
    float third, float fourth, float fifth, float sixth);
}
#endif
