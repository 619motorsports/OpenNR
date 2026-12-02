#include "ogl_frame_timing.h"
#include "ogl_texture_interface.h"
#include "ogl_first_context.h"
#include "ogl_texture_upload.h"
#include "ogl_crt_format.h"

// Stock 1001CD3B calls the rdtsc thunk at 10057E16 (IAT 100652FC).
extern "C" std::uint64_t __cdecl ogl_rts_timestamp();
#pragma comment(linker, "/alternatename:_ogl_rts_timestamp=_rdtsc")

#pragma optimize("", off)
namespace nr::graphics {

// The next native field begins at 1007A509.
alignas(8) std::uint8_t ogl_frame_timing_10079f40[0x5c9];

namespace {
struct TimingScratch { LARGE_INTEGER counter, frequency; };
}

// rend_ogl.dll 1001CCA0..1001CCD0. The cycle history and other native holes remain untouched.
void* __fastcall construct_ogl_frame_timing_1001cca0(void* object) {
    ogl_frame_field<std::uint32_t>(object, 0) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x1E4) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x5B8) = 0xFFFFFFFF;
    ogl_frame_field<std::uint32_t>(object, 0x5BC) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x5C8) = 0;
    for (std::uint32_t index = 0; index < 120; ++index) ogl_frame_field<std::uint32_t>(object, index * 4u + 4u) = 0;
    return object;
}

// rend_ogl.dll 1001A370..1001A379.
void* __cdecl construct_ogl_global_frame_timing_1001a370() {
    return construct_ogl_frame_timing_1001cca0(ogl_frame_timing_10079f40);
}

// rend_ogl.dll 1001A360..1001A364.
void* __cdecl initialize_ogl_frame_timing_1001a360() {
    return construct_ogl_global_frame_timing_1001a370();
}

