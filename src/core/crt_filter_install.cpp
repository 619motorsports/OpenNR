#include "crt_c_initializers.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_install_exception_filter_006d3b56() {
    __asm {
            PUSH offset crt_unhandled_filter_006d3b10
            CALL dword ptr [SetUnhandledExceptionFilter]
            MOV [crt_previous_exception_filter_00f9f4e4],EAX
            RET
    }
}

}
