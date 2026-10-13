#include "wave_voice_mono_22050.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall dispose_mono_22050_voice_004f19d0(WaveVoice*) {
    __asm {
        mov dword ptr [ecx], offset mono_22050_voice_table_006f3ad4
        jmp dispose_pcm_voice_004edbd0
    }
}

__declspec(naked) WaveVoice* __fastcall destroy_mono_22050_voice_004f1ca0(
    WaveVoice*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_mono_22050_voice_004f19d0
        test byte ptr [esp + 08h], 01h
        je mono22050_4f1cba
        push 02eh
        push esi
        call free_wave_voice_004f1a80
        add esp, 08h
    mono22050_4f1cba:
        mov eax, esi
        pop esi
        ret 04h
    }
}

}
