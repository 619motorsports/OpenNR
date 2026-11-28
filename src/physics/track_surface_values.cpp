#include "track_surface_population.h"
#include "core/x87_trig.h"

#include <cstring>

#if defined(NR2003_SERVER_SURFACE_POPULATION)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl subdivide_surface_samples_0050fcd0(void*, float, float, float, float, float, float);
#else
namespace nr::physics {
#endif

// Main 0x00510100 / Server 0x0050FC10.
#if defined(NR2003_SERVER_SURFACE_POPULATION)
void __cdecl build_surface_sample_values_0050fc10(
    void* samples, const void* profile, float boundary, float span, std::int32_t count) {
    auto* const amplitudes = reinterpret_cast<float*>(server_zero_state_00760000 + (0x00bac970 - 0x00760000));
    auto* const lengths = server_zero_state_00760000 + (0x00ba6234 - 0x00760000);
    auto& next_sample = *reinterpret_cast<volatile float*>(server_zero_state_00760000 + (0x00ba635c - 0x00760000));
    auto& sample_index = *reinterpret_cast<volatile std::int32_t*>(server_zero_state_00760000 + (0x00bb2fcc - 0x00760000));
#else
void __cdecl build_surface_sample_values_00510100(
    void* samples, const void* profile, float boundary, float span, std::int32_t count) {
    auto* const amplitudes = surface_amplitudes_00bad900;
    auto* const lengths = reinterpret_cast<std::uint8_t*>(surface_lengths_00ba71c4);
    volatile float& next_sample = surface_next_sample_00ba72ec;
    volatile std::int32_t& sample_index = surface_sample_index_00bb3f5c;
#endif

    constexpr float milli = __builtin_bit_cast(float, 0x3a83126fu);
    const auto* const record = static_cast<const std::uint8_t*>(profile);
    for (unsigned i = 0; i < 4; ++i) {
        float value;
        std::memcpy(&value, record + 0x10 + i * sizeof(value), sizeof(value));
        nr2003::core::binding_store_float(amplitudes + i,
            nr2003::core::binding_multiply_float(nr2003::core::binding_load_float(value), milli));
    }
    for (unsigned i = 0; i < 4; ++i) {
        // These four fields are MOVs, not x87 loads: retain every payload bit.
        std::uint32_t word;
        std::memcpy(&word, record + 0x20 + i * sizeof(word), sizeof(word));
        std::memcpy(lengths + i * sizeof(word), &word, sizeof(word));
    }

    next_sample = 0.0f;
    sample_index = 0;
#if defined(NR2003_SERVER_SURFACE_POPULATION)
    subdivide_surface_samples_0050fcd0(samples, 0.0f, 0.0f, 0.0f, 0.0f, boundary, span);
#else
    subdivide_surface_samples_005101c0(samples, 0.0f, 0.0f, 0.0f, 0.0f, boundary, span);
#endif

    std::int32_t index = sample_index;
    while (index < count) {
        constexpr std::uint32_t zero = 0;
        auto* const cell = reinterpret_cast<void*>(
            reinterpret_cast<std::uintptr_t>(samples) + static_cast<std::uint32_t>(index) * 8u);
        std::memcpy(cell, &zero, sizeof(zero));
        index = __builtin_bit_cast(std::int32_t, static_cast<std::uint32_t>(sample_index) + 1u);
        sample_index = index;
    }
}

}
