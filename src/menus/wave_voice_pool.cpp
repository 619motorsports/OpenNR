#include "wave_voice_pool.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

WaveVoicePoolStorage wave_voice_storage_00a57438{};

__declspec(naked) void __cdecl initialize_voice_pool_004ed270() {
    __asm {
        mov eax, offset wave_voice_storage_00a57438 + 014h
        mov ecx, 02eh
        mov dword ptr wave_voice_storage_00a57438 + 8, eax
        mov dword ptr wave_voice_storage_00a57438 + 0ch, 011400h
        mov dword ptr wave_voice_storage_00a57438 + 010h, ecx
    pool_next:
        add ecx, eax
        mov [eax], ecx
        mov ecx, dword ptr wave_voice_storage_00a57438 + 010h
        add eax, ecx
        cmp eax, offset wave_voice_storage_00a57438 + 011414h
        jb pool_next
        sub eax, ecx
        mov dword ptr [eax], 0
        mov ecx, dword ptr wave_voice_storage_00a57438 + 8
        mov dword ptr wave_voice_storage_00a57438, ecx
        mov dword ptr wave_voice_storage_00a57438 + 4, eax
        ret
    }
}

__declspec(naked) void __cdecl bind_voice_pool_004ed2f0() {
    __asm {
        mov dword ptr wave_voice_pool_00a57430, offset wave_voice_storage_00a57438
        ret
    }
}

__declspec(naked) void __cdecl free_wave_voice_004f21b0(WaveVoice*, std::uint32_t) {
    __asm {
        mov eax, dword ptr wave_voice_pool_00a57430
        mov ecx, [esp + 4]
        mov edx, [eax + 4]
        mov [eax + 4], ecx
        mov [edx], ecx
        ret
    }
}

}
