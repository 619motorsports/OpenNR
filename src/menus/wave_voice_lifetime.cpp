#include "wave_voice_methods.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) WaveVoice* __fastcall destroy_voice_base_004ecf10(WaveVoice*, void*, std::uint8_t) {
    __asm {
        mov al, byte ptr [esp + 04h]
        push esi
        mov esi, ecx
        test al, 01h
        mov dword ptr [esi], offset wave_voice_table_006f3938
        je lifetime_4ecf2a
        push esi
        call mem_free_005cfccc
        add esp, 04h
    lifetime_4ecf2a:
        mov eax, esi
        pop esi
        ret 04h
    }
}

__declspec(naked) void __fastcall dispose_pcm_voice_004edbd0(WaveVoice*) {
    __asm {
        push ebx
        push esi
        mov esi, ecx
        xor ebx, ebx
        push edi
        mov ecx, dword ptr [esi + 01ch]
        mov dword ptr [esi], offset pcm_voice_table_006f39f4
        cmp ecx, ebx
        je lifetime_4edbee
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 08h]
        mov dword ptr [esi + 01ch], ebx
        jmp lifetime_4edc1e
    lifetime_4edbee:
        mov edi, dword ptr [esi + 020h]
        cmp edi, ebx
        je lifetime_4edc1e
        mov eax, dword ptr [edi]
        cmp eax, ebx
        je lifetime_4edc0b
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne lifetime_4edc0b
        push eax
        call mem_free_005cfccc
        add esp, 04h
    lifetime_4edc0b:
        push 02edh
        push edi
        mov dword ptr [edi], ebx
        call free_compressed_state_004f0da0
        add esp, 08h
        mov dword ptr [esi + 020h], ebx
    lifetime_4edc1e:
        mov ecx, dword ptr [esi + 024h]
        cmp ecx, ebx
        je lifetime_4edc2e
        mov edx, dword ptr [ecx]
        push 01h
        call dword ptr [edx]
        mov dword ptr [esi + 024h], ebx
    lifetime_4edc2e:
        mov eax, dword ptr [esi + 010h]
        cmp eax, ebx
        je lifetime_4edc45
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne lifetime_4edc45
        push eax
        call mem_free_005cfccc
        add esp, 04h
    lifetime_4edc45:
        mov dword ptr [esi + 010h], ebx
        mov dword ptr [esi], offset wave_voice_table_006f3938
        pop edi
        pop esi
        pop ebx
        ret
    }
}

__declspec(naked) WaveVoice* __fastcall destroy_pcm_voice_004ee160(WaveVoice*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_pcm_voice_004edbd0
        test byte ptr [esp + 08h], 01h
        je lifetime_4ee17c
        test esi, esi
        je lifetime_4ee17c
        push esi
        call mem_free_005cfccc
        add esp, 04h
    lifetime_4ee17c:
        mov eax, esi
        pop esi
        ret 04h
    }
}

__declspec(naked) void __fastcall dispose_mono_voice_004f2100(WaveVoice*) {
    __asm {
        mov dword ptr [ecx], offset mono_11025_voice_table_006f3b3c
        jmp dispose_pcm_voice_004edbd0
    }
}

__declspec(naked) WaveVoice* __fastcall destroy_mono_voice_004f2470(WaveVoice*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_mono_voice_004f2100
        test byte ptr [esp + 08h], 01h
        je lifetime_4f248a
        push 02eh
        push esi
        call free_wave_voice_004f21b0
        add esp, 08h
    lifetime_4f248a:
        mov eax, esi
        pop esi
        ret 04h
    }
}

}

