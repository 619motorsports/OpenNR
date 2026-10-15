#include "sound_bank_playback_control.h"

namespace nr2003::menus {

__declspec(naked) std::uint8_t __fastcall evaluate_sound_buffer_curve_004e9ce0(
    SoundBuffer*, void*, SoundCurvePoint*, float, std::uint32_t) {
    __asm {
        mov ecx, [ecx + 014h]
        test ecx, ecx
        jz bank_curve_neutral
        mov edx, [esp + 0ch]
        mov eax, [ecx]
        mov [esp + 0ch], edx
        mov edx, [esp + 8]
        mov [esp + 8], edx
        jmp dword ptr [eax + 4]
    bank_curve_neutral:
        mov eax, [esp + 4]
        mov dword ptr [eax + 4], 03f800000h
        xor al, al
        ret 0ch
    }
}

__declspec(naked) double __cdecl sound_bank_time_004eebf0() {
    __asm {
        fld qword ptr [sound_bank_clock_00a6c238]
        ret
    }
}

}
