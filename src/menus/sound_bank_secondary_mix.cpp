#include "sound_bank_pcm.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) std::uint32_t __fastcall mix_sound_bank_zero_phase_004ec8d0(
    SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        PUSH ECX
        MOV EDX,dword ptr [ESP + 010h]
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 014h]
        PUSH ESI
        MOV ESI,ECX
        LEA ECX,[ESP + 0ch]
        PUSH EDI
        MOV EAX,dword ptr [ESI]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 01ch]
        PUSH 00h
        PUSH 03f800000h
        PUSH EDX
        PUSH EBP
        PUSH ECX
        MOV ECX,ESI
        MOV dword ptr [ESP + 028h],00h
        CALL dword ptr [EAX + 038h]
        MOV EBX,dword ptr [ESI + 014h]
        MOV EDI,EAX
        TEST EBX,EBX
        JZ pcm_004ec95c
        MOV AL,byte ptr [ESI + 07c0h]
        TEST AL,AL
        JZ pcm_004ec95c
        FLD dword ptr [ESP + 010h]
        FCOMP dword ptr [sound_bank_crossfade_start_006ea504]
        CMP EDI,EBP
        FNSTSW AX
        JC pcm_004ec932
        AND EAX,04100h
        JNZ pcm_004ec95c
        MOV EAX,01h
        JMP pcm_004ec942
    pcm_004ec932:
        AND EAX,04100h
        JNZ pcm_004ec940
        MOV EAX,01h
        JMP pcm_004ec942
    pcm_004ec940:
        XOR EAX,EAX
    pcm_004ec942:
        MOV byte ptr [ESI + 07c3h],AL
        call sound_bank_time_004eebf0
        SUB ESP,08h
        MOV ECX,EBX
        FSTP qword ptr [ESP]
        PUSH 02h
        call transition_sound_bank_parent_004f02d0
    pcm_004ec95c:
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 0ch
    }
}

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) std::uint32_t __fastcall mix_sound_bank_one_phase_004ec970(
    SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        PUSH ECX
        PUSH EBX
        MOV EBX,ECX
        PUSH EBP
        PUSH ESI
        MOV EAX,dword ptr [EBX + 07b4h]
        PUSH EDI
        TEST EAX,EAX
        JZ pcm_004ecb5f
        MOV EAX,dword ptr [EBX + 07b0h]
        MOV EAX,dword ptr [EAX]
        MOV dword ptr [ESP + 010h],EAX
        MOV ECX,dword ptr [EAX + 0b9h]
        MOV EDX,dword ptr [EBX + ECX*04h + 0610h]
        TEST EDX,EDX
        JZ pcm_004ecb5f
        MOV EDI,dword ptr [EBX + 07bch]
        MOV EBP,dword ptr [ESP + 01ch]
        TEST EDI,EDI
        JLE pcm_004ec9d9
        MOV ESI,dword ptr [EBX + 07b8h]
    pcm_004ec9ba:
        MOV EDX,dword ptr [ESI]
        PUSH EBP
        MOV EAX,dword ptr [EDX + 0b9h]
        MOV ECX,dword ptr [EBX + EAX*04h + 0610h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 010h]
        ADD ESI,04h
        DEC EDI
        JNZ pcm_004ec9ba
        MOV EAX,dword ptr [ESP + 010h]
    pcm_004ec9d9:
        MOV CL,byte ptr [EAX + 0b8h]
        TEST CL,CL
        JZ pcm_004ecb31
        MOV EAX,dword ptr [EAX + 0b9h]
        MOV ESI,dword ptr [EBX + EAX*04h + 0610h]
        MOV ECX,ESI
        MOV EDI,dword ptr [ESI]
        CALL dword ptr [EDI + 024h]
        MOV EDX,dword ptr [ESP + 01ch]
        TEST AL,AL
        SETZ CL
        PUSH ECX
        PUSH EDX
        push offset sound_bank_secondary_scratch_009a3790
        MOV ECX,ESI
        CALL dword ptr [EDI + 0ch]
        MOV EBP,EAX
        MOV EAX,dword ptr [ESI]
        MOV ECX,ESI
        CALL dword ptr [EAX + 024h]
        NEG AL
        FLD dword ptr [track_zero_006ea454]
        SBB EAX,EAX
        NEG EAX
        FST dword ptr [ESP + 010h]
        INC EAX
        MOV EDI,EAX
        MOV EAX,dword ptr [EBX + 0794h]
        TEST EAX,EAX
        JLE pcm_004eca61
        LEA ECX,[EBX + 0694h]
    pcm_004eca3c:
        FADD dword ptr [ECX]
        ADD ECX,08h
        DEC EAX
        JNZ pcm_004eca3c
        FST dword ptr [ESP + 010h]
        FCOMP dword ptr [track_one_006e97d8]
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004eca63
        MOV dword ptr [ESP + 010h],03f800000h
        JMP pcm_004eca63
    pcm_004eca61:
        FSTP st(0)
    pcm_004eca63:
        MOV EDX,dword ptr [ESI]
        MOV ECX,ESI
        CALL dword ptr [EDX + 024h]
        MOV CL,byte ptr [ESP + 020h]
        CMP AL,CL
        JZ pcm_004ecac6
        FLD dword ptr [ESP + 010h]
        FCOMP qword ptr [sound_bank_copy_threshold_006f39a8]
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004ecaa5
        MOV ECX,EDI
        MOV EDI,dword ptr [ESP + 018h]
        IMUL ECX,EBP
        ADD ECX,ECX
        mov esi, offset sound_bank_secondary_scratch_009a3790
        MOV EAX,ECX
        SHR ECX,02h
        rep movsd
        MOV ECX,EAX
        AND ECX,03h
        rep movsb
        JMP pcm_004ecafc
    pcm_004ecaa5:
        NEG CL
        SBB ECX,ECX
        MOV EDX,dword ptr [ESP + 010h]
        ADD ECX,02h
        MOV EAX,dword ptr [ESP + 018h]
        IMUL ECX,EBP
        PUSH EDX
        PUSH ECX
        push offset sound_bank_secondary_scratch_009a3790
        PUSH EAX
        call copy_sound_pcm_004eb960
        JMP pcm_004ecaf9
    pcm_004ecac6:
        IMUL EDI,EBP
        TEST CL,CL
        JZ pcm_004ecae4
        MOV ECX,dword ptr [ESP + 010h]
        MOV EDX,dword ptr [ESP + 018h]
        PUSH ECX
        PUSH EDI
        push offset sound_bank_secondary_scratch_009a3790
        PUSH EDX
        call copy_sound_pcm_stereo_mono_004eba10
        JMP pcm_004ecaf9
    pcm_004ecae4:
        MOV EAX,dword ptr [ESP + 010h]
        MOV ECX,dword ptr [ESP + 018h]
        PUSH EAX
        PUSH EDI
        push offset sound_bank_secondary_scratch_009a3790
        PUSH ECX
        call copy_sound_pcm_mono_stereo_004ebae0
    pcm_004ecaf9:
        ADD ESP,010h
    pcm_004ecafc:
        CMP EBP,dword ptr [ESP + 01ch]
        JNC pcm_004ecb27
        MOV ESI,dword ptr [EBX + 014h]
        TEST ESI,ESI
        JZ pcm_004ecb27
        MOV AL,byte ptr [EBX + 07c0h]
        TEST AL,AL
        JZ pcm_004ecb27
        call sound_bank_time_004eebf0
        SUB ESP,08h
        MOV ECX,ESI
        FSTP qword ptr [ESP]
        PUSH 03h
        call transition_sound_bank_parent_004f02d0
    pcm_004ecb27:
        POP EDI
        MOV EAX,EBP
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 0ch
    pcm_004ecb31:
        MOV CL,byte ptr [ESP + 020h]
        MOV EDI,dword ptr [ESP + 018h]
        NEG CL
        SBB ECX,ECX
        XOR EAX,EAX
        ADD ECX,02h
        IMUL ECX,EBP
        ADD ECX,ECX
        MOV EDX,ECX
        SHR ECX,02h
        rep stosd
        MOV ECX,EDX
        AND ECX,03h
        rep stosb
        POP EDI
        MOV EAX,EBP
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 0ch
    pcm_004ecb5f:
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        POP ECX
        RET 0ch
    }
}

}
