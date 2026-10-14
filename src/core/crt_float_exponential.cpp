#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) char* __cdecl crt_float_exponential_006cbd67(const double*, char*, std::int32_t, std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0x28
            LEA EAX,[EBP + -0x28]
            PUSH ESI
            PUSH EAX
            LEA EAX,[EBP + -0x10]
            PUSH EAX
            MOV EAX,dword ptr [EBP + 0x8]
            PUSH ECX
            PUSH ECX
            FLD double ptr [EAX]
            FSTP double ptr [ESP]
            CALL crt_float_digits_006d7000
            MOV ESI,dword ptr [EBP + 0x10]
            LEA EAX,[EBP + -0x10]
            PUSH EAX
            MOV EDX,dword ptr [EBP + 0xc]
            LEA EAX,[ESI + 0x1]
            PUSH EAX
            XOR EAX,EAX
            CMP dword ptr [EBP + -0x10],0x2d
            SETZ AL
            XOR ECX,ECX
            TEST ESI,ESI
            SETG CL
            ADD EDX,EAX
            ADD ECX,EDX
            PUSH ECX
            CALL crt_round_float_digits_006d6f89
            LEA EAX,[EBP + -0x10]
            PUSH 0x0
            PUSH EAX
            PUSH dword ptr [EBP + 0x14]
            PUSH ESI
            PUSH dword ptr [EBP + 0xc]
            CALL crt_write_float_exponent_006cbdc8
            MOV EAX,dword ptr [EBP + 0xc]
            ADD ESP,0x30
            POP ESI
            LEAVE
            RET
    }
}

}

