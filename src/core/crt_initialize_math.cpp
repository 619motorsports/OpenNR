#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_initialize_math_006c4e62() {
    __asm {
            CALL crt_install_float_entries_006c4e7a
            CALL crt_processor_fdiv_flag_006cbc40
            MOV [crt_fdiv_flag_00f9f1d0],EAX
            CALL crt_initialize_precision_006cbbf0
            FNCLEX
            RET
    }
}

}

