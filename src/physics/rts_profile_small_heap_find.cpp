#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001cea4, complete original body.
__declspec(naked) void* __cdecl rts_profile_small_heap_find_1001cea4(void*) {
    __asm {
        MOV EAX,[rts_profile_small_heap_count_1005923c]
        LEA ECX,[EAX + EAX*0x4]
        MOV EAX,[rts_profile_small_heap_entries_10059240]
        LEA ECX,[EAX + ECX*0x4]
    L1001ceb4:
        CMP EAX,ECX
        JNC L1001cecc
        MOV EDX,dword ptr [ESP + 0x4]
        SUB EDX,dword ptr [EAX + 0xc]
        CMP EDX,0x100000
        JC L1001cece
        ADD EAX,0x14
        JMP L1001ceb4
    L1001cecc:
        XOR EAX,EAX
    L1001cece:
        RET
    }
}

}
