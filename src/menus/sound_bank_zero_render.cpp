#include "sound_bank_pcm.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) std::uint32_t __fastcall render_sound_bank_zero_004ec640(
    SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t, float, std::uint32_t, float*) {
    __asm {
        PUSH ECX
        PUSH EBX
        PUSH EBP
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV EAX,dword ptr [ESI + 07a4h]
        TEST EAX,EAX
        JZ pcm_004ec8c4
        MOV EAX,dword ptr [ESI + 07a0h]
        MOV EAX,dword ptr [EAX]
        MOV dword ptr [ESP + 010h],EAX
        MOV ECX,dword ptr [EAX + 0b9h]
        MOV EDX,dword ptr [ESI + ECX*04h + 0610h]
        TEST EDX,EDX
        JZ pcm_004ec8c4
        MOV EBX,dword ptr [ESI + 07ach]
        MOV EBP,dword ptr [ESP + 01ch]
        TEST EBX,EBX
        JLE pcm_004ec6a9
        MOV EDI,dword ptr [ESI + 07a8h]
    pcm_004ec68a:
        MOV EDX,dword ptr [EDI]
        PUSH EBP
        MOV EAX,dword ptr [EDX + 0b9h]
        MOV ECX,dword ptr [ESI + EAX*04h + 0610h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 010h]
        ADD EDI,04h
        DEC EBX
        JNZ pcm_004ec68a
        MOV EAX,dword ptr [ESP + 010h]
    pcm_004ec6a9:
        MOV CL,byte ptr [EAX + 0b8h]
        TEST CL,CL
        JZ pcm_004ec862
        MOV EAX,dword ptr [EAX + 0b9h]
        MOV EBX,dword ptr [ESI + EAX*04h + 0610h]
        MOV ECX,EBX
        MOV EDI,dword ptr [EBX]
        CALL dword ptr [EDI + 024h]
        MOV EDX,dword ptr [ESP + 01ch]
        TEST AL,AL
        SETZ CL
        PUSH ECX
        PUSH EDX
        push offset sound_bank_zero_scratch_00a4b7b0
        MOV ECX,EBX
        CALL dword ptr [EDI + 0ch]
        MOV EBP,EAX
        MOV EAX,dword ptr [EBX]
        MOV ECX,EBX
        CALL dword ptr [EAX + 024h]
        NEG AL
        SBB EAX,EAX
        NEG EAX
        FLD dword ptr [track_zero_006ea454]
        INC EAX
        MOV EDI,EAX
        MOV EAX,dword ptr [ESI + 0794h]
        TEST EAX,EAX
        JLE pcm_004ec727
        LEA ECX,[ESI + 0694h]
    pcm_004ec708:
        FADD dword ptr [ECX]
        ADD ECX,08h
        DEC EAX
        JNZ pcm_004ec708
        FCOM dword ptr [track_one_006e97d8]
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004ec727
        FSTP st(0)
        FLD dword ptr [track_one_006e97d8]
    pcm_004ec727:
        FMUL dword ptr [ESP + 024h]
        MOV AL,byte ptr [ESP + 028h]
        MOV ECX,EBX
        TEST AL,AL
        FSTP dword ptr [ESP + 01ch]
        JZ pcm_004ec7a2
        MOV EDX,dword ptr [EBX]
        CALL dword ptr [EDX + 024h]
        MOV CL,byte ptr [ESP + 020h]
        CMP AL,CL
        JZ pcm_004ec76a
        NEG CL
        SBB ECX,ECX
        MOV EAX,dword ptr [ESP + 01ch]
        ADD ECX,02h
        PUSH EAX
        IMUL ECX,EBP
        PUSH ECX
        MOV ECX,dword ptr [ESP + 020h]
        push offset sound_bank_zero_scratch_00a4b7b0
        PUSH ECX
        call add_sound_pcm_004ebb30
        JMP pcm_004ec848
    pcm_004ec76a:
        TEST CL,CL
        JZ pcm_004ec788
        MOV EDX,dword ptr [ESP + 01ch]
        MOV EAX,dword ptr [ESP + 018h]
        PUSH EDX
        PUSH EBP
        push offset sound_bank_zero_scratch_00a4b7b0
        PUSH EAX
        call add_sound_pcm_stereo_mono_004ebc40
        JMP pcm_004ec848
    pcm_004ec788:
        MOV ECX,dword ptr [ESP + 01ch]
        MOV EDX,dword ptr [ESP + 018h]
        PUSH ECX
        PUSH EBP
        push offset sound_bank_zero_scratch_00a4b7b0
        PUSH EDX
        call add_sound_pcm_mono_stereo_004ebdc0
        JMP pcm_004ec848
    pcm_004ec7a2:
        MOV EAX,dword ptr [EBX]
        CALL dword ptr [EAX + 024h]
        MOV CL,byte ptr [ESP + 020h]
        CMP AL,CL
        JZ pcm_004ec818
        FLD dword ptr [ESP + 01ch]
        FCOMP qword ptr [sound_bank_copy_threshold_006f39a8]
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004ec7f7
        MOV ECX,EDI
        MOV EDI,dword ptr [ESP + 018h]
        IMUL ECX,EBP
        ADD ECX,ECX
        mov esi, offset sound_bank_zero_scratch_00a4b7b0
        MOV EDX,ECX
        MOV EAX,dword ptr [EBX]
        SHR ECX,02h
        rep movsd
        MOV ECX,EDX
        AND ECX,03h
        rep movsb
        MOV ECX,EBX
        CALL dword ptr [EAX + 01ch]
        MOV ECX,dword ptr [ESP + 02ch]
        POP EDI
        MOV EAX,EBP
        POP ESI
        FSTP dword ptr [ECX]
        POP EBP
        POP EBX
        POP ECX
        RET 018h
    pcm_004ec7f7:
        NEG CL
        SBB ECX,ECX
        MOV EAX,dword ptr [ESP + 01ch]
        ADD ECX,02h
        PUSH EAX
        IMUL ECX,EBP
        PUSH ECX
        MOV ECX,dword ptr [ESP + 020h]
        push offset sound_bank_zero_scratch_00a4b7b0
        PUSH ECX
        call copy_sound_pcm_004eb960
        JMP pcm_004ec848
    pcm_004ec818:
        TEST CL,CL
        JZ pcm_004ec833
        MOV EDX,dword ptr [ESP + 01ch]
        MOV EAX,dword ptr [ESP + 018h]
        PUSH EDX
        PUSH EBP
        push offset sound_bank_zero_scratch_00a4b7b0
        PUSH EAX
        call copy_sound_pcm_stereo_mono_004eba10
        JMP pcm_004ec848
    pcm_004ec833:
        MOV ECX,dword ptr [ESP + 01ch]
        MOV EDX,dword ptr [ESP + 018h]
        PUSH ECX
        PUSH EBP
        push offset sound_bank_zero_scratch_00a4b7b0
        PUSH EDX
        call copy_sound_pcm_mono_stereo_004ebae0
    pcm_004ec848:
        MOV EAX,dword ptr [EBX]
        ADD ESP,010h
        MOV ECX,EBX
        CALL dword ptr [EAX + 01ch]
        MOV ECX,dword ptr [ESP + 02ch]
        POP EDI
        MOV EAX,EBP
        POP ESI
        FSTP dword ptr [ECX]
        POP EBP
        POP EBX
        POP ECX
        RET 018h
    pcm_004ec862:
        MOV EDX,dword ptr [EAX + 0b9h]
        MOV ESI,dword ptr [ESI + EDX*04h + 0610h]
        MOV ECX,ESI
        MOV EDI,dword ptr [ESI]
        CALL dword ptr [EDI + 024h]
        TEST AL,AL
        SETZ AL
        PUSH EAX
        PUSH EBP
        push offset sound_bank_zero_scratch_00a4b7b0
        MOV ECX,ESI
        CALL dword ptr [EDI + 0ch]
        MOV CL,byte ptr [ESP + 020h]
        MOV EBX,EAX
        NEG CL
        SBB ECX,ECX
        MOV EDI,dword ptr [ESP + 018h]
        ADD ECX,02h
        XOR EAX,EAX
        IMUL ECX,EBX
        ADD ECX,ECX
        MOV EDX,ECX
        SHR ECX,02h
        rep stosd
        MOV ECX,EDX
        AND ECX,03h
        rep stosb
        MOV EAX,dword ptr [ESI]
        MOV ECX,ESI
        CALL dword ptr [EAX + 01ch]
        MOV ECX,dword ptr [ESP + 02ch]
        POP EDI
        POP ESI
        MOV EAX,EBX
        FSTP dword ptr [ECX]
        POP EBP
        POP EBX
        POP ECX
        RET 018h
    pcm_004ec8c4:
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        POP ECX
        RET 018h
    }
}

}
