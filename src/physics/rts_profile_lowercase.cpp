#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x100179d7, complete original body.
__declspec(naked) std::int32_t __cdecl rts_profile_tolower_100179d7(std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        CMP dword ptr [rts_profile_locale_ids_10058c1c + 0x8],0x0
        PUSH EBX
        PUSH ESI
        PUSH EDI
        JNZ L10017a04
        MOV EAX,dword ptr [EBP + 0x8]
        CMP EAX,0x41
        JL L10017a9d
        CMP EAX,0x5a
        JG L10017a9d
        ADD EAX,0x20
        JMP L10017a9d
    L10017a04:
        MOV EBX,dword ptr [EBP + 0x8]
        MOV EDI,0x100
        PUSH 0x1
        CMP EBX,EDI
        POP ESI
        JGE L10017a38
        CMP dword ptr [rts_profile_multibyte_width_1002c83c],ESI
        JLE L10017a26
        PUSH ESI
        PUSH EBX
        CALL rts_profile_classify_10019e2b
        POP ECX
        POP ECX
        JMP L10017a30
    L10017a26:
        MOV EAX,[rts_profile_character_pointer_1002c630]
        MOV AL,byte ptr [EAX + EBX*0x2]
        AND EAX,ESI
    L10017a30:
        TEST EAX,EAX
        JNZ L10017a38
    L10017a34:
        MOV EAX,EBX
        JMP L10017a9d
    L10017a38:
        MOV EDX,dword ptr [rts_profile_character_pointer_1002c630]
        MOV EAX,EBX
        SAR EAX,0x8
        MOVZX ECX,AL
        TEST byte ptr [EDX + ECX*0x2 + 0x1],0x80
        JZ L10017a5c
        AND byte ptr [EBP + 0xa],0x0
        PUSH 0x2
        MOV byte ptr [EBP + 0x8],AL
        MOV byte ptr [EBP + 0x9],BL
        POP EAX
        JMP L10017a65
    L10017a5c:
        AND byte ptr [EBP + 0x9],0x0
        MOV byte ptr [EBP + 0x8],BL
        MOV EAX,ESI
    L10017a65:
        PUSH ESI
        PUSH 0x0
        LEA ECX,[EBP + -0x4]
        PUSH 0x3
        PUSH ECX
        PUSH EAX
        LEA EAX,[EBP + 0x8]
        PUSH EAX
        PUSH EDI
        PUSH dword ptr [rts_profile_locale_ids_10058c1c + 0x8]
        CALL rts_profile_map_text_1001bd9e
        ADD ESP,0x20
        TEST EAX,EAX
        JZ L10017a34
        CMP EAX,ESI
        JNZ L10017a90
        MOVZX EAX,byte ptr [EBP + -0x4]
        JMP L10017a9d
    L10017a90:
        MOVZX EAX,byte ptr [EBP + -0x3]
        MOVZX ECX,byte ptr [EBP + -0x4]
        SHL EAX,0x8
        OR EAX,ECX
    L10017a9d:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
