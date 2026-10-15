#include "sound_bank_playback_control.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

using nr::physics::track_one_006e97d8;

// Capture the destination table before the source callback and its live x87 result.
__declspec(naked) void __fastcall transition_sound_bank_children_004eaea0(
    SoundBankResource*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        PUSH ECX
        MOV EAX,dword ptr [ESP + 0ch]
        PUSH EBX
        PUSH EBP
        PUSH ESI
        TEST EAX,EAX
        PUSH EDI
        MOV ESI,ECX
        JNZ bank_children_004eb002
        MOV EAX,dword ptr [ESI + 07a4h]
        TEST EAX,EAX
        JZ bank_children_004eb14f
        CMP dword ptr [ESP + 018h],01h
        JNZ bank_children_004eafa6
        MOV ECX,dword ptr [ESI + 07b4h]
        TEST ECX,ECX
        JZ bank_children_004eb14f
        MOV ECX,dword ptr [ESI + 07b0h]
        TEST EAX,EAX
        MOV EDX,dword ptr [ECX]
        MOV ECX,dword ptr [EDX + 0b9h]
        MOV dword ptr [ESP + 010h],ECX
        JLE bank_children_004eaf42
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EBX,dword ptr [ESI + 07a0h]
        MOV dword ptr [ESP + 018h],ECX
        MOV dword ptr [ESP + 01ch],EAX
        JMP bank_children_004eaf0b
    bank_children_004eaf07:
        MOV ECX,dword ptr [ESP + 018h]
    bank_children_004eaf0b:
        MOV EAX,dword ptr [EBX]
        MOV EDX,dword ptr [ECX]
        MOV EAX,dword ptr [EAX + 0b9h]
        MOV EDI,dword ptr [ESI + EAX*04h + 0610h]
        MOV EBP,dword ptr [EDI]
        CALL dword ptr [EDX + 01ch]
        FSUBR dword ptr [track_one_006e97d8]
        PUSH ECX
        MOV ECX,EDI
        FSTP dword ptr [ESP]
        CALL dword ptr [EBP + 018h]
        MOV EAX,dword ptr [ESP + 01ch]
        ADD EBX,04h
        DEC EAX
        MOV dword ptr [ESP + 01ch],EAX
        JNZ bank_children_004eaf07
        MOV ECX,dword ptr [ESP + 010h]
    bank_children_004eaf42:
        MOV EAX,dword ptr [ESI + 07ach]
        TEST EAX,EAX
        JLE bank_children_004eb14f
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EBX,dword ptr [ESI + 07a8h]
        MOV dword ptr [ESP + 018h],ECX
        MOV dword ptr [ESP + 01ch],EAX
        JMP bank_children_004eaf6b
    bank_children_004eaf67:
        MOV ECX,dword ptr [ESP + 018h]
    bank_children_004eaf6b:
        MOV EAX,dword ptr [EBX]
        MOV EDX,dword ptr [ECX]
        MOV EAX,dword ptr [EAX + 0b9h]
        MOV EDI,dword ptr [ESI + EAX*04h + 0610h]
        MOV EBP,dword ptr [EDI]
        CALL dword ptr [EDX + 01ch]
        FSUBR dword ptr [track_one_006e97d8]
        PUSH ECX
        MOV ECX,EDI
        FSTP dword ptr [ESP]
        CALL dword ptr [EBP + 018h]
        MOV EAX,dword ptr [ESP + 01ch]
        ADD EBX,04h
        DEC EAX
        MOV dword ptr [ESP + 01ch],EAX
        JNZ bank_children_004eaf67
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 08h
    bank_children_004eafa6:
        TEST EAX,EAX
        JLE bank_children_004eafcc
        MOV EDI,dword ptr [ESI + 07a0h]
        MOV EBX,EAX
    bank_children_004eafb2:
        MOV EAX,dword ptr [EDI]
        MOV ECX,dword ptr [EAX + 0b9h]
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 014h]
        ADD EDI,04h
        DEC EBX
        JNZ bank_children_004eafb2
    bank_children_004eafcc:
        MOV EBX,dword ptr [ESI + 07ach]
        TEST EBX,EBX
        JLE bank_children_004eb14f
        MOV EDI,dword ptr [ESI + 07a8h]
    bank_children_004eafe0:
        MOV EAX,dword ptr [EDI]
        MOV ECX,dword ptr [EAX + 0b9h]
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 014h]
        ADD EDI,04h
        DEC EBX
        JNZ bank_children_004eafe0
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 08h
    bank_children_004eb002:
        CMP EAX,01h
        JNZ bank_children_004eb14f
        MOV EAX,dword ptr [ESI + 07b4h]
        TEST EAX,EAX
        JZ bank_children_004eb14f
        MOV ECX,dword ptr [ESP + 018h]
        TEST ECX,ECX
        JNZ bank_children_004eb0ff
        MOV ECX,dword ptr [ESI + 07a4h]
        TEST ECX,ECX
        JZ bank_children_004eb14f
        MOV ECX,dword ptr [ESI + 07a0h]
        TEST EAX,EAX
        MOV EDX,dword ptr [ECX]
        MOV ECX,dword ptr [EDX + 0b9h]
        MOV dword ptr [ESP + 010h],ECX
        JLE bank_children_004eb09b
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EBX,dword ptr [ESI + 07b0h]
        MOV dword ptr [ESP + 018h],ECX
        MOV dword ptr [ESP + 01ch],EAX
        JMP bank_children_004eb064
    bank_children_004eb060:
        MOV ECX,dword ptr [ESP + 018h]
    bank_children_004eb064:
        MOV EAX,dword ptr [EBX]
        MOV EDX,dword ptr [ECX]
        MOV EAX,dword ptr [EAX + 0b9h]
        MOV EDI,dword ptr [ESI + EAX*04h + 0610h]
        MOV EBP,dword ptr [EDI]
        CALL dword ptr [EDX + 01ch]
        FSUBR dword ptr [track_one_006e97d8]
        PUSH ECX
        MOV ECX,EDI
        FSTP dword ptr [ESP]
        CALL dword ptr [EBP + 018h]
        MOV EAX,dword ptr [ESP + 01ch]
        ADD EBX,04h
        DEC EAX
        MOV dword ptr [ESP + 01ch],EAX
        JNZ bank_children_004eb060
        MOV ECX,dword ptr [ESP + 010h]
    bank_children_004eb09b:
        MOV EAX,dword ptr [ESI + 07bch]
        TEST EAX,EAX
        JLE bank_children_004eb14f
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EBX,dword ptr [ESI + 07b8h]
        MOV dword ptr [ESP + 018h],ECX
        MOV dword ptr [ESP + 01ch],EAX
        JMP bank_children_004eb0c4
    bank_children_004eb0c0:
        MOV ECX,dword ptr [ESP + 018h]
    bank_children_004eb0c4:
        MOV EAX,dword ptr [EBX]
        MOV EDX,dword ptr [ECX]
        MOV EAX,dword ptr [EAX + 0b9h]
        MOV EDI,dword ptr [ESI + EAX*04h + 0610h]
        MOV EBP,dword ptr [EDI]
        CALL dword ptr [EDX + 01ch]
        FSUBR dword ptr [track_one_006e97d8]
        PUSH ECX
        MOV ECX,EDI
        FSTP dword ptr [ESP]
        CALL dword ptr [EBP + 018h]
        MOV EAX,dword ptr [ESP + 01ch]
        ADD EBX,04h
        DEC EAX
        MOV dword ptr [ESP + 01ch],EAX
        JNZ bank_children_004eb0c0
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 08h
    bank_children_004eb0ff:
        TEST EAX,EAX
        JLE bank_children_004eb125
        MOV EDI,dword ptr [ESI + 07b0h]
        MOV EBX,EAX
    bank_children_004eb10b:
        MOV EAX,dword ptr [EDI]
        MOV ECX,dword ptr [EAX + 0b9h]
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 014h]
        ADD EDI,04h
        DEC EBX
        JNZ bank_children_004eb10b
    bank_children_004eb125:
        MOV EBX,dword ptr [ESI + 07bch]
        TEST EBX,EBX
        JLE bank_children_004eb14f
        MOV EDI,dword ptr [ESI + 07b8h]
    bank_children_004eb135:
        MOV EAX,dword ptr [EDI]
        MOV ECX,dword ptr [EAX + 0b9h]
        MOV ECX,dword ptr [ESI + ECX*04h + 0610h]
        MOV EDX,dword ptr [ECX]
        CALL dword ptr [EDX + 014h]
        ADD EDI,04h
        DEC EBX
        JNZ bank_children_004eb135
    bank_children_004eb14f:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        POP ECX
        RET 08h
    }
}

}

