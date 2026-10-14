#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_float_adjust_006cbd11(const double*) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x4]
            FLD double ptr [EAX]
            FCOMP double ptr [crt_x87_zero_006ffab8]
            FNSTSW AX
            SAHF
            JC loc_006cbd26
            PUSH 0x1
            POP EAX
            RET
        loc_006cbd26:
            XOR EAX,EAX
            RET
    }
}

}

