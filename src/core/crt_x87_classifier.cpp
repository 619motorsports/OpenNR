#include "crt_x87.h"

namespace nr2003::core {

// NR2003.exe 0x006CFF08, complete original body.
__declspec(naked) std::uint32_t __cdecl crt_x87_classify_006cff08(double) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x8]
        AND EAX,0x7ff00000
        CMP EAX,0x7ff00000
        JZ math_006cff19
        RET
    math_006cff19:
        MOV EAX,dword ptr [ESP + 0x8]
        RET
    }
}

}

