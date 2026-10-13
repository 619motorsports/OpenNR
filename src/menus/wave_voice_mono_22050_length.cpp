#include "wave_voice_mono_22050.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) std::int32_t __fastcall mono_22050_voice_length_004f1aa0(WaveVoice*) {
    __asm {
        mov al, byte ptr [ecx + 02dh]
        test al, al
        je mono22050_4f1aab
        or eax, -01h
        ret
    mono22050_4f1aab:
        mov eax, dword ptr [ecx + 010h]
        test eax, eax
        je mono22050_4f1ab6
        mov eax, dword ptr [eax + 04h]
        ret
    mono22050_4f1ab6:
        xor eax, eax
        ret
    }
}

}
