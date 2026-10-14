#include "crt_math_startup.h"
#include "crt_error_text.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_float_unavailable_006d7112() {
    __asm {
        PUSH 0x2
        CALL crt_message_exit_006c6708
        POP ECX
        RET
    }
}

}
