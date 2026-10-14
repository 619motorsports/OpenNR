#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_initialize_precision_006cbbf0() {
    __asm {
            PUSH 0x30000
            PUSH 0x10000
            CALL crt_control_fp_006d6964
            POP ECX
            POP ECX
            RET
    }
}

}

