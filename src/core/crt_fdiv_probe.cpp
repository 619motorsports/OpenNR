#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_fdiv_probe_006cbc02() {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0x18
            FLD double ptr [crt_fdiv_divisor_006ffda8]
            FSTP double ptr [EBP + -0x8]
            FLD double ptr [crt_fdiv_dividend_006ffda0]
            FSTP double ptr [EBP + -0x10]
            FLD double ptr [EBP + -0x10]
            FDIV double ptr [EBP + -0x8]
            FMUL double ptr [EBP + -0x8]
            FSUBR double ptr [EBP + -0x10]
            FSTP double ptr [EBP + -0x18]
            FLD double ptr [EBP + -0x18]
            FCOMP double ptr [crt_fdiv_limit_006ffa70]
            FNSTSW AX
            SAHF
            JBE loc_006cbc3c
            PUSH 0x1
            POP EAX
            LEAVE
            RET
        loc_006cbc3c:
            XOR EAX,EAX
            LEAVE
            RET
    }
}

}

