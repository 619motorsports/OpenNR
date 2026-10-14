#include "wave_compressed_playback.h"

#include <cstring>

namespace nr2003::menus {

void __fastcall reset_compressed_decoder_004f0ea0(CompressedWaveState* state) {
    if (state->valid) {
        vorbis_pcm_seek_006befb2(state->decoder, 0);
        state->output_bytes = 0;
    }
}

void __fastcall seek_compressed_decoder_004f0ed0(CompressedWaveState* state, void*, std::uint32_t position) {
    if (state->valid) vorbis_pcm_seek_006befb2(state->decoder, static_cast<std::int64_t>(position));
}

std::uint32_t __fastcall read_compressed_decoder_004f0f10(
    CompressedWaveState* state, void*, void* output, std::uint32_t frames) {
    if (!state->valid) return 0;
    std::uint32_t channels;
    std::memcpy(&channels, reinterpret_cast<const std::uint8_t*>(state->info) + 4, sizeof(channels));
    auto remaining = channels * frames * 2U;
    std::uint32_t produced = 0;
    do {
        const auto count = vorbis_read_006befbe(state->decoder,
            reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(output) + produced),
            static_cast<std::int32_t>(remaining), 0, 2, 1, &state->bitstream);
        if (count <= 0) break;
        remaining -= static_cast<std::uint32_t>(count);
        produced += static_cast<std::uint32_t>(count);
    } while (static_cast<std::int32_t>(remaining) > 0);
    state->output_bytes += produced;
    return produced;
}

}
