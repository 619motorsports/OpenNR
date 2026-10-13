#include "wave_compressed.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_wave_compressed_primitives() {
    CompressedWaveState state;
    std::memset(&state, 0xA5, sizeof(state));
    assert(initialize_compressed_state_004f0d60(&state) == &state);
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(&state);
    for (unsigned i = 0; i < sizeof(state); ++i)
        assert(bytes[i] == ((i < 4 || i >= 0x2E0) ? 0 : 0xA5));
    assert(tell_compressed_callback_004f0d50(&state) == 0);
    state.byte_offset = 0x1234567889ABCDEFull;
    assert(static_cast<std::uint32_t>(tell_compressed_callback_004f0d50(&state)) == 0x89ABCDEFu);
    const auto before = state;
    assert(close_compressed_callback_004f0d40(&state) == 0);
    assert(std::memcmp(&state, &before, sizeof(state)) == 0);
    assert(close_compressed_callback_004f0d40(nullptr) == 0);
    WaveBlock block{11, 314};
    dispose_wave_block_004f0f90(&block);
    assert(block.references == 11 && block.size == 314);
}

}
