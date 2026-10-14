#include "rts_profile.h"

namespace nr::physics {

// rts.dll 0x100108b0, complete original body.
__declspec(naked) std::uint8_t __cdecl rts_valid_profile_name_100108b0(const char*) {
    __asm {
        PUSH EBX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0xc]
        PUSH ESI
        TEST EBP,EBP
        PUSH EDI
        JZ L1001094c
        MOV DL,byte ptr [EBP]
        TEST DL,DL
        JZ L1001094c
        MOV EDI,EBP
        OR ECX,0xffffffff
        XOR EAX,EAX
        REPNE SCASB
        NOT ECX
        MOVSX EAX,DL
        DEC ECX
        PUSH EAX
        MOV ESI,ECX
        MOV dword ptr [ESP + 0x18],ESI
        CALL rts_profile_isspace_10016a3f
        ADD ESP,0x4
        TEST EAX,EAX
        JNZ L1001094c
        MOVSX ECX,byte ptr [ESI + EBP*0x1 + -0x1]
        PUSH ECX
        CALL rts_profile_isspace_10016a3f
        ADD ESP,0x4
        TEST EAX,EAX
        JNZ L1001094c
        XOR EDI,EDI
        TEST ESI,ESI
        JLE L10010945
    L10010905:
        MOV BL,byte ptr [EDI + EBP*0x1]
        MOVSX ESI,BL
        PUSH ESI
        CALL rts_profile_ispunct_10016a67
        ADD ESP,0x4
        TEST EAX,EAX
        JZ L1001091d
        CMP BL,0x5f
        JNZ L1001094c
    L1001091d:
        PUSH ESI
        CALL rts_profile_iscntrl_10016b19
        ADD ESP,0x4
        TEST EAX,EAX
        JNZ L1001094c
        PUSH ESI
        CALL rts_profile_isprint_10016abd
        ADD ESP,0x4
        TEST EAX,EAX
        JZ L1001094c
        CMP BL,0x3b
        JZ L1001094c
        MOV EAX,dword ptr [ESP + 0x14]
        INC EDI
        CMP EDI,EAX
        JL L10010905
    L10010945:
        POP EDI
        POP ESI
        POP EBP
        MOV AL,0x1
        POP EBX
        RET
    L1001094c:
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET
    }
}

}

