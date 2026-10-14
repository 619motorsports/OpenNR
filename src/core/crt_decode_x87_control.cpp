#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_decode_x87_control_006d69a5(std::uint32_t) {
    __asm {
            PUSH EBX
            MOV EBX,dword ptr [ESP + 0x8]
            XOR EAX,EAX
            PUSH EBP
            TEST BL,0x1
            PUSH EDI
            JZ loc_006d69b6
            PUSH 0x10
            POP EAX
        loc_006d69b6:
            TEST BL,0x4
            JZ loc_006d69bd
            OR AL,0x8
        loc_006d69bd:
            TEST BL,0x8
            JZ loc_006d69c4
            OR AL,0x4
        loc_006d69c4:
            TEST BL,0x10
            JZ loc_006d69cb
            OR AL,0x2
        loc_006d69cb:
            TEST BL,0x20
            JZ loc_006d69d2
            OR AL,0x1
        loc_006d69d2:
            TEST BL,0x2
            JZ loc_006d69dc
            OR EAX,0x80000
        loc_006d69dc:
            MOVZX ECX,BX
            PUSH ESI
            MOV EDX,ECX
            MOV ESI,0xc00
            MOV EDI,0x300
            AND EDX,ESI
            MOV EBP,0x200
            JZ loc_006d6a14
            CMP EDX,0x400
            JZ loc_006d6a11
            CMP EDX,0x800
            JZ loc_006d6a0d
            CMP EDX,ESI
            JNZ loc_006d6a14
            OR EAX,EDI
            JMP loc_006d6a14
        loc_006d6a0d:
            OR EAX,EBP
            JMP loc_006d6a14
        loc_006d6a11:
            OR AH,0x1
        loc_006d6a14:
            AND ECX,EDI
            POP ESI
            JZ loc_006d6a24
            CMP ECX,EBP
            JNZ loc_006d6a29
            OR EAX,0x10000
            JMP loc_006d6a29
        loc_006d6a24:
            OR EAX,0x20000
        loc_006d6a29:
            POP EDI
            POP EBP
            TEST BH,0x10
            POP EBX
            JZ loc_006d6a36
            OR EAX,0x40000
        loc_006d6a36:
            RET
    }
}

}

