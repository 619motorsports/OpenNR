#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_copy_mantissa_006d6c20(std::uint32_t*, const std::uint32_t*) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x8]
            MOV ECX,dword ptr [ESP + 0x4]
            PUSH ESI
            PUSH 0x3
            SUB ECX,EAX
            POP EDX
        loc_006d6c2e:
            MOV ESI,dword ptr [EAX]
            MOV dword ptr [ECX + EAX*0x1],ESI
            ADD EAX,0x4
            DEC EDX
            JNZ loc_006d6c2e
            POP ESI
            RET
    }
}

}

