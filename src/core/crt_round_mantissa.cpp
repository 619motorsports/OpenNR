#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_round_mantissa_006d6b94(std::uint32_t*, std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH ECX
            PUSH ECX
            MOV EAX,dword ptr [EBP + 0xc]
            PUSH EBX
            PUSH ESI
            PUSH EDI
            LEA EDI,[EAX + -0x1]
            PUSH 0x20
            POP ECX
            AND dword ptr [EBP + -0x4],0x0
            LEA EBX,[EDI + 0x1]
            PUSH 0x20
            MOV EAX,EBX
            POP ESI
            CDQ
            IDIV ECX
            PUSH 0x1f
            MOV ECX,EAX
            MOV EAX,EBX
            CDQ
            IDIV ESI
            MOV EAX,dword ptr [EBP + 0x8]
            POP ESI
            PUSH 0x1
            MOV dword ptr [EBP + -0x8],ECX
            LEA EAX,[EAX + ECX*0x4]
            MOV dword ptr [EBP + 0xc],EAX
            SUB ESI,EDX
            POP EDX
            MOV ECX,ESI
            SHL EDX,CL
            TEST dword ptr [EAX],EDX
            JZ loc_006d6bf8
            INC EBX
            PUSH EBX
            PUSH dword ptr [EBP + 0x8]
            CALL crt_mantissa_tail_zero_006d6af5
            POP ECX
            TEST EAX,EAX
            POP ECX
            JNZ loc_006d6bf5
            PUSH EDI
            PUSH dword ptr [EBP + 0x8]
            CALL crt_increment_mantissa_006d6b3e
            POP ECX
            MOV dword ptr [EBP + -0x4],EAX
            POP ECX
        loc_006d6bf5:
            MOV EAX,dword ptr [EBP + 0xc]
        loc_006d6bf8:
            OR EDX,0xffffffff
            MOV ECX,ESI
            SHL EDX,CL
            PUSH 0x3
            POP ECX
            AND dword ptr [EAX],EDX
            MOV EAX,dword ptr [EBP + -0x8]
            INC EAX
            CMP EAX,ECX
            JGE loc_006d6c18
            MOV EDX,dword ptr [EBP + 0x8]
            SUB ECX,EAX
            LEA EDI,[EDX + EAX*0x4]
            XOR EAX,EAX
            REP STOSD
        loc_006d6c18:
            MOV EAX,dword ptr [EBP + -0x4]
            POP EDI
            POP ESI
            POP EBX
            LEAVE
            RET
    }
}

}

