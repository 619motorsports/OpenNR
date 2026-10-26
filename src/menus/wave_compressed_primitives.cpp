#include "wave_compressed.h"

namespace nr2003::menus {

// Main 004F0D40..004F0D42.
__declspec(noinline) std::int32_t __cdecl close_compressed_callback_004f0d40(CompressedWaveState*) {
    return 0;
}

// Main 004F0D50..004F0D5A reads only the low offset word.
__declspec(noinline) std::int32_t __cdecl tell_compressed_callback_004f0d50(CompressedWaveState* state) {
    return *reinterpret_cast<const volatile std::int32_t*>(&state->byte_offset);
}

// Main 004F0D60..004F0D7E retains the separate low and high offset stores.
__declspec(noinline) CompressedWaveState* __fastcall initialize_compressed_state_004f0d60(CompressedWaveState* state) {
    volatile auto* output = state;
    output->input.block = nullptr;
    auto* offset = reinterpret_cast<volatile std::uint32_t*>(&state->byte_offset);
    offset[0] = 0;
    offset[1] = 0;
    output->output_bytes = 0;
    output->valid = 0;
    return state;
}

// Main 004F0F90 contains only RET.
__declspec(noinline) void __fastcall dispose_wave_block_004f0f90(WaveBlock*) {}

}

