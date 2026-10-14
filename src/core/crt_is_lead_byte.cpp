#include "crt_arguments.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_is_lead_byte_006d753e(std::uint32_t) {
    __asm {
            PUSH 0x4
            PUSH 0x0
            PUSH dword ptr [ESP + 0xc]
            CALL crt_classify_byte_006d7587
            ADD ESP,0xc
            RET
    }
}

}

