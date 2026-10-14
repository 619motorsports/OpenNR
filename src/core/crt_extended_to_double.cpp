#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_extended_to_double_006d6e5b(const void*, double*) {
    __asm {
            PUSH offset crt_double_format_00760440
            PUSH dword ptr [ESP + 0xc]
            PUSH dword ptr [ESP + 0xc]
            CALL crt_convert_extended_006d6cef
            ADD ESP,0xc
            RET
    }
}

}

