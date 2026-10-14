#include "wave_voice_mono_22050_16.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __fastcall clone_mono_22050_16_voice_004f1660(WaveVoice*) {
    __asm {
        push esi
        push 0x2e
        mov esi, ecx
        call allocate_wave_voice_004f1710
        add esp, 0x4
        test eax, eax
        je mono16_4f16d7
        mov ecx, dword ptr [esi + 0x4]
        mov edx, dword ptr [esi + 0x8]
        mov dword ptr [eax + 0x4], ecx
        mov ecx, dword ptr [esi + 0xc]
        mov dword ptr [eax + 0xc], ecx
        mov ecx, dword ptr [esi + 0x10]
        mov dword ptr [eax + 0x8], edx
        mov dword ptr [eax], offset wave_voice_table_006f3938
        test ecx, ecx
        mov dword ptr [eax + 0x10], ecx
        je mono16_4f1695
        inc dword ptr [ecx]
    mono16_4f1695:
        mov edx, dword ptr [esi + 0x14]
        mov ecx, dword ptr [esi + 0x18]
        mov dword ptr [eax + 0x14], edx
        mov edx, dword ptr [esi + 0x1c]
        mov dword ptr [eax + 0x18], ecx
        mov ecx, dword ptr [esi + 0x20]
        mov dword ptr [eax + 0x1c], edx
        mov edx, dword ptr [esi + 0x24]
        mov dword ptr [eax + 0x20], ecx
        mov cl, byte ptr [esi + 0x28]
        mov dword ptr [eax + 0x24], edx
        mov dx, word ptr [esi + 0x29]
        mov byte ptr [eax + 0x28], cl
        mov cx, word ptr [esi + 0x2b]
        mov word ptr [eax + 0x29], dx
        mov dl, byte ptr [esi + 0x2d]
        mov word ptr [eax + 0x2b], cx
        mov byte ptr [eax + 0x2d], dl
        mov dword ptr [eax], offset mono_22050_16_voice_table_006f3aa0
        pop esi
        ret
    mono16_4f16d7:
        xor eax, eax
        pop esi
        ret
    }
}

}

