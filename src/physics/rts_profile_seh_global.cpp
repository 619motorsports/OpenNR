#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x1001e638, complete original span.
__declspec(naked) void __cdecl rts_profile_seh_global_unwind_1001e638(void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH EBX
        PUSH ESI
        PUSH EDI
        PUSH EBP
        PUSH 0x0
        PUSH 0x0
        PUSH offset L1001e650
        PUSH dword ptr [EBP + 0x8]
        CALL rts_profile_seh_rtl_unwind_10024df8
    L1001e650:
        POP EBP
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}
