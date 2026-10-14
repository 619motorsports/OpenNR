#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_float_general_006cbf86(const double*, char*, std::int32_t, std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0x28
            PUSH EBX
            PUSH ESI
            LEA EAX,[EBP + -0x28]
            PUSH EDI
            PUSH EAX
            LEA EAX,[EBP + -0x10]
            PUSH EAX
            MOV EAX,dword ptr [EBP + 0x8]
            PUSH ECX
            PUSH ECX
            FLD double ptr [EAX]
            FSTP double ptr [ESP]
            CALL crt_float_digits_006d7000
            MOV EAX,dword ptr [EBP + -0xc]
            MOV EBX,dword ptr [EBP + 0x10]
            LEA ESI,[EAX + -0x1]
            XOR EAX,EAX
            CMP dword ptr [EBP + -0x10],0x2d
            SETZ AL
            ADD EAX,dword ptr [EBP + 0xc]
            MOV EDI,EAX
            LEA EAX,[EBP + -0x10]
            PUSH EAX
            PUSH EBX
            PUSH EDI
            CALL crt_round_float_digits_006d6f89
            MOV EAX,dword ptr [EBP + -0xc]
            ADD ESP,0x1c
            DEC EAX
            CMP ESI,EAX
            SETL CL
            CMP EAX,-0x4
            JL loc_006cbfff
            CMP EAX,EBX
            JGE loc_006cbfff
            TEST CL,CL
            JZ loc_006cbfeb
        loc_006cbfe1:
            MOV AL,byte ptr [EDI]
            INC EDI
            TEST AL,AL
            JNZ loc_006cbfe1
            AND byte ptr [EDI + -0x2],AL
        loc_006cbfeb:
            LEA EAX,[EBP + -0x10]
            PUSH 0x1
            PUSH EAX
            PUSH EBX
            PUSH dword ptr [EBP + 0xc]
            CALL crt_write_float_fixed_006cbedf
            ADD ESP,0x10
            JMP loc_006cc014
        loc_006cbfff:
            LEA EAX,[EBP + -0x10]
            PUSH 0x1
            PUSH EAX
            PUSH dword ptr [EBP + 0x14]
            PUSH EBX
            PUSH dword ptr [EBP + 0xc]
            CALL crt_write_float_exponent_006cbdc8
            ADD ESP,0x14
        loc_006cc014:
            POP EDI
            POP ESI
            POP EBX
            LEAVE
            RET
    }
}

}

