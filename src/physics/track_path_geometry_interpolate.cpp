#include "track_path_geometry_dependencies.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::core {
#endif
namespace {
template<class T>
T controller_cell(const void* table, std::uint32_t offset) {
    const auto address = reinterpret_cast<std::uintptr_t>(table) + offset;
    return *reinterpret_cast<const volatile T*>(address);
}

__declspec(noinline) long double __fastcall controller_curve(const void* table, std::uint32_t input) {
    const long double offset = static_cast<long double>(__builtin_bit_cast(float, input)) - controller_cell<float>(table, 0);
    const long double position = offset * controller_cell<float>(table, 4);
    std::int32_t index;
    __asm__ volatile("fistl %0" : "=m"(index) : "t"(position));

    long double anchor;
    if (index < 0) {
        index = 0;
        anchor = 0.0L;
    } else if (index > controller_cell<std::int32_t>(table, 8)) {
        anchor = controller_cell<std::int32_t>(table, 8);
        index = controller_cell<std::int32_t>(table, 8);
    } else {
        anchor = index;
    }
    const auto step = position - anchor;
    const auto sample = 0x0cu + 4u * static_cast<std::uint32_t>(index);
    const auto delta = static_cast<long double>(controller_cell<float>(table, sample + 4)) -
                       controller_cell<float>(table, sample);
    const auto change = delta * step;
    return change + controller_cell<float>(table, sample);
}
}

// Main 005677D1 / Server 005672E1. The caller keeps EDX live.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) long double __cdecl interpolate_track_controller_005672e1(const void*, float) {
#else
__declspec(naked) long double __cdecl interpolate_track_controller_005677d1(const void*, float) {
#endif
    __asm {
        push edx
        mov ecx, [esp + 8]
        mov edx, [esp + 12]
        call controller_curve
        pop edx
        ret
    }
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr float input_zero = 0.0f;
constexpr float travel_limit = 0x1.6c2268p-3f;
constexpr auto evaluate_controller = interpolate_track_controller_005672e1;
#else
const auto& input_zero = track_zero_006ea454;
const auto& travel_limit = *reinterpret_cast<const volatile float*>(track_path_constant_006ec748);
constexpr auto evaluate_controller = nr2003::core::interpolate_track_controller_005677d1;
#endif

const void* controller_at(const void* model, unsigned offset) {
    const auto* bytes = static_cast<const unsigned char*>(model);
    return *reinterpret_cast<const void* const volatile*>(bytes + offset);
}

bool below_zero(long double value) {
    std::uint16_t status;
    // FCOM, unlike FUCOM, raises invalid for a quiet NaN.
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status)
                     : "t"(value), "m"(input_zero) : "st");
    return (status & 0x0500u) == 0x0100u;
}

float clamped_travel(float input) {
    if (below_zero(input)) input = 0.0f;
    const long double remaining = static_cast<long double>(travel_limit) - input;
    volatile float rounded = static_cast<float>(remaining);
    return below_zero(remaining) ? 0.0f : rounded;
}
}

// Main and Server 004108B0 / 004108D0.
long double __cdecl interpolate_track_path_front_raw_004108b0(const void* model, float input) {
    [[clang::musttail]] return evaluate_controller(controller_at(model, 0x12c), input);
}

long double __cdecl interpolate_track_path_rear_raw_004108d0(const void* model, float input) {
    [[clang::musttail]] return evaluate_controller(controller_at(model, 0x130), input);
}

// Main and Server 00410A90 / 00410AE0.
long double __cdecl interpolate_track_path_front_00410a90(const void* model, float input) {
    const auto travel = clamped_travel(input);
    [[clang::musttail]] return interpolate_track_path_front_raw_004108b0(model, travel);
}

long double __cdecl interpolate_track_path_rear_00410ae0(const void* model, float input) {
    const auto travel = clamped_travel(input);
    [[clang::musttail]] return interpolate_track_path_rear_raw_004108d0(model, travel);
}
}