// rend_ogl.dll 1001CCE0..1001CF31. Preserve DWORD epochs and extended x87 values between rounded stores.
void __fastcall update_ogl_frame_timing_1001cce0(void* object) {
    void* volatile owner = object;
    TimingScratch scratch;
    std::uint32_t milliseconds;
    if (QueryPerformanceCounter(&scratch.counter) != 0 && QueryPerformanceFrequency(&scratch.frequency) != 0) {
        const auto counter_high = static_cast<std::uint32_t>(scratch.counter.HighPart);
        const auto counter_low = scratch.counter.LowPart;
        const auto product = ((static_cast<std::uint64_t>(counter_high) << 32) | counter_low) * 1000u;
        const auto divisor_high = static_cast<std::uint32_t>(scratch.frequency.HighPart);
        const auto divisor_low = scratch.frequency.LowPart;
        milliseconds = static_cast<std::uint32_t>(ogl_format_unsigned_divide_1005a3a0(
            static_cast<std::uint32_t>(product), static_cast<std::uint32_t>(product >> 32), divisor_low, divisor_high));
    } else milliseconds = GetTickCount();
    const auto timestamp = ogl_rts_timestamp();
    const auto timestamp_low = static_cast<std::uint32_t>(timestamp);
    const auto timestamp_high = static_cast<std::uint32_t>(timestamp >> 32);
    std::uint32_t delta_low = 0, delta_high = 0;
    double seconds = 0.0;
    if (ogl_frame_field<std::uint32_t>(owner, 0x5B8) == 0xFFFFFFFF) {
        seconds = ogl_image_zero_10065820;
        ogl_frame_field<std::uint32_t>(owner, 0x5B8) = 0;
    } else {
        const auto previous_ms = ogl_frame_field<std::uint32_t>(owner, 0x5BC);
        const std::uint64_t elapsed = milliseconds - previous_ms;
        const auto previous_low = ogl_frame_field<std::uint32_t>(owner, 0x5C0);
        seconds = static_cast<double>(elapsed) * ogl_timing_seconds_100661b4;
        delta_low = timestamp_low - previous_low;
        const auto previous_high = ogl_frame_field<std::uint32_t>(owner, 0x5C4);
        delta_high = timestamp_high - previous_high - static_cast<std::uint32_t>(timestamp_low < previous_low);
    }
    const double old_sum = ogl_frame_field<float>(owner, 0x1E4);
    ogl_frame_field<std::uint32_t>(owner, 0x5C0) = timestamp_low;
    const auto index = ogl_frame_field<std::uint32_t>(owner, 0x5B8);
    ogl_frame_field<std::uint32_t>(owner, 0x5BC) = milliseconds;
    auto total_low = ogl_frame_field<std::uint32_t>(owner, 0x5B0);
    ogl_frame_field<std::uint32_t>(owner, 0x5C4) = timestamp_high;
    ogl_frame_field<float>(owner, 0x1E4) = static_cast<float>(old_sum - ogl_frame_field<float>(owner, index * 4u + 4u));
    const auto removed_low = ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F0);
    const auto borrow = static_cast<std::uint32_t>(total_low < removed_low);
    total_low -= removed_low;
    ogl_frame_field<std::uint32_t>(owner, 0x5B0) = total_low;
    const auto removed_high = ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F4);
    const auto total_high = ogl_frame_field<std::uint32_t>(owner, 0x5B4);
    auto high = total_high - removed_high - borrow;
    total_low = ogl_frame_field<std::uint32_t>(owner, 0x5B0);
    const double new_sum = seconds + ogl_frame_field<float>(owner, 0x1E4);
    const auto added_low = total_low + delta_low;
    ogl_frame_field<std::uint32_t>(owner, 0x5B4) = high;
    high += delta_high + static_cast<std::uint32_t>(added_low < total_low);
    ogl_frame_field<std::uint32_t>(owner, 0x5B0) = added_low;
    ogl_frame_field<std::uint32_t>(owner, 0x5B4) = high;
    ogl_frame_field<float>(owner, 0x1E4) = static_cast<float>(new_sum);
    ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F0) = delta_low;
    ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F4) = delta_high;
    const auto time_index = ogl_frame_field<std::uint32_t>(owner, 0x5B8);
    ogl_frame_field<float>(owner, time_index * 4u + 4u) = static_cast<float>(seconds);
    const auto next = ogl_frame_field<std::uint32_t>(owner, 0x5B8) + 1u;
    ogl_frame_field<std::uint32_t>(owner, 0x5B8) = next;
    if (static_cast<std::int32_t>(next) >= 120) {
        ogl_frame_field<std::uint8_t>(owner, 0x5C8) = 1;
        ogl_frame_field<std::uint32_t>(owner, 0x5B8) = 0;
    }
    const auto wrapped = ogl_frame_field<std::uint8_t>(owner, 0x5C8);
    if (wrapped != 0 && ogl_frame_field<float>(owner, 0x1E4) > ogl_timing_epsilon_1006581c) {
        ogl_frame_field<float>(owner, 0) = ogl_timing_window_100661b0 / ogl_frame_field<float>(owner, 0x1E4);
    } else {
        ogl_frame_field<std::uint32_t>(owner, 0) = 0;
    }
    if (wrapped == 0) {
        auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
        ogl_frame_field<std::uint32_t>(current, 0x6B) = 0x3F800000;
        return;
    }
    const auto cycle_high = ogl_frame_field<std::uint32_t>(owner, 0x5B4);
    const auto cycle_low = ogl_frame_field<std::uint32_t>(owner, 0x5B0);
    const auto average = ogl_format_unsigned_divide_1005a3a0(cycle_low, cycle_high, 120, 0);
    ogl_frame_field<std::uint32_t>(owner, 0x1E8) = static_cast<std::uint32_t>(average);
    ogl_frame_field<std::uint32_t>(owner, 0x1EC) = static_cast<std::uint32_t>(average >> 32);
    using QueryBias = float (__thiscall*)(void*);
    auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
    auto* vtable = ogl_frame_field<void*>(current, 0);
    double value = ogl_frame_field<QueryBias>(vtable, 0xC0)(current);
    current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
    if (!(value < ogl_region_offset_scale_10065558)) {
        if (value > ogl_upload_one_100653d0) value = ogl_upload_one_100653d0;
        ogl_frame_field<float>(current, 0x6B) = static_cast<float>(
            (value - ogl_initial_math_10065560) * ogl_timing_high_scale_100661ac + ogl_upload_one_100653d0);
    } else {
        if (value < ogl_image_zero_10065820) value = ogl_image_zero_10065820;
        ogl_frame_field<float>(current, 0x6B) = static_cast<float>(
            value * ogl_timing_low_scale_10065818 + ogl_timing_bias_10065814);
    }
}
}
#pragma optimize("", on)
