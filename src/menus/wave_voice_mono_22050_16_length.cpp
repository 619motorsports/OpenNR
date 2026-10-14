#include "wave_voice_mono_22050_16.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) std::int32_t __fastcall mono_22050_16_voice_length_004f16e0(WaveVoice*) {
    __asm {
        mov al, byte ptr [ecx + 0x2d]
        test al, al
        je mono16_4f16eb
        or eax, -0x1
        ret
    mono16_4f16eb:
        mov eax, dword ptr [ecx + 0x10]
        test eax, eax
        je mono16_4f16fb
        mov eax, dword ptr [eax + 0x4]
        cdq
        sub eax, edx
        sar eax, 1
        ret
    mono16_4f16fb:
        xor eax, eax
        cdq
        sub eax, edx
        sar eax, 1
        ret
    }
}

}

