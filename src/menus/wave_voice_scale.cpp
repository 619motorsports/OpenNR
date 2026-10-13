#include "wave_voice.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const float wave_scale_zero_006ea454 = 0.0f;
static const float wave_scale_one_006e97d8 = 1.0f;
static const float wave_scale_ten_006f39ec = 10.0f;

__declspec(naked) void __fastcall set_voice_scale_004ecfc0(WaveVoice*, void*, float) {
    __asm {
        fld dword ptr [esp + 04h]
        fcomp dword ptr wave_scale_zero_006ea454
        fnstsw ax
        test ah, 05h
        jp voice_4ecfe8
        fld dword ptr wave_scale_zero_006ea454
        fst dword ptr [ecx + 08h]
        fsqrt
        fmul dword ptr wave_scale_ten_006f39ec
        fstp dword ptr [ecx + 0ch]
        ret 04h
    voice_4ecfe8:
        fld dword ptr [esp + 04h]
        fcomp dword ptr wave_scale_one_006e97d8
        fnstsw ax
        and eax, 04100h
        jne voice_4ed012
        fld dword ptr wave_scale_one_006e97d8
        fst dword ptr [ecx + 08h]
        fsqrt
        fmul dword ptr wave_scale_ten_006f39ec
        fstp dword ptr [ecx + 0ch]
        ret 04h
    voice_4ed012:
        fld dword ptr [esp + 04h]
        fst dword ptr [ecx + 08h]
        fsqrt
        fmul dword ptr wave_scale_ten_006f39ec
        fstp dword ptr [ecx + 0ch]
        ret 04h
    }
}

}

