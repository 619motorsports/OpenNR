#include "crt_environment.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_validate_filter_006d770c(void*) {
    __asm {
            PUSH ESI
            PUSH 0x1
            POP ESI
            PUSH dword ptr [ESP + 0x8]
            CALL dword ptr [IsBadCodePtr]
            TEST EAX,EAX
            JZ loc_006d7720
            XOR ESI,ESI
        loc_006d7720:
            MOV EAX,ESI
            POP ESI
            RET
    }
}

}
