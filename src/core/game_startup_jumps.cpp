#include "filter_startup.h"

namespace nr2003::core {

// Original five-byte entry jumps; these are not additional recovered bodies.
__declspec(naked) void __cdecl begin_004697f0() {
    __asm { jmp begin_00469800 }
}
__declspec(naked) void __cdecl end_004699b0() {
    __asm { jmp end_004699c0 }
}
__declspec(naked) void __cdecl end_004152e0() {
    __asm { jmp end_00538aa0 }
}

}
