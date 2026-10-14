#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_convert_extended_006d6cef(const void*, void*, const std::int32_t*) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0x18
            MOV EAX,dword ptr [EBP + 0x8]
            PUSH EBX
            PUSH ESI
            PUSH EDI
            MOVZX ECX,word ptr [EAX + 0xa]
            MOV EBX,ECX
            AND ECX,0x8000
            MOV dword ptr [EBP + 0x8],ECX
            MOV ECX,dword ptr [EAX + 0x6]
            MOV dword ptr [EBP + -0xc],ECX
            MOV ECX,dword ptr [EAX + 0x2]
            MOVZX EAX,word ptr [EAX]
            MOV EDI,dword ptr [EBP + 0x10]
            AND EBX,0x7fff
            SUB EBX,0x3fff
            MOV dword ptr [EBP + -0x8],ECX
            SHL EAX,0x10
            CMP EBX,0xffffc001
            MOV dword ptr [EBP + -0x4],EAX
            JNZ loc_006d6d5c
            LEA EAX,[EBP + -0xc]
            XOR ESI,ESI
            PUSH EAX
            CALL crt_mantissa_is_zero_006d6c47
            TEST EAX,EAX
            POP ECX
            JNZ loc_006d6e1b
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_zero_mantissa_006d6c3b
            POP ECX
        loc_006d6d54:
            PUSH 0x2
        loc_006d6d56:
            POP EAX
            JMP loc_006d6e1d
        loc_006d6d5c:
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            LEA EAX,[EBP + -0x18]
            PUSH EAX
            CALL crt_copy_mantissa_006d6c20
            PUSH dword ptr [EDI + 0x8]
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_round_mantissa_006d6b94
            ADD ESP,0x10
            TEST EAX,EAX
            JZ loc_006d6d7d
            INC EBX
        loc_006d6d7d:
            MOV EAX,dword ptr [EDI + 0x4]
            MOV ECX,EAX
            SUB ECX,dword ptr [EDI + 0x8]
            CMP EBX,ECX
            JGE loc_006d6d95
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_zero_mantissa_006d6c3b
            POP ECX
            JMP loc_006d6dd1
        loc_006d6d95:
            CMP EBX,EAX
            JG loc_006d6dd8
            SUB EAX,EBX
            MOV ESI,EAX
            LEA EAX,[EBP + -0x18]
            PUSH EAX
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_copy_mantissa_006d6c20
            LEA EAX,[EBP + -0xc]
            PUSH ESI
            PUSH EAX
            CALL crt_shift_mantissa_006d6c62
            PUSH dword ptr [EDI + 0x8]
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_round_mantissa_006d6b94
            MOV EAX,dword ptr [EDI + 0xc]
            INC EAX
            PUSH EAX
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_shift_mantissa_006d6c62
            ADD ESP,0x20
        loc_006d6dd1:
            XOR ESI,ESI
            JMP loc_006d6d54
        loc_006d6dd8:
            CMP EBX,dword ptr [EDI]
            JL loc_006d6e04
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_zero_mantissa_006d6c3b
            PUSH dword ptr [EDI + 0xc]
            OR byte ptr [EBP + -0x9],0x80
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_shift_mantissa_006d6c62
            MOV ESI,dword ptr [EDI + 0x14]
            ADD ESP,0xc
            ADD ESI,dword ptr [EDI]
            PUSH 0x1
            JMP loc_006d6d56
        loc_006d6e04:
            PUSH dword ptr [EDI + 0xc]
            MOV ESI,dword ptr [EDI + 0x14]
            AND byte ptr [EBP + -0x9],0x7f
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            ADD ESI,EBX
            CALL crt_shift_mantissa_006d6c62
            POP ECX
            POP ECX
        loc_006d6e1b:
            XOR EAX,EAX
        loc_006d6e1d:
            PUSH 0x1f
            POP ECX
            SUB ECX,dword ptr [EDI + 0xc]
            MOV EDI,dword ptr [EDI + 0x10]
            SHL ESI,CL
            MOV ECX,dword ptr [EBP + 0x8]
            NEG ECX
            SBB ECX,ECX
            AND ECX,0x80000000
            OR ESI,ECX
            OR ESI,dword ptr [EBP + -0xc]
            CMP EDI,0x40
            JNZ loc_006d6e4c
            MOV ECX,dword ptr [EBP + 0xc]
            MOV EDX,dword ptr [EBP + -0x8]
            MOV dword ptr [ECX + 0x4],ESI
            MOV dword ptr [ECX],EDX
            JMP loc_006d6e56
        loc_006d6e4c:
            CMP EDI,0x20
            JNZ loc_006d6e56
            MOV ECX,dword ptr [EBP + 0xc]
            MOV dword ptr [ECX],ESI
        loc_006d6e56:
            POP EDI
            POP ESI
            POP EBX
            LEAVE
            RET
    }
}

}

