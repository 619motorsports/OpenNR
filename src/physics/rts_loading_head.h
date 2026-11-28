#pragma once
#include <cstdint>

namespace nr::physics {
// Unsized view at RTS 1002FD8C. The shared image mapping owns this address.
// Abort indices can leave the observed 72-byte window. Do not allocate it here.
extern std::uint8_t rts_loading_abort_state_1002fd8c[];
void** __cdecl rts_loading_info_head_10001ac0();
}
