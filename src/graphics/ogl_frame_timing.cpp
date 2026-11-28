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
struct Extended { std::uint8_t bytes[10]; };
struct TimingScratch { LARGE_INTEGER counter, frequency; std::uint64_t elapsed; };
static_assert(sizeof(TimingScratch) == 24);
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
    Extended seconds, old_sum, new_sum;
    if (ogl_frame_field<std::uint32_t>(owner, 0x5B8) == 0xFFFFFFFF) {
        __asm { fld dword ptr [ogl_image_zero_10065820] }
        __asm { fstp tbyte ptr seconds }
        ogl_frame_field<std::uint32_t>(owner, 0x5B8) = 0;
    } else {
        const auto previous_ms = ogl_frame_field<std::uint32_t>(owner, 0x5BC);
        scratch.elapsed = milliseconds - previous_ms;
        const auto previous_low = ogl_frame_field<std::uint32_t>(owner, 0x5C0);
        __asm {
            fild qword ptr scratch.elapsed
            fmul dword ptr [ogl_timing_seconds_100661b4]
            fstp tbyte ptr seconds
        }
        delta_low = timestamp_low - previous_low;
        const auto previous_high = ogl_frame_field<std::uint32_t>(owner, 0x5C4);
        delta_high = timestamp_high - previous_high - static_cast<std::uint32_t>(timestamp_low < previous_low);
    }
    auto* raw = static_cast<void*>(owner);
    __asm {
        mov eax, raw
        fld dword ptr [eax+1E4h]
        fstp tbyte ptr old_sum
    }
    ogl_frame_field<std::uint32_t>(owner, 0x5C0) = timestamp_low;
    const auto index = ogl_frame_field<std::uint32_t>(owner, 0x5B8);
    ogl_frame_field<std::uint32_t>(owner, 0x5BC) = milliseconds;
    auto total_low = ogl_frame_field<std::uint32_t>(owner, 0x5B0);
    ogl_frame_field<std::uint32_t>(owner, 0x5C4) = timestamp_high;
    auto* old_seconds = &ogl_frame_field<float>(owner, index * 4u + 4u);
    __asm {
        mov eax, raw
        mov edx, old_seconds
        fld tbyte ptr old_sum
        fsub dword ptr [edx]
        fstp dword ptr [eax+1E4h]
    }
    const auto removed_low = ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F0);
    const auto borrow = static_cast<std::uint32_t>(total_low < removed_low);
    total_low -= removed_low;
    ogl_frame_field<std::uint32_t>(owner, 0x5B0) = total_low;
    const auto removed_high = ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F4);
    const auto total_high = ogl_frame_field<std::uint32_t>(owner, 0x5B4);
    auto high = total_high - removed_high - borrow;
    total_low = ogl_frame_field<std::uint32_t>(owner, 0x5B0);
    __asm {
        mov eax, raw
        fld tbyte ptr seconds
        fadd dword ptr [eax+1E4h]
        fstp tbyte ptr new_sum
    }
    const auto added_low = total_low + delta_low;
    ogl_frame_field<std::uint32_t>(owner, 0x5B4) = high;
    high += delta_high + static_cast<std::uint32_t>(added_low < total_low);
    ogl_frame_field<std::uint32_t>(owner, 0x5B0) = added_low;
    ogl_frame_field<std::uint32_t>(owner, 0x5B4) = high;
    __asm {
        mov eax, raw
        fld tbyte ptr new_sum
        fstp dword ptr [eax+1E4h]
    }
    ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F0) = delta_low;
    ogl_frame_field<std::uint32_t>(owner, index * 8u + 0x1F4) = delta_high;
    const auto time_index = ogl_frame_field<std::uint32_t>(owner, 0x5B8);
    auto* time_slot = &ogl_frame_field<float>(owner, time_index * 4u + 4u);
    __asm {
        mov eax, time_slot
        fld tbyte ptr seconds
        fstp dword ptr [eax]
    }
    const auto next = ogl_frame_field<std::uint32_t>(owner, 0x5B8) + 1u;
    ogl_frame_field<std::uint32_t>(owner, 0x5B8) = next;
    if (static_cast<std::int32_t>(next) >= 120) {
        ogl_frame_field<std::uint8_t>(owner, 0x5C8) = 1;
        ogl_frame_field<std::uint32_t>(owner, 0x5B8) = 0;
    }
    const auto wrapped = ogl_frame_field<std::uint8_t>(owner, 0x5C8);
    std::uint16_t comparison = 0x4100;
    if (wrapped != 0) {
        __asm {
            mov edx, raw
            fld dword ptr [edx+1E4h]
            fcomp dword ptr [ogl_timing_epsilon_1006581c]
            fnstsw ax
            mov comparison, ax
        }
    }
    if ((comparison & 0x4100) == 0) {
        __asm {
            mov edx, raw
            fld dword ptr [ogl_timing_window_100661b0]
            fdiv dword ptr [edx+1E4h]
            fstp dword ptr [edx]
        }
    } else ogl_frame_field<std::uint32_t>(owner, 0) = 0;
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
    __asm {
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        mov eax, dword ptr [ecx]
        call dword ptr [eax+0C0h]
        fcom dword ptr [ogl_region_offset_scale_10065558]
        fnstsw ax
        and eax, 100h
        jnz low_value
        fcom dword ptr [ogl_upload_one_100653d0]
        fnstsw ax
        and eax, 4100h
        jnz high_compute
        fstp st(0)
        fld dword ptr [ogl_upload_one_100653d0]
    high_compute:
        fsub qword ptr [ogl_initial_math_10065560]
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        fmul dword ptr [ogl_timing_high_scale_100661ac]
        fadd dword ptr [ogl_upload_one_100653d0]
        fstp dword ptr [ecx+6Bh]
        jmp finished
    low_value:
        fcom dword ptr [ogl_image_zero_10065820]
        fnstsw ax
        test ah, 5
        jp low_compute
        fstp st(0)
        fld dword ptr [ogl_image_zero_10065820]
    low_compute:
        fmul dword ptr [ogl_timing_low_scale_10065818]
        mov ecx, dword ptr [ogl_renderer_interface_10079e64]
        fadd dword ptr [ogl_timing_bias_10065814]
        fstp dword ptr [ecx+6Bh]
    finished:
    }
}
}
#pragma optimize("", on)
