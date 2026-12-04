#include "track_initialization.h"
#include "core/crt_x87.h"

namespace nr::physics {

// NR2003.exe 0x006C6EA0, complete original body.
__declspec(naked) void __cdecl track_x87_006c6ea0() {
    __asm {
        SUB ESP,0x8
        FST qword ptr [ESP]
        CALL nr2003::core::crt_x87_classify_006cff08
        CALL nr2003::core::crt_x87_sqrt_006c6ebd
        ADD ESP,0x8
        RET
    }
}

// NR2003.exe 0x006C6DF0, complete original body.
__declspec(naked) void __cdecl track_x87_006c6df0() {
    __asm {
        SUB ESP,0x8
        FST qword ptr [ESP]
        CALL nr2003::core::crt_x87_classify_006cff08
        CALL nr2003::core::crt_x87_cos_006c6e0d
        ADD ESP,0x8
        RET
    }
}

// NR2003.exe 0x006C6D40, complete original body.
__declspec(naked) void __cdecl track_x87_006c6d40() {
    __asm {
        SUB ESP,0x8
        FST qword ptr [ESP]
        CALL nr2003::core::crt_x87_classify_006cff08
        CALL nr2003::core::crt_x87_sin_006c6d5d
        ADD ESP,0x8
        RET
    }
}

}

