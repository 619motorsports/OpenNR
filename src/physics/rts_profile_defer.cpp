#include "rts_profile.h"

namespace nr::physics {

// rts.dll 0x10010960, complete original body.
__declspec(naked) std::uint8_t __cdecl rts_defer_profile_10010960(nr2003::core::SeriesProfileValue*) {
    __asm {
        PUSH EBX
        MOV EBX,dword ptr [ESP + 0x8]
        PUSH EBP
        PUSH ESI
        TEST EBX,EBX
        JZ L10010a19
        MOV EBP,dword ptr [EBX + 0x8]
        MOV ESI,dword ptr [EBX + 0xc]
        PUSH EBP
        CALL rts_valid_profile_name_100108b0
        ADD ESP,0x4
        TEST AL,AL
        JZ L10010a19
        PUSH ESI
        CALL rts_valid_profile_name_100108b0
        ADD ESP,0x4
        TEST AL,AL
        JZ L10010a19
        PUSH EDI
        XOR EDI,EDI
        CALL rts_profile_deferred_head_10010340
        MOV ESI,dword ptr [EAX]
        MOV dword ptr [ESP + 0x14],EAX
        TEST ESI,ESI
        JZ L100109fb
    L100109a9:
        MOV EAX,dword ptr [ESI + 0x4]
        MOV ECX,dword ptr [EBX + 0x4]
        SUB EAX,ECX
        JNS L100109b7
        MOV EDI,ESI
        JMP L100109ec
    L100109b7:
        TEST EAX,EAX
        JG L100109f3
        MOV EAX,dword ptr [ESI + 0x8]
        PUSH EBP
        PUSH EAX
        CALL rts_compare_profile_names_100180e0
        ADD ESP,0x8
        TEST EAX,EAX
        JGE L100109d0
        MOV EDI,ESI
        JMP L100109ec
    L100109d0:
        JG L100109f3
        MOV EAX,dword ptr [EBX + 0xc]
        MOV ECX,dword ptr [ESI + 0xc]
        PUSH EAX
        PUSH ECX
        CALL rts_compare_profile_names_100180e0
        ADD ESP,0x8
        TEST EAX,EAX
        JGE L100109ea
        MOV EDI,ESI
        JMP L100109ec
    L100109ea:
        JG L100109f3
    L100109ec:
        MOV ESI,dword ptr [ESI + 0x1e]
        TEST ESI,ESI
        JNZ L100109a9
    L100109f3:
        TEST EDI,EDI
        JNZ L10010a09
        MOV EAX,dword ptr [ESP + 0x14]
    L100109fb:
        MOV EDX,dword ptr [EAX]
        POP EDI
        MOV dword ptr [EBX + 0x1e],EDX
        POP ESI
        MOV dword ptr [EAX],EBX
        POP EBP
        MOV AL,0x1
        POP EBX
        RET
    L10010a09:
        MOV EAX,dword ptr [EDI + 0x1e]
        MOV dword ptr [EDI + 0x1e],EBX
        POP EDI
        POP ESI
        MOV dword ptr [EBX + 0x1e],EAX
        POP EBP
        MOV AL,0x1
        POP EBX
        RET
    L10010a19:
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET
    }
}

}

