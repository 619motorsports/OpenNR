#include "track_surface_population.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384,
              "The legacy offset result requires binary80 in ST0");

#if defined(NR2003_SERVER_SURFACE_POPULATION)
namespace nr2003::server {
long double __cdecl raw_surface_random_offset(float)
    __asm__("?surface_random_offset_0050feb0@server@nr2003@@YAXM@Z");

// server.exe 0050FDF0
void __cdecl midpoint_surface_sample_0050fdf0(
#else
namespace nr::physics {
long double __cdecl raw_surface_random_offset(float)
    __asm__("?surface_random_offset_005103a0@physics@nr@@YAXM@Z");

// NR2003.exe 005102E0
void __cdecl midpoint_surface_sample_005102e0(
#endif
    float* height_arg, float* slope_arg, float left_arg, float left_slope_arg,
    float right_arg, float right_slope_arg, float span_arg) {
    using namespace nr2003::core;
    __asm__ volatile("" : : "m"(height_arg), "m"(slope_arg), "m"(left_arg), "m"(left_slope_arg),
                            "m"(right_arg), "m"(right_slope_arg), "m"(span_arg));
    auto* const homes = static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8;
    auto* const values = reinterpret_cast<float*>(homes + 8);
    const volatile float* const live = values;
    constexpr float height_limit = 0x1.99999ap-5f;
    constexpr float three = 3.f;
    constexpr float eighth = 0.125f;
    constexpr float quarter = 0.25f;
    constexpr float half = 0.5f;
    constexpr float three_quarters = 0.75f;

    const auto height_delta = binding_subtract_float(binding_load_float(live[0]), live[2]);
    float cubic;
    binding_store_float(&cubic, binding_add_float(binding_add_float(height_delta + height_delta, live[1]), live[3]));
    const auto right_delta = binding_subtract_float(binding_load_float(live[2]), live[0]);
    const auto triple_delta = binding_multiply_float(right_delta, three);
    const auto tangent = binding_load_float(live[1]);
    binding_store_float(values + 2, binding_subtract_float(triple_delta - (tangent + tangent), live[3]));

    const auto offset = raw_surface_random_offset(live[4]);
    const auto quarter_quadratic = binding_multiply_float(binding_load_float(live[2]), quarter);
    const auto eighth_cubic = binding_multiply_float(binding_load_float(cubic), eighth);
    const auto half_tangent = binding_multiply_float(binding_load_float(live[1]), half);
    auto value = binding_add_float((quarter_quadratic + eighth_cubic) + half_tangent, live[0]) + offset;
    if (binding_compare_float(value, height_limit) == X87Order::greater)
        value = height_limit;
    // The native call leaves the lower clamp and the quadratic in the argument homes.
    static_cast<volatile float&>(values[0]) = -height_limit;
    if (binding_compare_float(value, live[0]) == X87Order::less)
        value = binding_load_float(live[0]);
    auto* height = *reinterpret_cast<float* const volatile*>(homes);
    auto* slope = *reinterpret_cast<float* const volatile*>(homes + 4);
    binding_store_float(height, value);
    const auto cubic_slope = binding_multiply_float(binding_load_float(cubic), three_quarters);
    binding_store_float(slope, binding_add_float(binding_add_float(cubic_slope, live[2]), live[1]));
}

}
