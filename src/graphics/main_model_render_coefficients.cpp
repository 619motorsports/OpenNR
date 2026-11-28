#include "main_model_render_preparation.h"
#include "core/server_startup_data.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr2003::core {
extern volatile float tire_sound_defaults_0074ca08[32];
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#define SURFACE_COEFFICIENTS update_model_render_surface_coefficients_00556940
#else
namespace nr2003::network {
#define SURFACE_COEFFICIENTS update_model_render_surface_coefficients_00556e30
#endif

namespace {
using core::X87Order;
using core::binding_add_float;
using core::binding_compare_double;
using core::binding_compare_float;
using core::binding_divide_float;
using core::binding_load_float;
using core::binding_multiply_float;
using core::binding_store_float;
using core::binding_subtract_float;
using core::binding_subtract_from_float;

constexpr float one = 1.0f, zero = 0.0f;
constexpr std::uint32_t one_bits = 0x3f800000u;
constexpr double blend_threshold = 0x1.a36e2eb1c432dp-14;

#pragma pack(push, 1)
struct CoefficientWord { std::uint32_t bits; };
#pragma pack(pop)

volatile CoefficientWord& word_at(std::uintptr_t address) {
    return *reinterpret_cast<volatile CoefficientWord*>(address);
}

const volatile float& float_at(const volatile void* base, std::uint32_t offset = 0) {
    return *reinterpret_cast<const volatile float*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

#if defined(NR2003_SERVER_FOREGROUND)
const volatile auto* const defaults = tire_sound_state_0074ba6c + 1;
const volatile auto& track_scale = tire_sound_state_0074ba6c[0];
const auto* const crossfade_min = server_zero_state_00760000 + 0x4a0550;
const auto* const volume_min = server_zero_state_00760000 + 0x4a0560;
#else
const volatile auto* const defaults = core::tire_sound_defaults_0074ca08;
const auto* const crossfade_min = preparation_state_00c014e0;
const auto* const volume_min = preparation_state_00c014f0;
#endif

__forceinline X87Order compare_keep(long double& value, const volatile float& bound) {
    unsigned short status;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status), "+t"(value) : "m"(bound));
    return static_cast<X87Order>(status & 0x4500u);
}

__forceinline X87Order store_then_compare(volatile CoefficientWord& output, long double value) {
    unsigned short status;
    __asm__ volatile("fsts %1; fcomps %3; fnstsw %%ax"
                     : "=a"(status), "=m"(output) : "t"(value), "m"(one) : "st");
    return static_cast<X87Order>(status & 0x4500u);
}

__forceinline X87Order compare_then_store(long double& value, volatile CoefficientWord& output) {
    unsigned short status;
    __asm__ volatile("fcoms %3; fsts %2; fnstsw %%ax"
                     : "=a"(status), "+t"(value), "=m"(output) : "m"(one));
    return static_cast<X87Order>(status & 0x4500u);
}

__forceinline void discard(long double value) {
    __asm__ volatile("fstp %%st(0)" : : "t"(value) : "st");
}

__forceinline long double normalize(long double value, const volatile float& low,
                                    const volatile float& high) {
    const auto numerator = binding_subtract_float(value, low);
    const auto denominator = binding_subtract_float(binding_load_float(high), low);
    return numerator / denominator;
}

__forceinline long double clamp_blend(long double blend) {
    if (compare_keep(blend, one) == X87Order::greater) {
        discard(blend);
        return binding_load_float(one);
    }
    if (compare_keep(blend, zero) == X87Order::less) {
        discard(blend);
        return binding_load_float(zero);
    }
    return blend;
}
}

