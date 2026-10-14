#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_add_mantissa_word_006d8546(std::uint32_t, std::uint32_t, std::uint32_t*) {
    __asm {
            MOV EDX,dword ptr [ESP + 0x4]
            PUSH ESI
            MOV ESI,dword ptr [ESP + 0xc]
            XOR EAX,EAX
            LEA ECX,[EDX + ESI*0x1]
            CMP ECX,EDX
            JC loc_006d855c
            CMP ECX,ESI
            JNC loc_006d855f
        loc_006d855c:
            PUSH 0x1
            POP EAX
        loc_006d855f:
            MOV EDX,dword ptr [ESP + 0x10]
            POP ESI
            MOV dword ptr [EDX],ECX
            RET
    }
}

}

