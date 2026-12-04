#include "track_initialization.h"

#include <cfloat>
#include <cstdint>
#include <cstring>

namespace nr::physics {

// Main 0056772E / Server 0056723E.
// Save the current FPU control word into TrackFpuState and apply the requested
// x87 rounding mode (0=nearest, 1=down, 2=up, 3=chop) and precision
// (0=24-bit, 2=53-bit, 3=64-bit) with all FP exceptions masked.
void __cdecl save_track_fpu_0056772e(TrackFpuState* state, std::uint32_t rounding,
                                     std::uint32_t precision) {
    std::memset(state, 0, sizeof(*state));
    state->words[0] = _control87(0u, 0u);

    unsigned int rc = _RC_NEAR;
    switch (rounding & 3u) {
        case 0u: rc = _RC_NEAR; break;
        case 1u: rc = _RC_DOWN; break;
        case 2u: rc = _RC_UP;   break;
        case 3u: rc = _RC_CHOP; break;
    }

    unsigned int pc = _PC_64;
    switch (precision & 3u) {
        case 0u: pc = _PC_24; break;
        case 2u: pc = _PC_53; break;
        case 3u: pc = _PC_64; break;
        default: pc = _PC_64; break;
    }

    _control87(rc | pc | _MCW_EM, _MCW_RC | _MCW_PC | _MCW_EM);
}

// Main 0056775D / Server 0056726D.
// Restore the FPU control word previously saved by save_track_fpu_0056772e.
void __cdecl restore_track_fpu_0056775d(const TrackFpuState* state) {
    _control87(state->words[0], _MCW_RC | _MCW_PC | _MCW_EM);
}

} // namespace nr::physics
