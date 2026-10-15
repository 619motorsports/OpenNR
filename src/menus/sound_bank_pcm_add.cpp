#include "sound_bank_pcm.h"
#include "../core/task_clock_math.h"

namespace nr2003::menus {

using nr2003::core::ftol_006c5018;

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) void __cdecl add_sound_pcm_004ebb30(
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
        SUB ECX,010h
        JC pcm_004ebbf2
        MOV AL,byte ptr [EBP + 017h]
        TEST AL,01h
        JZ pcm_004ebbf2
        MOVQ MM5,qword ptr [EBP + -08h]
    pcm_004ebb9e:
        MOVQ MM0,qword ptr [ESI]
        MOVQ MM1,qword ptr [ESI + 08h]
        MOVQ MM2,qword ptr [ESI + 010h]
        MOVQ MM3,qword ptr [ESI + 018h]
        PMULHW MM0,MM5
        PMULHW MM1,MM5
        PMULHW MM2,MM5
        PMULHW MM3,MM5
        PSLLW MM0,01h
        PSLLW MM1,01h
        PSLLW MM2,01h
        PSLLW MM3,01h
        PADDW MM0,qword ptr [EDI]
        PADDW MM1,qword ptr [EDI + 08h]
        PADDW MM2,qword ptr [EDI + 010h]
        PADDW MM3,qword ptr [EDI + 018h]
        MOVQ qword ptr [EDI],MM0
        MOVQ qword ptr [EDI + 08h],MM1
        MOVQ qword ptr [EDI + 010h],MM2
        MOVQ qword ptr [EDI + 018h],MM3
        ADD ESI,020h
        ADD EDI,020h
        SUB ECX,010h
        JNC pcm_004ebb9e
    pcm_004ebbf2:
        ADD ECX,010h
        JZ pcm_004ebc32
        SUB ECX,04h
        JC pcm_004ebc17
    pcm_004ebbfc:
        MOVQ MM0,qword ptr [ESI]
        PMULHW MM0,MM5
        PSLLW MM0,01h
        PADDW MM0,qword ptr [EDI]
        MOVQ qword ptr [EDI],MM0
        ADD ESI,08h
        ADD EDI,08h
        SUB ECX,04h
        JNC pcm_004ebbfc
    pcm_004ebc17:
        ADD ECX,04h
        JZ pcm_004ebc32
    pcm_004ebc1c:
        MOVSX EAX,word ptr [ESI]
        ADD ESI,02h
        IMUL EBX
        SAR EAX,0fh
        ADD word ptr [EDI],AX
        ADD EDI,02h
        SUB ECX,01h
        JNZ pcm_004ebc1c
    pcm_004ebc32:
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
__declspec(naked) void __cdecl add_sound_pcm_stereo_mono_004ebc40(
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
        SUB ECX,010h
        JC pcm_004ebd46
        MOV AL,byte ptr [EBP + 017h]
        TEST AL,01h
        JZ pcm_004ebd46
        MOVQ MM7,qword ptr [EBP + -08h]
    pcm_004ebcb6:
        MOVQ MM0,qword ptr [ESI]
        MOVQ MM1,qword ptr [ESI + 08h]
        PMADDWD MM0,MM7
        MOVQ MM2,qword ptr [ESI + 010h]
        PMADDWD MM1,MM7
        PSRAD MM0,010h
        MOVQ MM3,qword ptr [ESI + 018h]
        PMADDWD MM2,MM7
        PSRAD MM1,010h
        MOVQ MM4,qword ptr [ESI + 020h]
        PMADDWD MM3,MM7
        PSRAD MM2,010h
        MOVQ MM5,qword ptr [ESI + 028h]
        PMADDWD MM4,MM7
        PSRAD MM3,010h
        PACKSSDW MM0,MM1
        MOVQ MM6,qword ptr [ESI + 030h]
        PMADDWD MM5,MM7
        PSRAD MM4,010h
        MOVQ MM1,qword ptr [ESI + 038h]
        PSRAD MM5,010h
        PMADDWD MM6,MM7
        PMADDWD MM1,MM7
        PACKSSDW MM2,MM3
        PSRAD MM6,010h
        PSRAD MM1,010h
        PADDW MM0,qword ptr [EDI]
        PACKSSDW MM4,MM5
        PADDW MM2,qword ptr [EDI + 08h]
        PACKSSDW MM6,MM1
        PADDW MM4,qword ptr [EDI + 010h]
        PADDW MM6,qword ptr [EDI + 018h]
        MOVQ qword ptr [EDI],MM0
        MOVQ qword ptr [EDI + 08h],MM2
        MOVQ qword ptr [EDI + 010h],MM4
        ADD ESI,040h
        MOVQ qword ptr [EDI + 018h],MM6
        ADD EDI,020h
        SUB ECX,010h
        JNC pcm_004ebcb6
    pcm_004ebd46:
        ADD ECX,010h
        JZ pcm_004ebda7
        SUB ECX,04h
        JC pcm_004ebd7b
    pcm_004ebd50:
        MOVQ MM0,qword ptr [ESI]
        ADD ESI,08h
        PMADDWD MM0,MM2
        PSRAD MM0,010h
        MOVQ MM1,qword ptr [ESI]
        ADD ESI,08h
        PMADDWD MM1,MM2
        PSRAD MM1,010h
        PACKSSDW MM0,MM1
        PADDW MM0,qword ptr [EDI]
        MOVQ qword ptr [EDI],MM0
        ADD EDI,08h
        SUB ECX,04h
        JNC pcm_004ebd50
    pcm_004ebd7b:
        ADD ECX,04h
        JZ pcm_004ebda7
    pcm_004ebd80:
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
        ADD word ptr [EDI],AX
        ADD EDI,02h
        SUB ECX,01h
        JNZ pcm_004ebd80
    pcm_004ebda7:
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
__declspec(naked) void __cdecl add_sound_pcm_mono_stereo_004ebdc0(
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
        JZ pcm_004ebe03
        MOV EBX,dword ptr [EBP + 014h]
    pcm_004ebde9:
        MOVSX EAX,word ptr [ESI]
        ADD ESI,02h
        IMUL EBX
        SAR EAX,0fh
        ADD word ptr [EDI],AX
        ADD word ptr [EDI + 02h],AX
        ADD EDI,04h
        SUB ECX,01h
        JNZ pcm_004ebde9
    pcm_004ebe03:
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
