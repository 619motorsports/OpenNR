#include "sound_bank_pcm.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_links.h"

namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_link_constant_006ed098;

// Retain native x87/MMX state and callback capture boundaries.
__declspec(naked) std::uint32_t __fastcall mix_sound_bank_primary_004eb4d0(
    SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        SUB ESP,0110h
        PUSH EBX
        PUSH EBP
        MOV EBX,dword ptr [ESP + 0120h]
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV EAX,dword ptr [ESI + 079ch]
        TEST EAX,EAX
        JLE pcm_004eb514
        MOV EDI,dword ptr [ESI + 0798h]
        MOV EBP,EAX
    pcm_004eb4f5:
        MOV EAX,dword ptr [EDI]
        MOV ECX,dword ptr [EAX + 0b9h]
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        TEST ECX,ECX
        JZ pcm_004eb50e
        MOV EDX,dword ptr [ECX]
        PUSH EBX
        CALL dword ptr [EDX + 010h]
    pcm_004eb50e:
        ADD EDI,04h
        DEC EBP
        JNZ pcm_004eb4f5
    pcm_004eb514:
        MOV AL,byte ptr [ESI + 07c3h]
        MOV dword ptr [ESP + 018h],00h
        FLD dword ptr [track_one_006e97d8]
        TEST AL,AL
        JZ pcm_004eb57b
        MOV EAX,dword ptr [ESI]
        MOV ECX,ESI
        FSTP st(0)
        CALL dword ptr [EAX + 034h]
        FSUB dword ptr [sound_bank_crossfade_start_006ea504]
        FMUL dword ptr [sound_bank_crossfade_scale_006f3964]
        FCOM dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,05h
        JP pcm_004eb558
        FSTP st(0)
        FLD dword ptr [track_zero_006ea454]
        JMP pcm_004eb56f
    pcm_004eb558:
        FCOM dword ptr [track_one_006e97d8]
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004eb56f
        FSTP st(0)
        FLD dword ptr [track_one_006e97d8]
    pcm_004eb56f:
        FLD dword ptr [track_one_006e97d8]
        FSUB st(0),st(1)
        FSTP dword ptr [ESP + 018h]
    pcm_004eb57b:
        MOV EAX,dword ptr [ESI + 0794h]
        TEST EAX,EAX
        JLE pcm_004eb94f
        MOV CL,byte ptr [ESI + 07c3h]
        TEST CL,CL
        JZ pcm_004eb5b9
        XOR ECX,ECX
        TEST EAX,EAX
        JLE pcm_004eb5b9
        LEA EAX,[ESI + 0694h]
    pcm_004eb59f:
        MOV EDX,dword ptr [EAX]
        ADD EAX,08h
        FLD st(0)
        FMUL dword ptr [EAX + -08h]
        MOV dword ptr [ESP + ECX*08h + 024h],EDX
        INC ECX
        FSTP dword ptr [EAX + -08h]
        CMP ECX,dword ptr [ESI + 0794h]
        JL pcm_004eb59f
    pcm_004eb5b9:
        MOV CL,byte ptr [ESP + 012ch]
        MOV EBP,dword ptr [ESI + 0790h]
        NEG CL
        MOV EAX,dword ptr [EBP]
        SBB ECX,ECX
        ADD ECX,02h
        TEST EAX,EAX
        FSTP st(0)
        MOV dword ptr [ESP + 014h],ECX
        JZ pcm_004eb73b
        MOV EAX,dword ptr [EAX + 0b9h]
        MOV EAX,dword ptr [ESI + EAX*04h + 0610h]
        TEST EAX,EAX
        JZ pcm_004eb73b
        MOV EDX,dword ptr [EAX]
        MOV ECX,EAX
        CALL dword ptr [EDX + 024h]
        FLD dword ptr [ESI + 0694h]
        FCOMP qword ptr [sound_bank_mix_threshold_006ef6d8]
        NEG AL
        SBB EAX,EAX
        NEG EAX
        INC EAX
        MOV dword ptr [ESP + 010h],EAX
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004eb721
        MOV EAX,dword ptr [EBP]
        MOV CL,byte ptr [EAX + 0b8h]
        TEST CL,CL
        JZ pcm_004eb721
        MOV ECX,dword ptr [EAX + 0b9h]
        LEA EAX,[ECX + ECX*02h]
        LEA EDX,[ESI + ECX*01h]
        CMP byte ptr [EDX + EAX*04h + 047ch],00h
        JNZ pcm_004eb666
        LEA EAX,[ECX + ECX*02h + 0108h]
        LEA EDX,[ESI + ECX*01h + 058h]
        FLD dword ptr [EDX + EAX*04h]
        FCOMP qword ptr [track_link_constant_006ed098]
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004eb721
    pcm_004eb666:
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EAX,dword ptr [ECX]
        MOV dword ptr [ESP + 014h],EAX
        CALL dword ptr [EAX + 024h]
        MOV ECX,dword ptr [EBP]
        TEST AL,AL
        MOV EDX,dword ptr [ECX + 0b9h]
        SETZ AL
        MOV ECX,dword ptr [ESI + EDX*04h + 0610h]
        PUSH EAX
        MOV EAX,dword ptr [ESP + 018h]
        PUSH EBX
        push offset sound_bank_primary_scratch_00997c10
        CALL dword ptr [EAX + 0ch]
        MOV ECX,dword ptr [EBP]
        MOV EDX,dword ptr [ECX + 0b9h]
        MOV ECX,dword ptr [ESI + EDX*04h + 0610h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 024h]
        MOV CL,byte ptr [ESP + 012ch]
        CMP AL,CL
        JZ pcm_004eb6df
        MOV EAX,dword ptr [ESP + 010h]
        MOV ECX,dword ptr [ESI + 0694h]
        IMUL EAX,EBX
        MOV EDX,dword ptr [ESP + 0124h]
        PUSH ECX
        PUSH EAX
        push offset sound_bank_primary_scratch_00997c10
        PUSH EDX
        call copy_sound_pcm_004eb960
        ADD ESP,010h
        JMP pcm_004eb757
    pcm_004eb6df:
        TEST CL,CL
        JZ pcm_004eb702
        MOV EAX,dword ptr [ESI + 0694h]
        MOV ECX,dword ptr [ESP + 0124h]
        PUSH EAX
        PUSH EBX
        push offset sound_bank_primary_scratch_00997c10
        PUSH ECX
        call copy_sound_pcm_stereo_mono_004eba10
        ADD ESP,010h
        JMP pcm_004eb757
    pcm_004eb702:
        MOV EDX,dword ptr [ESI + 0694h]
        MOV EAX,dword ptr [ESP + 0124h]
        PUSH EDX
        PUSH EBX
        push offset sound_bank_primary_scratch_00997c10
        PUSH EAX
        call copy_sound_pcm_mono_stereo_004ebae0
        ADD ESP,010h
        JMP pcm_004eb757
    pcm_004eb721:
        MOV ECX,dword ptr [EBP]
        PUSH EBX
        MOV EDX,dword ptr [ECX + 0b9h]
        MOV ECX,dword ptr [ESI + EDX*04h + 0610h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 010h]
        MOV ECX,dword ptr [ESP + 014h]
    pcm_004eb73b:
        IMUL ECX,EBX
        MOV EDI,dword ptr [ESP + 0124h]
        ADD ECX,ECX
        MOV EDX,ECX
        XOR EAX,EAX
        SHR ECX,02h
        rep stosd
        MOV ECX,EDX
        AND ECX,03h
        rep stosb
    pcm_004eb757:
        MOV EAX,dword ptr [ESI + 0794h]
        CMP EAX,01h
        JLE pcm_004eb8e1
        ADD EBP,04h
        LEA ECX,[ESI + 069ch]
        DEC EAX
        MOV dword ptr [ESP + 010h],ECX
        MOV dword ptr [ESP + 014h],EAX
    pcm_004eb778:
        MOV EAX,dword ptr [EBP]
        TEST EAX,EAX
        JZ pcm_004eb8c4
        MOV EDX,dword ptr [EAX + 0b9h]
        MOV ECX,dword ptr [ESI + EDX*04h + 0610h]
        TEST ECX,ECX
        JZ pcm_004eb8c4
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 024h]
        MOV ECX,dword ptr [ESP + 010h]
        NEG AL
        FLD dword ptr [ECX]
        FCOMP qword ptr [sound_bank_mix_threshold_006ef6d8]
        SBB EAX,EAX
        NEG EAX
        INC EAX
        MOV dword ptr [ESP + 01ch],EAX
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004eb8ae
        MOV EAX,dword ptr [EBP]
        MOV CL,byte ptr [EAX + 0b8h]
        TEST CL,CL
        JZ pcm_004eb8ae
        MOV ECX,dword ptr [EAX + 0b9h]
        LEA EDX,[ECX + ECX*02h]
        LEA EAX,[ESI + ECX*01h]
        CMP byte ptr [EAX + EDX*04h + 047ch],00h
        JNZ pcm_004eb809
        LEA EDX,[ECX + ECX*02h + 0108h]
        LEA EAX,[ESI + ECX*01h + 058h]
        FLD dword ptr [EAX + EDX*04h]
        FCOMP qword ptr [track_link_constant_006ed098]
        FNSTSW AX
        AND EAX,04100h
        JNZ pcm_004eb8ae
    pcm_004eb809:
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EDI,dword ptr [ECX]
        CALL dword ptr [EDI + 024h]
        MOV EDX,dword ptr [EBP]
        MOV EBX,dword ptr [ESP + 0128h]
        TEST AL,AL
        MOV EAX,dword ptr [EDX + 0b9h]
        SETZ CL
        PUSH ECX
        MOV ECX,dword ptr [ESI + EAX*04h + 0610h]
        PUSH EBX
        push offset sound_bank_primary_scratch_00997c10
        CALL dword ptr [EDI + 0ch]
        MOV ECX,dword ptr [EBP]
        MOV EDX,dword ptr [ECX + 0b9h]
        MOV ECX,dword ptr [ESI + EDX*04h + 0610h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 024h]
        MOV CL,byte ptr [ESP + 012ch]
        CMP AL,CL
        JZ pcm_004eb881
        MOV EAX,dword ptr [ESP + 01ch]
        MOV ECX,dword ptr [ESP + 010h]
        IMUL EAX,EBX
        MOV EDX,dword ptr [ECX]
        PUSH EDX
        PUSH EAX
        MOV EAX,dword ptr [ESP + 012ch]
        push offset sound_bank_primary_scratch_00997c10
        PUSH EAX
        call add_sound_pcm_004ebb30
        ADD ESP,010h
        JMP pcm_004eb8c4
    pcm_004eb881:
        MOV EAX,dword ptr [ESP + 0124h]
        TEST CL,CL
        MOV ECX,dword ptr [ESP + 010h]
        MOV EDX,dword ptr [ECX]
        PUSH EDX
        PUSH EBX
        push offset sound_bank_primary_scratch_00997c10
        PUSH EAX
        JZ pcm_004eb8a4
        call add_sound_pcm_stereo_mono_004ebc40
        ADD ESP,010h
        JMP pcm_004eb8c4
    pcm_004eb8a4:
        call add_sound_pcm_mono_stereo_004ebdc0
        ADD ESP,010h
        JMP pcm_004eb8c4
    pcm_004eb8ae:
        MOV ECX,dword ptr [EBP]
        PUSH EBX
        MOV EDX,dword ptr [ECX + 0b9h]
        MOV ECX,dword ptr [ESI + EDX*04h + 0610h]
        MOV EAX,dword ptr [ECX]
        CALL dword ptr [EAX + 010h]
    pcm_004eb8c4:
        MOV EDX,dword ptr [ESP + 010h]
        MOV EAX,dword ptr [ESP + 014h]
        ADD EDX,08h
        ADD EBP,04h
        DEC EAX
        MOV dword ptr [ESP + 010h],EDX
        MOV dword ptr [ESP + 014h],EAX
        JNZ pcm_004eb778
    pcm_004eb8e1:
        MOV AL,byte ptr [ESI + 07c3h]
        TEST AL,AL
        JZ pcm_004eb940
        MOV ECX,dword ptr [ESI + 0794h]
        XOR EAX,EAX
        TEST ECX,ECX
        JLE pcm_004eb911
        LEA ECX,[ESI + 0694h]
    pcm_004eb8fd:
        MOV EDX,dword ptr [ESP + EAX*08h + 024h]
        INC EAX
        MOV dword ptr [ECX],EDX
        MOV EDX,dword ptr [ESI + 0794h]
        ADD ECX,08h
        CMP EAX,EDX
        JL pcm_004eb8fd
    pcm_004eb911:
        MOV EDX,dword ptr [ESP + 018h]
        MOV EAX,dword ptr [ESI]
        LEA ECX,[ESP + 01ch]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0130h]
        PUSH 01h
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0130h]
        PUSH ECX
        PUSH EBX
        PUSH EDX
        MOV ECX,ESI
        CALL dword ptr [EAX + 038h]
        CMP EAX,EBX
        JNC pcm_004eb940
        MOV byte ptr [ESI + 07c3h],00h
    pcm_004eb940:
        POP EDI
        POP ESI
        MOV EAX,EBX
        POP EBP
        POP EBX
        ADD ESP,0110h
        RET 0ch
    pcm_004eb94f:
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        FSTP st(0)
        POP EBX
        ADD ESP,0110h
        RET 0ch
    }
}

}
