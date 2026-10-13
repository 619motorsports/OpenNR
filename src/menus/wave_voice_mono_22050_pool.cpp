#include "wave_voice_mono_22050.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __cdecl allocate_wave_voice_004f1a60(std::uint32_t) {
    __asm {
        mov ecx, dword ptr wave_voice_pool_00a57430
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [ecx + 04h]
        cmp eax, edx
        je mono22050_4f1a74
        mov edx, dword ptr [eax]
        mov dword ptr [ecx], edx
        ret
    mono22050_4f1a74:
        xor eax, eax
        ret
    }
}

__declspec(naked) void __cdecl free_wave_voice_004f1a80(WaveVoice*, std::uint32_t) {
    __asm {
        mov eax, dword ptr wave_voice_pool_00a57430
        mov ecx, dword ptr [esp + 04h]
        mov edx, dword ptr [eax + 04h]
        mov dword ptr [eax + 04h], ecx
        mov dword ptr [edx], ecx
        ret
    }
}

}
