#include "track_surface_population.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_track_surface_population() {
    using namespace nr2003::core;
    const std::uint32_t saved_seeds[2] = {random_seeds_00f6eae4[0], random_seeds_00f6eae4[1]};
    std::uint32_t saved_amplitudes[4];
    std::uint32_t saved_lengths[4];
    std::uint32_t saved_next;
    std::memcpy(saved_amplitudes, surface_amplitudes_00bad900, sizeof(saved_amplitudes));
    std::memcpy(saved_lengths, surface_lengths_00ba71c4, sizeof(saved_lengths));
    std::memcpy(&saved_next, &surface_next_sample_00ba72ec, sizeof(saved_next));
    const auto saved_index = surface_sample_index_00bb3f5c;
    const auto saved_count = track_segment_count_00bad920;
    auto* const saved_segments = track_segments_00bcf734;
    alignas(4) std::uint32_t saved_fpu[27]{};
    const std::uint16_t fixture_control = 0x027F;
    std::uint64_t uniform_bits{};
    std::uint64_t normal_bits{};
    std::uint64_t repeated_bits{};
    __asm {
        FNSAVE saved_fpu
        FLDCW fixture_control
        FLD1
    }

    seed_random_005f5650(1, 0);
    seed_random_005f5650(2, 1);
    assert(static_cast<std::uint32_t>(random_integer_005f5670(0)) == 0x3C88596CU);
    assert(static_cast<std::uint32_t>(random_integer_005f5670(0)) == 0x5E8885DBU);
    assert(random_seeds_00f6eae4[1] == 2);
    seed_random_005f5650(3, 0xFFFFFFFFU);
    assert(static_cast<std::uint32_t>(random_integer_005f5670(2)) == 0x3CBB2586U);
    assert(random_seeds_00f6eae4[1] == 2);
    seed_random_005f5650(1, 0);
    __asm {
        PUSH 0
        CALL random_uniform_005f56b0
        ADD ESP, 4
        FSTP qword ptr uniform_bits
    }
    assert(uniform_bits == 0x3FDE442CB6800000ULL);
    seed_random_005f5650(1, 0);
    __asm {
        PUSH 0
        CALL random_normal_005f56e0
        ADD ESP, 4
        FSTP qword ptr normal_bits
    }
    assert(random_seeds_00f6eae4[0] == 0x5E8885DBU);
    // Seed one's second uniform draw exceeds one-half: the normal result is positive.
    assert((normal_bits >> 63) == 0);
    assert(((normal_bits >> 52) & 0x7FFU) < 0x7FFU);
    seed_random_005f5650(1, 0);
    __asm {
        PUSH 0
        CALL random_normal_005f56e0
        ADD ESP, 4
        FSTP qword ptr repeated_bits
    }
    assert(normal_bits == repeated_bits);

    // The empty branch uses the original RNG, but no track record or allocator.
    track_segment_count_00bad920 = 0;
    track_segments_00bcf734 = nullptr;
    seed_random_005f5650(1, 0);
    populate_track_surface_samples_005105c0(nullptr);
    assert(random_seeds_00f6eae4[0] == 0x3C88596CU);

    std::uint32_t samples[16];
    for (auto& sample : samples) sample = 0xA5A5A5A5U;
    seed_random_005f5650(1, 0);
    build_surface_sample_values_00510100(samples, surface_default_record_006f45e0, 0.0F, 0.4F, 8);
    assert(surface_sample_index_00bb3f5c == 8);
    for (std::uint32_t index = 0; index != 8; ++index) {
        assert((samples[index * 2] & 0x7FFFFFFFU) <= surface_limit_006f45dc);
        assert(samples[index * 2 + 1] == 0xA5A5A5A5U);
    }

    std::uint16_t control_after{};
    std::uint32_t live_bits{};
    __asm {
        FNSTCW control_after
        FSTP dword ptr live_bits
        FRSTOR saved_fpu
    }
    random_seeds_00f6eae4[0] = saved_seeds[0];
    random_seeds_00f6eae4[1] = saved_seeds[1];
    std::memcpy(surface_amplitudes_00bad900, saved_amplitudes, sizeof(saved_amplitudes));
    std::memcpy(surface_lengths_00ba71c4, saved_lengths, sizeof(saved_lengths));
    std::memcpy(&surface_next_sample_00ba72ec, &saved_next, sizeof(saved_next));
    surface_sample_index_00bb3f5c = saved_index;
    track_segment_count_00bad920 = saved_count;
    track_segments_00bcf734 = saved_segments;
    assert(control_after == fixture_control);
    assert(live_bits == 0x3F800000U);
}

}
