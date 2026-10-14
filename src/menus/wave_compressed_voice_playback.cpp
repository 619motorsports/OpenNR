#include "wave_compressed_playback.h"
#include "../core/task_clock_math.h"

namespace nr2003::menus {

std::uint32_t __fastcall read_compressed_voice_004f1120(
    WaveVoice* voice, void*, void* output, std::uint32_t frames, std::uint32_t) {
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    return state ? read_compressed_decoder_004f0f10(state, nullptr, output, frames) >> 1 : 0;
}

std::uint32_t __fastcall skip_compressed_voice_004f1140(WaveVoice* voice, void*, std::uint32_t count) {
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    if (!state) return 0;
    auto position = state->output_bytes + count;
    if (voice->argument_2d) position %= state->pcm_total_low;
    else if (position >= state->pcm_total_low) {
        position = state->pcm_total_low;
        count = state->pcm_total_low - state->output_bytes;
    }
    seek_compressed_decoder_004f0ed0(state, nullptr, position);
    return count;
}

// The original converts its x87 product without an intermediate float store.
__declspec(naked) void __fastcall seek_compressed_voice_004f11a0(WaveVoice*, void*, float) {
    using nr2003::core::ftol_006c5018;
    __asm {
        sub esp, 8
        push esi
        mov esi, [ecx + 20h]
        test esi, esi
        jz seek_done
        mov eax, [esi + 2dch]
        mov dword ptr [esp + 8], 0
        dec eax
        mov [esp + 4], eax
        fild qword ptr [esp + 4]
        fmul dword ptr [esp + 10h]
        call ftol_006c5018
        push eax
        mov ecx, esi
        call seek_compressed_decoder_004f0ed0
    seek_done:
        pop esi
        add esp, 8
        ret 4
    }
}

}
