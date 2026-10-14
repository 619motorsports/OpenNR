#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_round_float_digits_006d6f89(char*, std::int32_t, void*) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            MOV EDX,dword ptr [EBP + 0x10]
            PUSH EBX
            MOV EBX,dword ptr [EBP + 0xc]
            PUSH ESI
            MOV ESI,dword ptr [EBP + 0x8]
            MOV ECX,dword ptr [EDX + 0xc]
            PUSH EDI
            LEA EDI,[ESI + 0x1]
            MOV byte ptr [ESI],0x30
            TEST EBX,EBX
            MOV EAX,EDI
            JLE loc_006d6fc6
            MOV dword ptr [EBP + 0x8],EBX
            XOR EBX,EBX
        loc_006d6fac:
            MOV DL,byte ptr [ECX]
            TEST DL,DL
            JZ loc_006d6fb8
            MOVSX EDX,DL
            INC ECX
            JMP loc_006d6fbb
        loc_006d6fb8:
            PUSH 0x30
            POP EDX
        loc_006d6fbb:
            MOV byte ptr [EAX],DL
            INC EAX
            DEC dword ptr [EBP + 0x8]
            JNZ loc_006d6fac
            MOV EDX,dword ptr [EBP + 0x10]
        loc_006d6fc6:
            AND byte ptr [EAX],0x0
            TEST EBX,EBX
            JL loc_006d6fdf
            CMP byte ptr [ECX],0x35
            JL loc_006d6fdf
        loc_006d6fd2:
            DEC EAX
            CMP byte ptr [EAX],0x39
            JNZ loc_006d6fdd
            MOV byte ptr [EAX],0x30
            JMP loc_006d6fd2
        loc_006d6fdd:
            INC byte ptr [EAX]
        loc_006d6fdf:
            CMP byte ptr [ESI],0x31
            JNZ loc_006d6fe9
            INC dword ptr [EDX + 0x4]
            JMP loc_006d6ffb
        loc_006d6fe9:
            PUSH EDI
            CALL crt_strlen_006cbb00
            INC EAX
            PUSH EAX
            PUSH EDI
            PUSH ESI
            CALL crt_move_006c5390
            ADD ESP,0x10
        loc_006d6ffb:
            POP EDI
            POP ESI
            POP EBX
            POP EBP
            RET
    }
}

}

