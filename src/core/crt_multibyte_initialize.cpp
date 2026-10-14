#include "crt_environment.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_initialize_multibyte_006d63b9() {
    __asm {
            CMP dword ptr [crt_multibyte_initialized_00fafca8],0x0
            JNZ loc_006d63d4
            PUSH -0x3
            CALL crt_set_multibyte_codepage_006d5fd1
            POP ECX
            MOV dword ptr [crt_multibyte_initialized_00fafca8],0x1
        loc_006d63d4:
            RET
    }
}

}
