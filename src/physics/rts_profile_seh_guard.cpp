#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x1001e658, complete original span.
__declspec(naked) std::int32_t __cdecl rts_profile_seh_guard_1001e658(EXCEPTION_RECORD*, void*, CONTEXT*, void**) {
    __asm {
        MOV ECX,dword ptr [ESP + 0x4]
        TEST dword ptr [ECX + 0x4],0x6
        MOV EAX,0x1
        JZ L1001e679
        MOV EAX,dword ptr [ESP + 0x8]
        MOV EDX,dword ptr [ESP + 0x10]
        MOV dword ptr [EDX],EAX
        MOV EAX,0x3
    L1001e679:
        RET
    }
}

}
