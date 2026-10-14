#include "wave_voice_mono_22050_16.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __fastcall initialize_wave_voice_004f1600(WaveVoice*, void*, float, WaveBuffer, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 0xc]
        push esi
        push eax
        push ecx
        mov esi, ecx
        lea edx, [esp + 0x14]
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee120
        mov eax, dword ptr [esp + 0x10]
        mov ecx, esi
        push eax
        call initialize_pcm_voice_004edb70
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [esi], offset mono_22050_16_voice_table_006f3aa0
        test eax, eax
        je mono16_4f1643
        mov edx, dword ptr [eax]
        dec edx
        mov dword ptr [eax], edx
        mov ecx, dword ptr [eax]
        test ecx, ecx
        jne mono16_4f1643
        push eax
        call mem_free_005cfccc
        add esp, 0x4
    mono16_4f1643:
        mov eax, esi
        pop esi
        ret 0xc
    }
}

}

