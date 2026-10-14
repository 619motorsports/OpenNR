#include "crt_multibyte.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_set_multibyte_codepage_006d5fd1(std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0x18
            PUSH EBX
            PUSH ESI
            PUSH EDI
            PUSH 0x19
            CALL crt_lock_006d0236
            PUSH dword ptr [EBP + 0x8]
            CALL crt_resolve_multibyte_codepage_006d617e
            MOV EBX,EAX
            POP ECX
            CMP EBX,dword ptr [crt_multibyte_codepage_00fae910]
            POP ECX
            MOV dword ptr [EBP + 0x8],EBX
            JNZ loc_006d5fff
        loc_006d5ff8:
            XOR ESI,ESI
            JMP loc_006d616f
        loc_006d5fff:
            TEST EBX,EBX
            JZ loc_006d615d
            XOR EDX,EDX
            MOV EAX,offset crt_multibyte_profiles_007602e8
        loc_006d600e:
            CMP dword ptr [EAX],EBX
            JZ loc_006d6086
            ADD EAX,0x30
            INC EDX
            CMP EAX,offset crt_multibyte_profiles_007602e8 + 240
            JL loc_006d600e
            LEA EAX,[EBP + -0x18]
            PUSH EAX
            PUSH EBX
            CALL dword ptr [GetCPInfo]
            PUSH 0x1
            POP ESI
            CMP EAX,ESI
            JNZ loc_006d6154
            PUSH 0x40
            AND dword ptr [crt_multibyte_lcid_00faeb44],0x0
            POP ECX
            XOR EAX,EAX
            MOV EDI,offset crt_multibyte_type_00faea40
            CMP dword ptr [EBP + -0x18],ESI
            REP STOSD
            STOSB
            MOV dword ptr [crt_multibyte_codepage_00fae910],EBX
            JBE loc_006d6141
            CMP byte ptr [EBP + -0x12],0x0
            JZ loc_006d611c
            LEA ECX,[EBP + -0x11]
        loc_006d6063:
            MOV DL,byte ptr [ECX]
            TEST DL,DL
            JZ loc_006d611c
            MOVZX EAX,byte ptr [ECX + -0x1]
            MOVZX EDX,DL
        loc_006d6074:
            CMP EAX,EDX
            JA loc_006d6110
            OR byte ptr [EAX + crt_multibyte_type_00faea40 + 1],0x4
            INC EAX
            JMP loc_006d6074
        loc_006d6086:
            AND dword ptr [EBP + -0x4],0x0
            PUSH 0x40
            POP ECX
            XOR EAX,EAX
            MOV EDI,offset crt_multibyte_type_00faea40
            LEA ESI,[EDX + EDX*0x2]
            REP STOSD
            SHL ESI,0x4
            STOSB
            LEA EBX,[ESI + crt_multibyte_profiles_007602e8 + 16]
        loc_006d60a3:
            CMP byte ptr [EBX],0x0
            MOV ECX,EBX
            JZ loc_006d60d6
        loc_006d60aa:
            MOV DL,byte ptr [ECX + 0x1]
            TEST DL,DL
            JZ loc_006d60d6
            MOVZX EAX,byte ptr [ECX]
            MOVZX EDI,DL
            CMP EAX,EDI
            JA loc_006d60cf
            MOV EDX,dword ptr [EBP + -0x4]
            MOV DL,byte ptr [EDX + crt_multibyte_flags_007602e0]
        loc_006d60c4:
            OR byte ptr [EAX + crt_multibyte_type_00faea40 + 1],DL
            INC EAX
            CMP EAX,EDI
            JBE loc_006d60c4
        loc_006d60cf:
            INC ECX
            INC ECX
            CMP byte ptr [ECX],0x0
            JNZ loc_006d60aa
        loc_006d60d6:
            INC dword ptr [EBP + -0x4]
            ADD EBX,0x8
            CMP dword ptr [EBP + -0x4],0x4
            JC loc_006d60a3
            MOV EAX,dword ptr [EBP + 0x8]
            MOV dword ptr [crt_multibyte_active_00fae92c],0x1
            PUSH EAX
            MOV [crt_multibyte_codepage_00fae910],EAX
            CALL crt_multibyte_locale_006d61c8
            LEA ESI,[ESI + crt_multibyte_profiles_007602e8 + 4]
            MOV EDI,offset crt_multibyte_fullwidth_00fae920
            MOVSD
            MOVSD
            POP ECX
            MOV [crt_multibyte_lcid_00faeb44],EAX
            MOVSD
            JMP loc_006d6162
        loc_006d6110:
            INC ECX
            INC ECX
            CMP byte ptr [ECX + -0x1],0x0
            JNZ loc_006d6063
        loc_006d611c:
            MOV EAX,ESI
        loc_006d611e:
            OR byte ptr [EAX + crt_multibyte_type_00faea40 + 1],0x8
            INC EAX
            CMP EAX,0xff
            JC loc_006d611e
            PUSH EBX
            CALL crt_multibyte_locale_006d61c8
            POP ECX
            MOV [crt_multibyte_lcid_00faeb44],EAX
            MOV dword ptr [crt_multibyte_active_00fae92c],ESI
            JMP loc_006d6148
        loc_006d6141:
            AND dword ptr [crt_multibyte_active_00fae92c],0x0
        loc_006d6148:
            XOR EAX,EAX
            MOV EDI,offset crt_multibyte_fullwidth_00fae920
            STOSD
            STOSD
            STOSD
            JMP loc_006d6162
        loc_006d6154:
            CMP dword ptr [crt_multibyte_default_00f9f550],0x0
            JZ loc_006d616c
        loc_006d615d:
            CALL crt_reset_multibyte_006d61fb
        loc_006d6162:
            CALL crt_build_multibyte_case_006d6224
            JMP loc_006d5ff8
        loc_006d616c:
            OR ESI,-0x1
        loc_006d616f:
            PUSH 0x19
            CALL crt_unlock_006d0297
            POP ECX
            MOV EAX,ESI
            POP EDI
            POP ESI
            POP EBX
            LEAVE
            RET
    }
}

}

