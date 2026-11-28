#include "wave_factory.h"
#include "wave_compressed.h"

#if defined(NR2003_SERVER_AUDIO)
#include "wave_voice_pool.h"
#include "runtime/rts.h"

#define NR2003_WAVE(main, server) server
#define NR2003_WAVE_POOL(main) allocate_server_wave_voice
namespace nr2003::server {
using namespace menus;
using WaveFile = ::PapyFile;

extern WaveVoicePool* wave_voice_pool_00a564a0;
extern CompressedWavePool* compressed_wave_pool_00acb91c;

namespace {
// The six stock allocators have identical bodies and use one Server pool.
WaveVoice* __cdecl allocate_server_wave_voice(std::uint32_t) {
    return pop_wave_pool_item<WaveVoice>(*static_cast<WaveVoicePool* volatile&>(wave_voice_pool_00a564a0));
}
}

CompressedWaveState* __cdecl allocate_compressed_state_004f0890(std::uint32_t) {
    return pop_wave_pool_item<CompressedWaveState>(
        *static_cast<CompressedWavePool* volatile&>(compressed_wave_pool_00acb91c));
}
#else

namespace nr2003::menus {
using WaveFile = PapyFile;
#define NR2003_WAVE(main, server) main
#define NR2003_WAVE_POOL(main) main
#endif

namespace {
void release_block(WaveBlock* block) {
    if (!block) return;
    auto& references = static_cast<volatile WaveBlock*>(block)->references;
    references = references - 1u;
    if (references == 0) NR2003_WAVE(mem_free_005cfccc, ::_memFree)(block);
}

template<auto Allocate, auto Initialize>
WaveVoice* make_pcm_voice(const WaveBuffer& decoded, float scale, std::int32_t option) {
    auto* const voice = Allocate(0x2e);
    if (!voice) return nullptr;
    WaveBuffer copy;
    NR2003_WAVE(copy_wave_buffer_004ee120, copy_wave_buffer_004edc30)(&copy, nullptr, &decoded);
    return Initialize(voice, nullptr, scale, copy, option);
}

WaveVoice* make_compressed_voice(const WaveBuffer& input, float scale, std::int32_t option) {
    auto* const storage = NR2003_WAVE(allocate_compressed_state_004f0d80, allocate_compressed_state_004f0890)(0x2ed);
    if (!storage) return nullptr;
    auto* const state = NR2003_WAVE(initialize_compressed_state_004f0d60, initialize_compressed_state_004f0870)(storage);
    if (!state) return nullptr;
    std::uint16_t channels = 0;
    std::uint32_t rate = 0;
    if (NR2003_WAVE(read_compressed_wave_004edd70, read_compressed_wave_004ed880)(
            &input, state, &channels, &rate) && channels == 1 && rate == 22050) {
        if (auto* const voice = NR2003_WAVE_POOL(allocate_wave_voice_004f10e0)(0x2e)) {
            if (auto* const initialized = NR2003_WAVE(initialize_compressed_voice_004f0fa0,
                    initialize_compressed_voice_004f0ab0)(voice, nullptr, scale, option, state))
                return initialized;
        }
    }
    NR2003_WAVE(close_compressed_wave_004f0ef0, close_compressed_wave_004f0a00)(state);
    auto& input_block = *reinterpret_cast<WaveBlock* volatile*>(state);
    release_block(input_block);
    input_block = nullptr;
    NR2003_WAVE(free_compressed_state_004f0da0, free_compressed_state_004f08b0)(state, 0x2ed);
    return nullptr;
}

WaveVoice* select_pcm_voice(const WaveBuffer& decoded, std::uint16_t tag, std::uint16_t channels,
    std::uint32_t rate, std::uint16_t bits, float scale, std::int32_t option) {
    if (tag != WAVE_FORMAT_PCM) return nullptr;
    if (channels == 1) {
        if (bits == 8) {
            switch (rate) {
            case 5512:
                return make_pcm_voice<NR2003_WAVE_POOL(allocate_wave_voice_004f1da0),
                    NR2003_WAVE(initialize_wave_voice_004f1cc0, initialize_wave_voice_004f17d0)>(decoded, scale, option);
            case 11025:
                return make_pcm_voice<NR2003_WAVE_POOL(allocate_wave_voice_004f2190),
                    NR2003_WAVE(initialize_wave_voice_004f20b0, initialize_wave_voice_004f1bc0)>(decoded, scale, option);
            case 22050:
                return make_pcm_voice<NR2003_WAVE_POOL(allocate_wave_voice_004f1a60),
                    NR2003_WAVE(initialize_wave_voice_004f1980, initialize_wave_voice_004f1490)>(decoded, scale, option);
            }
        } else if (bits == 16 && rate == 22050) {
            return make_pcm_voice<NR2003_WAVE_POOL(allocate_wave_voice_004f1710),
                NR2003_WAVE(initialize_wave_voice_004f1600, initialize_wave_voice_004f1110)>(decoded, scale, option);
        }
    } else if (channels == 2 && bits == 16 && rate == 22050) {
        return make_pcm_voice<NR2003_WAVE_POOL(allocate_wave_voice_004f1370),
            NR2003_WAVE(initialize_wave_voice_004f1260, initialize_wave_voice_004f0d70)>(decoded, scale, option);
    }
    return nullptr;
}
}

// Main 004ED370 / Server 004ECE80. Try compressed input only if WAVE decode fails.
void* __cdecl NR2003_WAVE(create_wave_004ed370, create_sound_sample_from_file_004ece80)(
    WaveFile* file, float scale, std::int32_t option, std::int32_t size) {
    WaveBuffer input{};
    WaveVoice* voice = nullptr;
    if (NR2003_WAVE(read_wave_file_004edc80, read_wave_file_004ed790)(file, &input, size)) {
        WaveBuffer decoded{};
        std::uint16_t tag = 0, channels = 0, bits = 0;
        std::uint32_t rate = 0;
        if (NR2003_WAVE(decode_wave_input_004edda0, decode_wave_input_004ed8b0)(
                &input, &decoded, &tag, &channels, &rate, &bits))
            voice = select_pcm_voice(decoded, tag, channels, rate, bits, scale, option);
        else
            voice = make_compressed_voice(input, scale, option);
        release_block(decoded.block);
    }
    release_block(input.block);
    return voice;
}

// Main 004EDD70 / Server 004ED880. The decoder consumes the copied reference.
bool __cdecl NR2003_WAVE(read_compressed_wave_004edd70, read_compressed_wave_004ed880)(
    const WaveBuffer* input, CompressedWaveState* state,
    std::uint16_t* channels, std::uint32_t* rate) {
    WaveBuffer copy;
    NR2003_WAVE(copy_wave_buffer_004ee190, copy_wave_buffer_004edca0)(&copy, nullptr, input);
    return !NR2003_WAVE(decode_compressed_wave_004f0dc0, decode_compressed_wave_004f08d0)(
        state, nullptr, copy, channels, rate);
}

}

#undef NR2003_WAVE_POOL
#undef NR2003_WAVE
