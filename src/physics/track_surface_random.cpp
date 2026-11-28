#include "track_surface_population.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384,
              "The legacy return symbol requires binary80 in ST0");

#if !defined(NR2003_SERVER_SURFACE_POPULATION)
namespace nr2003::core {
long double __cdecl raw_main_normal(std::uint32_t)
    __asm__("?random_normal_005f56e0@core@nr2003@@YAXI@Z");
}
#endif

#if defined(NR2003_SERVER_SURFACE_POPULATION)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

long double __cdecl raw_surface_random_offset(float)
    __asm__("?surface_random_offset_0050feb0@server@nr2003@@YAXM@Z");
#else
namespace nr::physics {
long double __cdecl raw_surface_random_offset(float)
    __asm__("?surface_random_offset_005103a0@physics@nr@@YAXM@Z");
#endif

namespace {
using namespace nr2003::core;
constexpr float minimum_length = 0x1.0624dep-10f;
constexpr float minimum_band_width = 0x1.b7cdfep-34f;

long double offset_scale(volatile float& span, const volatile float* lengths, const volatile float* amplitudes) {
    if (binding_compare_float(binding_load_float(span), minimum_length) == X87Order::less)
        span = minimum_length;
    if (binding_compare_float(binding_load_float(lengths[0]), minimum_length) == X87Order::less)
        return 0.0L;

    const auto proportional_scale = [&](int band) {
        return binding_multiply_float(binding_divide_float(binding_load_float(span), lengths[band]), amplitudes[band]);
    };
    const auto first = binding_compare_float(binding_load_float(span), lengths[0]);
    if (first == X87Order::less || first == X87Order::equal)
        return proportional_scale(0);

    for (int band = 0; band < 3; ++band) {
        const auto width = binding_subtract_float(binding_load_float(lengths[band + 1]), lengths[band]);
        // The comparison uses the extended width, but division uses the float.
        float rounded_width;
        binding_copy_float(&rounded_width, width);
        const auto comparison = binding_compare_float(width, minimum_band_width);
        if (comparison == X87Order::less || comparison == X87Order::equal)
            return proportional_scale(band);
        if (binding_compare_float(binding_load_float(span), lengths[band + 1]) == X87Order::less) {
            const auto delta = binding_subtract_float(binding_load_float(span), lengths[band]);
            const auto fraction = binding_divide_float(delta, rounded_width);
            const auto amplitude_delta = binding_subtract_float(binding_load_float(amplitudes[band + 1]), amplitudes[band]);
            return binding_add_float(fraction * amplitude_delta, amplitudes[band]);
        }
    }
    return proportional_scale(3);
}
}

// Main 005103A0 / Server 0050FEB0: even a zero scale consumes one normal draw.
__declspec(noinline) long double __cdecl raw_surface_random_offset(float span_arg) {
    __asm__ volatile("" : : "m"(span_arg));
    auto* home = reinterpret_cast<float*>(static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8);
    auto& span = static_cast<volatile float&>(*home);
#if defined(NR2003_SERVER_SURFACE_POPULATION)
    const auto* lengths = reinterpret_cast<const float*>(server_zero_state_00760000 + (0x00ba6234 - 0x00760000));
    const auto* amplitudes = reinterpret_cast<const float*>(server_zero_state_00760000 + (0x00bac970 - 0x00760000));
#else
    const auto* lengths = surface_lengths_00ba71c4;
    const auto* amplitudes = surface_amplitudes_00bad900;
#endif
    binding_store_float(home, offset_scale(span, lengths, amplitudes));
#if defined(NR2003_SERVER_SURFACE_POPULATION)
    const long double normal = nr2003::core::server_random_normal_005f51f0(0);
#else
    const long double normal = nr2003::core::raw_main_normal(0);
#endif
    return binding_multiply_float(normal, span);
}

}
