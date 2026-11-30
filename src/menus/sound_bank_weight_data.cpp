#include "sound_bank_pcm.h"

namespace nr2003::menus {

const std::uint32_t sound_bank_weight_epsilon_006ea480 = 0x3727C5AC;

// Main 006EF6D8 is one qword shared by the mixer, ambient voices, and model sound.
alignas(8) const std::uint8_t sound_bank_mix_threshold_006ef6d8[8]{
    0x2d, 0x43, 0x1c, 0xeb, 0xe2, 0x36, 0x1a, 0x3f};

}
