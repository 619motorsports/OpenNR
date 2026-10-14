#include "wave_compressed_playback.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

std::int32_t __fastcall compressed_voice_length_004f10c0(WaveVoice* voice) {
    if (voice->argument_2d) return -1;
    auto* state = reinterpret_cast<CompressedWaveState*>(voice->unknown_20);
    return state ? static_cast<std::int32_t>(state->pcm_total_low) : 0;
}

// The original returns its unrounded x87 quotient in ST0.
__declspec(naked) float __fastcall compressed_voice_position_004f11e0(WaveVoice*) {
    using nr::physics::track_zero_006ea454;
    __asm {
        mov eax, [ecx + 20h]
        xor ecx, ecx
        sub esp, 8
        cmp eax, ecx
        jz position_zero
        mov edx, [eax + 2e8h]
        mov eax, [eax + 2dch]
        // Preserve the original explicit zero stack displacements.
        _emit 089h
        _emit 054h
        _emit 024h
        _emit 000h
        mov [esp + 4], ecx
        _emit 0dfh
        _emit 06ch
        _emit 024h
        _emit 000h
        lea edx, [eax + eax - 2]
        mov [esp + 4], ecx
        _emit 089h
        _emit 054h
        _emit 024h
        _emit 000h
        _emit 0dah
        _emit 074h
        _emit 024h
        _emit 000h
        add esp, 8
        ret
    position_zero:
        fld dword ptr [track_zero_006ea454]
        add esp, 8
        ret
    }
}

}
