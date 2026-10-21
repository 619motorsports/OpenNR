#pragma once
#include <cstdint>

namespace nr::physics {
// Shared loading head and abort stack; the owner contains 72 native bytes.
extern std::uint8_t rts_loading_abort_state_1002fd8c[];
void** __cdecl rts_loading_info_head_10001ac0();
}
