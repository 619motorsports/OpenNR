#include "sound_bank_pcm.h"
#include "../core/task_clock_math.h"

namespace nr2003::menus {

using nr2003::core::ftol_006c5018;

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) void __cdecl copy_sound_pcm_004eb960(
    void*, const void*, std::uint32_t, float) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,010h
        FLD dword ptr [EBP + 014h]
        FMUL dword ptr [sound_bank_pcm_scale_006f3968]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        call ftol_006c5018
        MOV ECX,EAX
        MOV ESI,EDX
        SHLD ESI,ECX,010h
        SHL ECX,010h
        OR ECX,EAX
        OR ESI,EDX
        SHLD ESI,ECX,010h
        SHL ECX,010h
        OR ECX,EAX
        OR ESI,EDX
        SHLD ESI,ECX,010h
        SHL ECX,010h
        OR ECX,EAX
        OR ESI,EDX
        MOV dword ptr [EBP + -010h],EAX
        MOV dword ptr [EBP + -0ch],EDX
        MOV dword ptr [EBP + -08h],ECX
        MOV dword ptr [EBP + -04h],ESI
        call sound_mmx_available_005cfea6
        MOV byte ptr [EBP + 017h],AL
        PUSH EDI
        PUSH ESI
        MOV ECX,dword ptr [EBP + 010h]
        MOV EDI,dword ptr [EBP + 08h]
        MOV ESI,dword ptr [EBP + 0ch]
        MOV EBX,dword ptr [EBP + -010h]
        SUB ECX,04h
        JC pcm_004eb9e6
        MOV AL,byte ptr [EBP + 017h]
        TEST AL,01h
        JZ pcm_004eb9e6
        MOVQ MM2,qword ptr [EBP + -08h]
    pcm_004eb9ce:
        MOVQ MM0,qword ptr [ESI]
        PMULHW MM0,MM2
        PSLLW MM0,01h
        MOVQ qword ptr [EDI],MM0
        ADD ESI,08h
        ADD EDI,08h
        SUB ECX,04h
        JNC pcm_004eb9ce
    pcm_004eb9e6:
        ADD ECX,04h
        JZ pcm_004eba01
    pcm_004eb9eb:
        MOVSX EAX,word ptr [ESI]
        ADD ESI,02h
        IMUL EBX
        SAR EAX,0fh
        MOV word ptr [EDI],AX
        ADD EDI,02h
        SUB ECX,01h
        JNZ pcm_004eb9eb
    pcm_004eba01:
        POP ESI
        POP EDI
        EMMS
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) void __cdecl copy_sound_pcm_stereo_mono_004eba10(
    void*, const void*, std::uint32_t, float) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,010h
        FLD dword ptr [EBP + 014h]
        FMUL dword ptr [sound_bank_pcm_scale_006f3968]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        call ftol_006c5018
        MOV ECX,EAX
        MOV ESI,EDX
        SHLD ESI,ECX,010h
        SHL ECX,010h
        OR ECX,EAX
        OR ESI,EDX
        SHLD ESI,ECX,010h
        SHL ECX,010h
        OR ECX,EAX
        OR ESI,EDX
        SHLD ESI,ECX,010h
        SHL ECX,010h
        OR ECX,EAX
        OR ESI,EDX
        MOV dword ptr [EBP + -010h],EAX
        MOV dword ptr [EBP + -0ch],EDX
        MOV dword ptr [EBP + -08h],ECX
        MOV dword ptr [EBP + -04h],ESI
        call sound_mmx_available_005cfea6
        MOV byte ptr [EBP + 017h],AL
        PUSH EDI
        PUSH ESI
        MOV ECX,dword ptr [EBP + 010h]
        MOV EDI,dword ptr [EBP + 08h]
        MOV ESI,dword ptr [EBP + 0ch]
        MOV EBX,dword ptr [EBP + -010h]
        SUB ECX,04h
        JC pcm_004ebaa6
        MOV AL,byte ptr [EBP + 017h]
        TEST AL,01h
        JZ pcm_004ebaa6
        MOVQ MM2,qword ptr [EBP + -08h]
    pcm_004eba7e:
        MOVQ MM0,qword ptr [ESI]
        ADD ESI,08h
        PMADDWD MM0,MM2
        PSRAD MM0,010h
        MOVQ MM1,qword ptr [ESI]
        ADD ESI,08h
        PMADDWD MM1,MM2
        PSRAD MM1,010h
        PACKSSDW MM0,MM1
        MOVQ qword ptr [EDI],MM0
        ADD EDI,08h
        SUB ECX,04h
        JNC pcm_004eba7e
    pcm_004ebaa6:
        ADD ECX,04h
        JZ pcm_004ebad2
    pcm_004ebaab:
        MOVSX EAX,word ptr [ESI]
        ADD ESI,02h
        IMUL dword ptr [EBP + -010h]
        SAR EAX,010h
        MOV EBX,EAX
        MOVSX EAX,word ptr [ESI]
        ADD ESI,02h
        IMUL dword ptr [EBP + -010h]
        SAR EAX,010h
        ADD EAX,EBX
        MOV word ptr [EDI],AX
        ADD EDI,02h
        SUB ECX,01h
        JNZ pcm_004ebaab
    pcm_004ebad2:
        POP ESI
        POP EDI
        EMMS
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) void __cdecl copy_sound_pcm_mono_stereo_004ebae0(
    void*, const void*, std::uint32_t, float) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        FLD dword ptr [EBP + 014h]
        FMUL dword ptr [sound_bank_pcm_scale_006f3968]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        call ftol_006c5018
        MOV dword ptr [EBP + 014h],EAX
        PUSH EDI
        PUSH ESI
        XOR ECX,ECX
        MOV EDI,dword ptr [EBP + 08h]
        MOV ESI,dword ptr [EBP + 0ch]
        ADD ECX,dword ptr [EBP + 010h]
        JZ pcm_004ebb23
        MOV EBX,dword ptr [EBP + 014h]
    pcm_004ebb09:
        MOVSX EAX,word ptr [ESI]
        ADD ESI,02h
        IMUL EBX
        SAR EAX,0fh
        MOV word ptr [EDI],AX
        MOV word ptr [EDI + 02h],AX
        ADD EDI,04h
        SUB ECX,01h
        JNZ pcm_004ebb09
    pcm_004ebb23:
        POP ESI
        POP EDI
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET
    }
}

}
