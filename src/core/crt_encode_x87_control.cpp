#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_encode_x87_control_006d6a37(std::uint32_t) {
    __asm {
            PUSH EBX
            MOV EBX,dword ptr [ESP + 0x8]
            XOR EAX,EAX
            PUSH ESI
            TEST BL,0x10
            JZ loc_006d6a47
            PUSH 0x1
            POP EAX
        loc_006d6a47:
            TEST BL,0x8
            JZ loc_006d6a4e
            OR AL,0x4
        loc_006d6a4e:
            TEST BL,0x4
            JZ loc_006d6a55
            OR AL,0x8
        loc_006d6a55:
            TEST BL,0x2
            JZ loc_006d6a5c
            OR AL,0x10
        loc_006d6a5c:
            TEST BL,0x1
            JZ loc_006d6a63
            OR AL,0x20
        loc_006d6a63:
            TEST EBX,0x80000
            JZ loc_006d6a6d
            OR AL,0x2
        loc_006d6a6d:
            MOV ECX,EBX
            MOV EDX,0x300
            AND ECX,EDX
            MOV ESI,0x200
            JZ loc_006d6a9a
            CMP ECX,0x100
            JZ loc_006d6a97
            CMP ECX,ESI
            JZ loc_006d6a92
            CMP ECX,EDX
            JNZ loc_006d6a9a
            OR AH,0xc
            JMP loc_006d6a9a
        loc_006d6a92:
            OR AH,0x8
            JMP loc_006d6a9a
        loc_006d6a97:
            OR AH,0x4
        loc_006d6a9a:
            MOV ECX,EBX
            AND ECX,0x30000
            JZ loc_006d6ab0
            CMP ECX,0x10000
            JNZ loc_006d6ab2
            OR EAX,ESI
            JMP loc_006d6ab2
        loc_006d6ab0:
            OR EAX,EDX
        loc_006d6ab2:
            POP ESI
            TEST EBX,0x40000
            POP EBX
            JZ loc_006d6abf
            OR AH,0x10
        loc_006d6abf:
            RET
    }
}

}

