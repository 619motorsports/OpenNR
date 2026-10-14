#include "wave_voice_mono_22050_16.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall dispose_mono_22050_16_voice_004f1650(WaveVoice*) {
    __asm {
        mov dword ptr [ecx], offset mono_22050_16_voice_table_006f3aa0
        jmp dispose_pcm_voice_004edbd0
    }
}

__declspec(naked) WaveVoice* __fastcall destroy_mono_22050_16_voice_004f1960(WaveVoice*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_mono_22050_16_voice_004f1650
        test byte ptr [esp + 0x8], 0x1
        je mono16_4f197a
        push 0x2e
        push esi
        call free_wave_voice_004f1730
        add esp, 0x8
    mono16_4f197a:
        mov eax, esi
        pop esi
        ret 0x4
    }
}

}

