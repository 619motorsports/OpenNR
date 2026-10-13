#include "track_initialization.h"

#include <cassert>

namespace nr::physics {

void check_track_fpu() {
    const float seed = 17.25F;
    const float negative = -1.75F;
    const std::int32_t expected[4] = {-2, -2, -1, -1};
    for (std::uint32_t rounding = 0; rounding < 4; ++rounding) {
        TrackFpuState state;
        std::uint16_t before;
        __asm {
            fnstcw before
            fld dword ptr [seed]
        }
        save_track_fpu_0056772e(&state, rounding + 4U, 7U);
        std::uint16_t active;
        std::int32_t rounded;
        __asm {
            fnstcw active
            fld dword ptr [negative]
            fistp dword ptr [rounded]
        }
        const auto expected_control = static_cast<std::uint16_t>((rounding << 10) | 0x033F);
        assert((active & 0x0F3F) == expected_control);
        assert(rounded == expected[rounding]);
        restore_track_fpu_0056775d(&state);
        std::uint16_t restored;
        float restored_seed;
        __asm {
            fnstcw restored
            fstp dword ptr [restored_seed]
        }
        assert(restored == before);
        assert(restored_seed == seed);
    }
}

}
