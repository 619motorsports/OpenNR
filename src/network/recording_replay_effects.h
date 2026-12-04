#pragma once
#include <cstdint>

namespace nr2003::network {
// The step is an unconverted binary32 word; seeking uses only the low byte.
void __cdecl update_replay_effects_00507c90(std::uint32_t step_bits, std::uint8_t seeking);

// When already playing, these replace the incoming word and tail-enter 00503480.
void __cdecl step_replay_forward_00502870(std::int32_t);
void __cdecl step_replay_reverse_00502900(std::int32_t);
}
