#include "crt_multibyte.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_build_multibyte_case_006d6224() {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0x514
            LEA EAX,[EBP + -0x14]
            PUSH ESI
            PUSH EAX
            PUSH dword ptr [crt_multibyte_codepage_00fae910]
            CALL dword ptr [GetCPInfo]
            CMP EAX,0x1
            JNZ loc_006d635d
            XOR EAX,EAX
            MOV ESI,0x100
        loc_006d624e:
            MOV byte ptr [EBP + EAX*0x1 + -0x114],AL
            INC EAX
            CMP EAX,ESI
            JC loc_006d624e
            MOV AL,byte ptr [EBP + -0xe]
            MOV byte ptr [EBP + -0x114],0x20
            TEST AL,AL
            JZ loc_006d629f
            PUSH EBX
            PUSH EDI
            LEA EDX,[EBP + -0xd]
        loc_006d626d:
            MOVZX ECX,byte ptr [EDX]
            MOVZX EAX,AL
            CMP EAX,ECX
            JA loc_006d6294
            SUB ECX,EAX
            LEA EDI,[EBP + EAX*0x1 + -0x114]
            INC ECX
            MOV EAX,0x20202020
            MOV EBX,ECX
            SHR ECX,0x2
            REP STOSD
            MOV ECX,EBX
            AND ECX,0x3
            REP STOSB
        loc_006d6294:
            INC EDX
            INC EDX
            MOV AL,byte ptr [EDX + -0x1]
            TEST AL,AL
            JNZ loc_006d626d
            POP EDI
            POP EBX
        loc_006d629f:
            PUSH 0x0
            LEA EAX,[EBP + -0x514]
            PUSH dword ptr [crt_multibyte_lcid_00faeb44]
            PUSH dword ptr [crt_multibyte_codepage_00fae910]
            PUSH EAX
            LEA EAX,[EBP + -0x114]
            PUSH ESI
            PUSH EAX
            PUSH 0x1
            CALL locale_character_type_006d67bf
            PUSH 0x0
            LEA EAX,[EBP + -0x214]
            PUSH dword ptr [crt_multibyte_codepage_00fae910]
            PUSH ESI
            PUSH EAX
            LEA EAX,[EBP + -0x114]
            PUSH ESI
            PUSH EAX
            PUSH ESI
            PUSH dword ptr [crt_multibyte_lcid_00faeb44]
            CALL locale_map_006d02c4
            PUSH 0x0
            LEA EAX,[EBP + -0x314]
            PUSH dword ptr [crt_multibyte_codepage_00fae910]
            PUSH ESI
            PUSH EAX
            LEA EAX,[EBP + -0x114]
            PUSH ESI
            PUSH EAX
            PUSH 0x200
            PUSH dword ptr [crt_multibyte_lcid_00faeb44]
            CALL locale_map_006d02c4
            ADD ESP,0x5c
            XOR EAX,EAX
            LEA ECX,[EBP + -0x514]
        loc_006d631a:
            MOV DX,word ptr [ECX]
            TEST DL,0x1
            JZ loc_006d6338
            OR byte ptr [EAX + crt_multibyte_type_00faea40 + 1],0x10
            MOV DL,byte ptr [EBP + EAX*0x1 + -0x214]
        loc_006d6330:
            MOV byte ptr [EAX + crt_multibyte_case_00fae940],DL
            JMP loc_006d6354
        loc_006d6338:
            TEST DL,0x2
            JZ loc_006d634d
            OR byte ptr [EAX + crt_multibyte_type_00faea40 + 1],0x20
            MOV DL,byte ptr [EBP + EAX*0x1 + -0x314]
            JMP loc_006d6330
        loc_006d634d:
            AND byte ptr [EAX + crt_multibyte_case_00fae940],0x0
        loc_006d6354:
            INC EAX
            INC ECX
            INC ECX
            CMP EAX,ESI
            JC loc_006d631a
            JMP loc_006d63a6
        loc_006d635d:
            XOR EAX,EAX
            MOV ESI,0x100
        loc_006d6364:
            CMP EAX,0x41
            JC loc_006d6382
            CMP EAX,0x5a
            JA loc_006d6382
            OR byte ptr [EAX + crt_multibyte_type_00faea40 + 1],0x10
            MOV CL,AL
            ADD CL,0x20
        loc_006d637a:
            MOV byte ptr [EAX + crt_multibyte_case_00fae940],CL
            JMP loc_006d63a1
        loc_006d6382:
            CMP EAX,0x61
            JC loc_006d639a
            CMP EAX,0x7a
            JA loc_006d639a
            OR byte ptr [EAX + crt_multibyte_type_00faea40 + 1],0x20
            MOV CL,AL
            SUB CL,0x20
            JMP loc_006d637a
        loc_006d639a:
            AND byte ptr [EAX + crt_multibyte_case_00fae940],0x0
        loc_006d63a1:
            INC EAX
            CMP EAX,ESI
            JC loc_006d6364
        loc_006d63a6:
            POP ESI
            LEAVE
            RET
    }
}

}

