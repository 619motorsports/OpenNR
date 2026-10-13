#include "wave_voice.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __fastcall initialize_voice_base_004ecf90(WaveVoice*, void*, float, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 08h]
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 08h]
        push ecx
        mov ecx, esi
        mov dword ptr [esi + 04h], eax
        mov dword ptr [esi], offset wave_voice_table_006f3938
        call set_voice_scale_004ecfc0
        mov eax, esi
        pop esi
        ret 08h
    }
}

__declspec(naked) WaveVoice* __fastcall initialize_pcm_voice_004edb70(WaveVoice*, void*, float, WaveBuffer, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push ebx
        xor ebx, ebx
        push esi
        push ebx
        push eax
        mov esi, ecx
        call initialize_voice_base_004ecf90
        mov eax, dword ptr [esp + 010h]
        cmp eax, ebx
        mov dword ptr [esi + 010h], eax
        je voice_4edb8e
        inc dword ptr [eax]
    voice_4edb8e:
        mov dl, byte ptr [esp + 014h]
        lea ecx, [eax + 08h]
        cmp eax, ebx
        mov dword ptr [esi + 014h], ecx
        mov dword ptr [esi + 020h], ebx
        mov dword ptr [esi + 024h], ebx
        mov byte ptr [esi + 028h], bl
        mov word ptr [esi + 029h], bx
        mov word ptr [esi + 02bh], bx
        mov byte ptr [esi + 02dh], dl
        mov dword ptr [esi], offset pcm_voice_table_006f39f4
        mov dword ptr [esi + 018h], ecx
        je voice_4edbc9
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne voice_4edbc9
        push eax
        call mem_free_005cfccc
        add esp, 04h
    voice_4edbc9:
        mov eax, esi
        pop esi
        pop ebx
        ret 0ch
    }
}

__declspec(naked) WaveVoice* __fastcall initialize_wave_voice_004f20b0(WaveVoice*, void*, float, WaveBuffer, std::int32_t) {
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
        mov dword ptr [esi], offset mono_11025_voice_table_006f3b3c
        test eax, eax
        je voice_4f20f3
        mov edx, dword ptr [eax]
        dec edx
        mov dword ptr [eax], edx
        mov ecx, dword ptr [eax]
        test ecx, ecx
        jne voice_4f20f3
        push eax
        call mem_free_005cfccc
        add esp, 04h
    voice_4f20f3:
        mov eax, esi
        pop esi
        ret 0ch
    }
}

}

