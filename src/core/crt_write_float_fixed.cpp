#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_write_float_fixed_006cbedf(char*, std::int32_t, void*, std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH EBX
            PUSH ESI
            MOV ESI,dword ptr [EBP + 0x10]
            MOV EBX,dword ptr [EBP + 0x8]
            PUSH EDI
            MOV EAX,dword ptr [ESI + 0x4]
            DEC EAX
            CMP byte ptr [EBP + 0x14],0x0
            JZ loc_006cbf0f
            CMP EAX,dword ptr [EBP + 0xc]
            JNZ loc_006cbf0f
            XOR ECX,ECX
            CMP dword ptr [ESI],0x2d
            SETZ CL
            ADD ECX,EAX
            ADD ECX,EBX
            MOV EAX,ECX
            MOV byte ptr [EAX],0x30
            AND byte ptr [EAX + 0x1],0x0
        loc_006cbf0f:
            CMP dword ptr [ESI],0x2d
            MOV EDI,EBX
            JNZ loc_006cbf1c
            MOV byte ptr [EBX],0x2d
            LEA EDI,[EBX + 0x1]
        loc_006cbf1c:
            MOV EAX,dword ptr [ESI + 0x4]
            TEST EAX,EAX
            JG loc_006cbf33
            PUSH 0x1
            PUSH EDI
            CALL crt_shift_float_text_006cc06a
            POP ECX
            MOV byte ptr [EDI],0x30
            POP ECX
            INC EDI
            JMP loc_006cbf35
        loc_006cbf33:
            ADD EDI,EAX
        loc_006cbf35:
            CMP dword ptr [EBP + 0xc],0x0
            JLE loc_006cbf7f
            PUSH 0x1
            PUSH EDI
            CALL crt_shift_float_text_006cc06a
            MOV AL,[crt_decimal_point_0075d460]
            POP ECX
            MOV byte ptr [EDI],AL
            MOV ESI,dword ptr [ESI + 0x4]
            INC EDI
            POP ECX
            TEST ESI,ESI
            JGE loc_006cbf7f
            CMP byte ptr [EBP + 0x14],0x0
            JZ loc_006cbf5e
            NEG ESI
            JMP loc_006cbf65
        loc_006cbf5e:
            NEG ESI
            CMP dword ptr [EBP + 0xc],ESI
            JL loc_006cbf68
        loc_006cbf65:
            MOV dword ptr [EBP + 0xc],ESI
        loc_006cbf68:
            PUSH dword ptr [EBP + 0xc]
            PUSH EDI
            CALL crt_shift_float_text_006cc06a
            PUSH dword ptr [EBP + 0xc]
            PUSH 0x30
            PUSH EDI
            CALL crt_fill_006d5d40
            ADD ESP,0x14
        loc_006cbf7f:
            POP EDI
            MOV EAX,EBX
            POP ESI
            POP EBX
            POP EBP
            RET
    }
}

}

