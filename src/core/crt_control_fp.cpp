#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_control_fp_006d6964(std::uint32_t, std::uint32_t) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x8]
            AND EAX,0xfff7ffff
            PUSH EAX
            PUSH dword ptr [ESP + 0x8]
            CALL crt_control_x87_006d692f
            POP ECX
            POP ECX
            RET
    }
}

}

