#include "wave_voice_methods.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const float wave_unit_006e97d8 = 1.0f;

__declspec(naked) float __fastcall voice_unit_004ecee0(WaveVoice*) {
    __asm {
        fld dword ptr wave_unit_006e97d8
        ret
    }
}

__declspec(naked) bool __fastcall voice_false_004ecef0(WaveVoice*) {
    __asm {
        xor al, al
        ret
    }
}

__declspec(naked) bool __fastcall voice_true_004ecf00(WaveVoice*) {
    __asm {
        mov al, 01h
        ret
    }
}

__declspec(naked) void __fastcall reset_pcm_cursor_004edc60(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 010h]
        mov byte ptr [ecx + 028h], 00h
        add eax, 08h
        mov dword ptr [ecx + 014h], eax
        mov dword ptr [ecx + 018h], eax
        ret
    }
}

__declspec(naked) std::int32_t __fastcall pcm_one_004ee140(WaveVoice*) {
    __asm {
        mov eax, 01h
        ret
    }
}

__declspec(naked) std::int32_t __fastcall pcm_one_004ee150(WaveVoice*) {
    __asm {
        mov eax, 01h
        ret
    }
}

}

