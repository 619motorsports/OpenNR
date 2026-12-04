#include "track_initialization.h"

namespace nr::physics {

// 0056772E. FNSAVE also clears the x87 stack.
void __cdecl save_track_fpu_0056772e(TrackFpuState* state, std::uint32_t rounding,
                                      std::uint32_t precision) {
    __asm {
        mov eax, state
        fnsave [eax]
    }
    const auto control = static_cast<std::uint16_t>(0x3f | ((rounding & 3) << 10) |
                                                         ((precision & 3) << 8));
    __asm fldcw control
}

// 0056775D.
void __cdecl restore_track_fpu_0056775d(const TrackFpuState* state) {
    __asm {
        mov eax, state
        frstor [eax]
    }
}

}

