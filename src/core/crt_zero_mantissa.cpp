#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_zero_mantissa_006d6c3b(std::uint32_t*) {
    __asm {
            PUSH EDI
            MOV EDI,dword ptr [ESP + 0x8]
            XOR EAX,EAX
            STOSD
            STOSD
            STOSD
            POP EDI
            RET
    }
}

}