// Main 00556E30 / Server 00556940 differ only in absolute operands.
__declspec(noinline) void __cdecl SURFACE_COEFFICIENTS(
    void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    const auto home = reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0)) + 8;
    const auto model = word_at(home).bits;
    const auto row = model + word_at(home + 4).bits * 4u;
    const auto material = word_at(home + 8).bits;
    auto& volume_output = word_at(row + 0x11cb);
    auto& pitch_output = word_at(row + 0x11db);
    auto& blend_output = word_at(row + 0x11eb);
    word_at(row + 0x120b).bits = material;

    const auto material_offset = material * 4u;
    // The initialized offsets are relative to Main 0074CA08 / Server 0074BA70.
    const auto& volume_low = float_at(volume_min, material_offset);
    const auto& volume_high = float_at(defaults, 0x24 + material_offset);
    const auto& crossfade_low = float_at(crossfade_min, material_offset);
    const auto& crossfade_high = float_at(defaults, 0x14 + material_offset);
    if (binding_compare_float(binding_load_float(volume_high), volume_low) != X87Order::greater ||
        binding_compare_float(binding_load_float(crossfade_high), crossfade_low) != X87Order::greater ||
        material == 0) {
        volume_output.bits = 0;
        return;
    }
    if (material > 4) return;

    const auto& first_sample = float_at(reinterpret_cast<const void*>(home + 0x0c));
    const auto& second_sample = float_at(reinterpret_cast<const void*>(home + 0x10));
    const auto& pitch_input = float_at(reinterpret_cast<const void*>(home + 0x14));
    const bool asphalt = material == 1;
    long double blend;
    if (asphalt) {
#if !defined(NR2003_SERVER_FOREGROUND)
        const auto& track_scale = float_at(&preparation_state_0074ca04);
#endif
        blend = normalize(binding_load_float(second_sample), crossfade_low, crossfade_high);
        blend = clamp_blend(binding_multiply_float(blend, track_scale));
    } else if (binding_compare_double(binding_load_float(first_sample), &blend_threshold) == X87Order::less) {
        blend = binding_load_float(one);
    } else {
        blend = binding_divide_float(binding_load_float(second_sample), first_sample);
        if (compare_keep(blend, crossfade_high) == X87Order::greater) {
            discard(blend);
            blend = binding_load_float(one);
        } else {
            blend = clamp_blend(binding_divide_float(blend, crossfade_high));
        }
    }

    const auto first_term = binding_multiply_float(binding_load_float(one) - blend, first_sample);
    const auto second_term = binding_multiply_float(blend, second_sample);
    auto sample = first_term + second_term;
    if (asphalt) {
        if (compare_keep(sample, volume_low) != X87Order::greater) {
            discard(sample);
            discard(blend);
            volume_output.bits = 0;
            return;
        }
    } else {
        // The caller's argument slots are live, even on the early return.
        binding_store_float(reinterpret_cast<void*>(home + 0x0c), sample);
        const auto reference = binding_load_float(float_at(defaults, 0x54 + material_offset));
        const auto reference_order = store_then_compare(word_at(home + 0x10), reference);
        if (reference_order == X87Order::less || reference_order == X87Order::unordered ||
            binding_compare_float(binding_load_float(first_sample), volume_low) != X87Order::greater) {
            discard(blend);
            volume_output.bits = 0;
            return;
        }
        sample = binding_load_float(first_sample);
    }

    const auto volume = normalize(sample, volume_low, volume_high);
    if (store_then_compare(volume_output, volume) == X87Order::greater)
        volume_output.bits = one_bits;

    if (compare_then_store(blend, blend_output) == X87Order::greater) {
        discard(blend);
        blend_output.bits = one_bits;
    } else if (binding_compare_float(blend, zero) == X87Order::less) {
        blend_output.bits = 0;
    }

    const auto& pitch_low = float_at(defaults, 0x34 + material_offset);
    if (asphalt) {
        const auto& pitch_start = float_at(defaults, 0x78);
        const auto& pitch_end = float_at(defaults, 0x7c);
        if (binding_compare_float(binding_load_float(pitch_input), pitch_start) != X87Order::greater) {
            pitch_output.bits = one_bits;
            return;
        }
        if (binding_compare_float(binding_load_float(pitch_input), pitch_end) != X87Order::greater) {
            const auto fraction = normalize(binding_load_float(pitch_input), pitch_start, pitch_end);
            const auto fade = binding_subtract_from_float(fraction, one);
            auto pitch = (fade * fade) * fade;
            if (compare_then_store(pitch, pitch_output) == X87Order::greater) {
                discard(pitch);
                pitch_output.bits = one_bits;
                return;
            }
            if (binding_compare_float(pitch, pitch_low) != X87Order::less) return;
        }
        pitch_output.bits = word_at(reinterpret_cast<std::uintptr_t>(&pitch_low)).bits;
        return;
    }

    const auto motion = word_at(model + 0x5ae).bits;
    const auto* const velocity = reinterpret_cast<const void*>(motion);
    const auto x = binding_load_float(float_at(velocity, 0x44));
    const auto y = binding_load_float(float_at(velocity, 0x48));
    const auto y_squared = y * y;
    const auto x_squared = x * x;
    auto pitch = __builtin_sqrtl(y_squared + x_squared);
    pitch = binding_divide_float(pitch, second_sample);
    pitch = binding_subtract_float(pitch, one);
    pitch = binding_multiply_float(pitch, float_at(defaults, 0x64 + material_offset));
    pitch = binding_add_float(pitch, one);

    const auto& pitch_high = float_at(defaults, 0x44 + material_offset);
    if (compare_keep(pitch, pitch_high) == X87Order::greater) {
        discard(pitch);
        pitch = binding_load_float(pitch_high);
    } else if (compare_keep(pitch, pitch_low) == X87Order::less) {
        discard(pitch);
        pitch = binding_load_float(pitch_low);
    }
    binding_store_float(const_cast<CoefficientWord*>(&pitch_output), pitch);
}
}
