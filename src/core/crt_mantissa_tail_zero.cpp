#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_mantissa_tail_zero_006d6af5(const std::uint32_t*, std::int32_t) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x8]
            PUSH ESI
            PUSH 0x20
            CDQ
            POP ECX
            IDIV ECX
            PUSH 0x1f
            MOV ESI,EAX
            MOV EAX,dword ptr [ESP + 0x10]
            CDQ
            IDIV ECX
            POP ECX
            MOV EAX,dword ptr [ESP + 0x8]
            SUB ECX,EDX
            OR EDX,0xffffffff
            SHL EDX,CL
            NOT EDX
            TEST dword ptr [EAX + ESI*0x4],EDX
            JNZ loc_006d6b3a
            INC ESI
            CMP ESI,0x3
            JGE loc_006d6b35
            LEA EAX,[EAX + ESI*0x4]
        loc_006d6b27:
            CMP dword ptr [EAX],0x0
            JNZ loc_006d6b3a
            INC ESI
            ADD EAX,0x4
            CMP ESI,0x3
            JL loc_006d6b27
        loc_006d6b35:
            PUSH 0x1
            POP EAX
            POP ESI
            RET
        loc_006d6b3a:
            XOR EAX,EAX
            POP ESI
            RET
    }
}

}

