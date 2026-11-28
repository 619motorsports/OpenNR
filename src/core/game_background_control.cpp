#include "game_background.h"

namespace nr2003::core {

// 005676F0. FSTCW waits for pending x87 exceptions.
std::uint32_t __cdecl game_control_word_005676f0() {
    std::uint16_t control;
    __asm fstcw control
    return control;
}

// 00567704. FNINIT clears the whole x87 state.
void __cdecl reset_game_control_word_00567704(std::uint32_t rounding, std::uint32_t precision) {
    __asm fninit
    const auto control = static_cast<std::uint16_t>(0x3f | ((rounding & 3) << 10) |
                                                         ((precision & 3) << 8));
    __asm fldcw control
}

}
