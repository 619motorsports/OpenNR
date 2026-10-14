#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_mantissa_is_zero_006d6c47(const std::uint32_t*) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x4]
            XOR ECX,ECX
        loc_006d6c4d:
            CMP dword ptr [EAX],0x0
            JNZ loc_006d6c5f
            INC ECX
            ADD EAX,0x4
            CMP ECX,0x3
            JL loc_006d6c4d
            PUSH 0x1
            POP EAX
            RET
        loc_006d6c5f:
            XOR EAX,EAX
            RET
    }
}

}

