#include "crt_process_startup.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_fatal_exit_006c672d(std::int32_t) {
    __asm {
            CMP dword ptr [crt_error_mode_00f9f1f8],0x1
            JNZ loc_006c673b
            CALL crt_error_banner_006d102a
        loc_006c673b:
            PUSH dword ptr [ESP + 0x4]
            CALL crt_error_write_006d1063
            POP ECX
            PUSH 0xff
            CALL dword ptr [ExitProcess]
            ret
    }
}

}
