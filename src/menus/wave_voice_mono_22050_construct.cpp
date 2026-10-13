#include "wave_voice_mono_22050.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __fastcall initialize_wave_voice_004f1980(
    WaveVoice*, void*, float, WaveBuffer, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 0ch]
        push esi
        push eax
        push ecx
        mov esi, ecx
        lea edx, [esp + 014h]
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee120
        mov eax, dword ptr [esp + 010h]
        mov ecx, esi
        push eax
        call initialize_pcm_voice_004edb70
        mov eax, dword ptr [esp + 0ch]
        mov dword ptr [esi], offset mono_22050_voice_table_006f3ad4
        test eax, eax
        je mono22050_4f19c3
        mov edx, dword ptr [eax]
        dec edx
        mov dword ptr [eax], edx
        mov ecx, dword ptr [eax]
        test ecx, ecx
        jne mono22050_4f19c3
        push eax
        call mem_free_005cfccc
        add esp, 04h
    mono22050_4f19c3:
        mov eax, esi
        pop esi
        ret 0ch
    }
}

}
