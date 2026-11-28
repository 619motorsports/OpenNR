#include "track_surface_population.h"
#include "core/x87_trig.h"

#if defined(NR2003_SERVER_SURFACE_POPULATION)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl midpoint_surface_sample_0050fdf0(float*, float*, float, float, float, float, float);
#else
namespace nr::physics {
#endif

namespace {
using nr2003::core::X87Order;
using nr2003::core::binding_add_float;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_float;

constexpr float sample_step = __builtin_bit_cast(float, 0x3e4ccccdu);
constexpr float half = 0.5f;

__forceinline float half_float(const volatile float& value) {
    float result;
    binding_store_float(&result, binding_multiply_float(binding_load_float(value), half));
    return result;
}
}

// Main 0x005101C0 / Server 0x0050FCD0; the two children share the live cursor.
#if defined(NR2003_SERVER_SURFACE_POPULATION)
void __cdecl subdivide_surface_samples_0050fcd0(
    void* samples, float start_height, float start_tangent, float end_height, float end_tangent,
    float boundary, float span) {
    auto& next_sample = *reinterpret_cast<float*>(server_zero_state_00760000 + (0x00ba635c - 0x00760000));
    auto& sample_index = *reinterpret_cast<volatile std::int32_t*>(server_zero_state_00760000 + (0x00bb2fcc - 0x00760000));
    constexpr auto midpoint = midpoint_surface_sample_0050fdf0;
    constexpr auto subdivide = subdivide_surface_samples_0050fcd0;
#else
void __cdecl subdivide_surface_samples_005101c0(
    void* samples, float start_height, float start_tangent, float end_height, float end_tangent,
    float boundary, float span) {
    auto& next_sample = surface_next_sample_00ba72ec;
    volatile std::int32_t& sample_index = surface_sample_index_00bb3f5c;
    constexpr auto midpoint = midpoint_surface_sample_005102e0;
    constexpr auto subdivide = subdivide_surface_samples_005101c0;
#endif
    __asm__ volatile("" : : "m"(samples), "m"(start_height), "m"(start_tangent), "m"(end_height),
                            "m"(end_tangent), "m"(boundary), "m"(span));
    auto* const homes = static_cast<std::uint8_t*>(__builtin_frame_address(0)) + 8;
    auto* const values = reinterpret_cast<float*>(homes + 4);
    const volatile float* const live = values;
    auto& sample_home = *reinterpret_cast<void* const volatile*>(homes);
    // Only strictly less is terminal; equality and unordered span take the split.
    if (binding_compare_float(binding_load_float(live[5]), sample_step) == X87Order::less) {
        auto* const output = sample_home;
        while (binding_compare_float(binding_load_float(live[4]), next_sample) == X87Order::greater) {
            const auto height = binding_load_float(live[0]);
            auto* const cell = reinterpret_cast<void*>(
                reinterpret_cast<std::uintptr_t>(output) + static_cast<std::uint32_t>(sample_index) * 8u);
            binding_store_float(cell, height);
            const auto advanced = binding_add_float(binding_load_float(next_sample), sample_step);
            sample_index = __builtin_bit_cast(std::int32_t, static_cast<std::uint32_t>(sample_index) + 1u);
            binding_store_float(&next_sample, advanced);
        }
        return;
    }

    const float last_height = live[2];
    const float first_height = live[0];
    float middle_height;
    midpoint(&middle_height, values + 2, first_height, live[1], last_height, live[3], live[5]);
    const float first_boundary = live[4];
    const float child_span = half_float(live[5]);
    static_cast<volatile float&>(values[5]) = child_span;
    const float first_end_tangent = half_float(live[2]);
    const float first_start_tangent = half_float(live[1]);
    auto* const output = sample_home;
    subdivide(output, first_height, first_start_tangent, middle_height, first_end_tangent, first_boundary, child_span);

    // The second boundary uses the half span already in the argument word.
    float second_boundary;
    binding_store_float(&second_boundary, binding_add_float(binding_load_float(live[5]), live[4]));
    const float second_height = middle_height;
    const float second_end_tangent = half_float(live[3]);
    const float second_start_tangent = half_float(live[2]);
    subdivide(output, second_height, second_start_tangent, last_height, second_end_tangent, second_boundary, child_span);
}

}
