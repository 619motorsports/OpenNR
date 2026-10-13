#include "wave_voice_methods.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __fastcall clone_mono_voice_004f2110(WaveVoice*) {
    __asm {
        push esi
        push 02eh
        mov esi, ecx
        call allocate_wave_voice_004f2190
        add esp, 04h
        test eax, eax
        je mono_4f2187
        mov ecx, dword ptr [esi + 04h]
        mov edx, dword ptr [esi + 08h]
        mov dword ptr [eax + 04h], ecx
        mov ecx, dword ptr [esi + 0ch]
        mov dword ptr [eax + 0ch], ecx
        mov ecx, dword ptr [esi + 010h]
        mov dword ptr [eax + 08h], edx
        mov dword ptr [eax], offset wave_voice_table_006f3938
        test ecx, ecx
        mov dword ptr [eax + 010h], ecx
        je mono_4f2145
        inc dword ptr [ecx]
    mono_4f2145:
        mov edx, dword ptr [esi + 014h]
        mov ecx, dword ptr [esi + 018h]
        mov dword ptr [eax + 014h], edx
        mov edx, dword ptr [esi + 01ch]
        mov dword ptr [eax + 018h], ecx
        mov ecx, dword ptr [esi + 020h]
        mov dword ptr [eax + 01ch], edx
        mov edx, dword ptr [esi + 024h]
        mov dword ptr [eax + 020h], ecx
        mov cl, byte ptr [esi + 028h]
        mov dword ptr [eax + 024h], edx
        mov dx, word ptr [esi + 029h]
        mov byte ptr [eax + 028h], cl
        mov cx, word ptr [esi + 02bh]
        mov word ptr [eax + 029h], dx
        mov dl, byte ptr [esi + 02dh]
        mov word ptr [eax + 02bh], cx
        mov byte ptr [eax + 02dh], dl
        mov dword ptr [eax], offset mono_11025_voice_table_006f3b3c
        pop esi
        ret
    mono_4f2187:
        xor eax, eax
        pop esi
        ret
    }
}

}

