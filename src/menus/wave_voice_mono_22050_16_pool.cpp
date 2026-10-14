#include "wave_voice_mono_22050_16.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __cdecl allocate_wave_voice_004f1710(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [wave_voice_pool_00a57430]
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [ecx + 0x4]
        cmp eax, edx
        je mono16_4f1724
        mov edx, dword ptr [eax]
        mov dword ptr [ecx], edx
        ret
    mono16_4f1724:
        xor eax, eax
        ret
    }
}

__declspec(naked) void __cdecl free_wave_voice_004f1730(WaveVoice*, std::uint32_t) {
    __asm {
        mov eax, dword ptr [wave_voice_pool_00a57430]
        mov ecx, dword ptr [esp + 0x4]
        mov edx, dword ptr [eax + 0x4]
        mov dword ptr [eax + 0x4], ecx
        mov dword ptr [edx], ecx
        ret
    }
}

}

