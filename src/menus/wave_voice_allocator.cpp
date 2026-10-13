#include "wave_voice.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

WaveVoicePool* wave_voice_pool_00a57430 = nullptr;

__declspec(naked) WaveVoice* __cdecl allocate_wave_voice_004f2190(std::uint32_t) {
    __asm {
        mov ecx, dword ptr wave_voice_pool_00a57430
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [ecx + 04h]
        cmp eax, edx
        je voice_4f21a4
        mov edx, dword ptr [eax]
        mov dword ptr [ecx], edx
        ret
    voice_4f21a4:
        xor eax, eax
        ret
    }
}
}

