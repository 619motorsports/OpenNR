#include "wave_factory.h"

namespace nr2003::menus {

namespace {
void release_block(WaveBlock* block) {
    if (!block) return;
    auto& references = static_cast<volatile WaveBlock*>(block)->references;
    references = references - 1u;
    if (references == 0) mem_free_005cfccc(block);
}

template<auto Allocate, auto Initialize>
WaveVoice* make_pcm_voice(const WaveBuffer& decoded, float scale, std::int32_t option) {
    auto* const voice = Allocate(0x2e);
    if (!voice) return nullptr;
    WaveBuffer copy;
    copy_wave_buffer_004ee120(&copy, nullptr, &decoded);
    return Initialize(voice, nullptr, scale, copy, option);
}

WaveVoice* make_compressed_voice(const WaveBuffer& input, float scale, std::int32_t option) {
    auto* const storage = allocate_compressed_state_004f0d80(0x2ed);
    if (!storage) return nullptr;
    auto* const state = initialize_compressed_state_004f0d60(storage);
    if (!state) return nullptr;
    std::uint16_t channels = 0;
    std::uint32_t rate = 0;
    if (read_compressed_wave_004edd70(&input, state, &channels, &rate) && channels == 1 && rate == 22050) {
        if (auto* const voice = allocate_wave_voice_004f10e0(0x2e)) {
            if (auto* const initialized = initialize_compressed_voice_004f0fa0(voice, nullptr, scale, option, state))
                return initialized;
        }
    }
    close_compressed_wave_004f0ef0(state);
    auto& input_block = *reinterpret_cast<WaveBlock* volatile*>(state);
    release_block(input_block);
    input_block = nullptr;
    free_compressed_state_004f0da0(state, 0x2ed);
    return nullptr;
}

WaveVoice* select_pcm_voice(const WaveBuffer& decoded, std::uint16_t tag, std::uint16_t channels,
    std::uint32_t rate, std::uint16_t bits, float scale, std::int32_t option) {
    if (tag != WAVE_FORMAT_PCM) return nullptr;
    if (channels == 1) {
        if (bits == 8) {
            switch (rate) {
            case 5512: return make_pcm_voice<allocate_wave_voice_004f1da0, initialize_wave_voice_004f1cc0>(decoded, scale, option);
            case 11025: return make_pcm_voice<allocate_wave_voice_004f2190, initialize_wave_voice_004f20b0>(decoded, scale, option);
            case 22050: return make_pcm_voice<allocate_wave_voice_004f1a60, initialize_wave_voice_004f1980>(decoded, scale, option);
            }
        } else if (bits == 16 && rate == 22050) {
            return make_pcm_voice<allocate_wave_voice_004f1710, initialize_wave_voice_004f1600>(decoded, scale, option);
        }
    } else if (channels == 2 && bits == 16 && rate == 22050) {
        return make_pcm_voice<allocate_wave_voice_004f1370, initialize_wave_voice_004f1260>(decoded, scale, option);
    }
    return nullptr;
}
}

// Main 004ED370..004ED677. Try compressed input only if the WAVE decode fails.
void* __cdecl create_wave_004ed370(PapyFile* file, float scale, std::int32_t option, std::int32_t size) {
    WaveBuffer input{};
    WaveVoice* voice = nullptr;
    if (read_wave_file_004edc80(file, &input, size)) {
        WaveBuffer decoded{};
        std::uint16_t tag = 0, channels = 0, bits = 0;
        std::uint32_t rate = 0;
        if (decode_wave_input_004edda0(&input, &decoded, &tag, &channels, &rate, &bits))
            voice = select_pcm_voice(decoded, tag, channels, rate, bits, scale, option);
        else
            voice = make_compressed_voice(input, scale, option);
        release_block(decoded.block);
    }
    release_block(input.block);
    return voice;
}

// Main 004EDD70..004EDD95. The decoder consumes the copied reference.
bool __cdecl read_compressed_wave_004edd70(const WaveBuffer* input, CompressedWaveState* state,
    std::uint16_t* channels, std::uint32_t* rate) {
    WaveBuffer copy;
    copy_wave_buffer_004ee190(&copy, nullptr, input);
    return !decode_compressed_wave_004f0dc0(state, nullptr, copy, channels, rate);
}

}

