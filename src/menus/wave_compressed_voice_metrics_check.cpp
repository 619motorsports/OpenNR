#include "wave_compressed_playback.h"

#include <cassert>
#include <cstring>
#include <initializer_list>
#include <xmmintrin.h>

namespace nr2003::menus {

void check_compressed_voice_metrics() {
    alignas(4) std::uint32_t saved_x87[27];
    const auto saved_sse = _mm_getcsr();
    __asm { fnsave saved_x87 }
    WaveVoice voice{};
    CompressedWaveState state{};
    auto* object = &voice;
    assert(compressed_voice_length_004f10c0(&voice) == 0);
    assert(compressed_voice_position_004f11e0(&voice) == 0.0f);
    voice.argument_2d = 1;
    assert(compressed_voice_length_004f10c0(&voice) == -1);
    voice.argument_2d = 0;
    voice.unknown_20 = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&state));
    state.pcm_total_low = 0x89ABCDEF;
    assert(static_cast<std::uint32_t>(compressed_voice_length_004f10c0(&voice)) == 0x89ABCDEF);
    voice.argument_2d = 1;
    assert(compressed_voice_length_004f10c0(&voice) == -1);
    voice.argument_2d = 0;
    struct Counts { std::uint32_t total; std::uint32_t output; };
    const Counts cases[] = {{4, 1}, {0, 0}, {1, 1}, {1, 0},
        {0x80000002, 0x80000000}, {0xFFFFFFFF, 0xFFFFFFFF}};
    for (const unsigned short control : {0x007F, 0x027F, 0x037F}) {
        __asm { fldcw control }
        for (const auto rounding : {_MM_ROUND_DOWN, _MM_ROUND_UP}) {
            _mm_setcsr((saved_sse & ~_MM_ROUND_MASK) | rounding);
            for (const auto counts : cases) {
                state.pcm_total_low = counts.total;
                state.output_bytes = counts.output;
                const auto before = state;
                const std::uint64_t numerator = counts.output;
                const std::int32_t denominator = static_cast<std::int32_t>(counts.total * 2U - 2U);
                unsigned char actual[10], expected[10];
                __asm {
                    mov ecx, object
                    call compressed_voice_position_004f11e0
                    fstp tbyte ptr actual
                    fild qword ptr numerator
                    fidiv dword ptr denominator
                    fstp tbyte ptr expected
                }
                assert(std::memcmp(actual, expected, sizeof(actual)) == 0);
                assert(std::memcmp(&state, &before, sizeof(state)) == 0);
            }
        }
    }
    _mm_setcsr(saved_sse);
    __asm { frstor saved_x87 }
}

}
