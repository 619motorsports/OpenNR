#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x1001c78f, complete original body.
__declspec(naked) void __cdecl rts_profile_destroy_heap_1001c78f() {
    __asm {
        MOV EAX,[rts_profile_heap_mode_1005924c]
        PUSH ESI
        CMP EAX,0x3
        PUSH EDI
        JNZ L1001c801
        PUSH EBX
        XOR EBX,EBX
        CMP dword ptr [rts_profile_small_heap_count_1005923c],EBX
        PUSH EBP
        MOV EBP,dword ptr [HeapFree]
        JLE L1001c7ed
        MOV EAX,[rts_profile_small_heap_entries_10059240]
        MOV EDI,dword ptr [VirtualFree]
        LEA ESI,[EAX + 0xc]
    L1001c7bb:
        PUSH 0x4000
        PUSH 0x100000
        PUSH dword ptr [ESI]
        CALL EDI
        PUSH 0x8000
        PUSH 0x0
        PUSH dword ptr [ESI]
        CALL EDI
        PUSH dword ptr [ESI + 0x4]
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL EBP
        ADD ESI,0x14
        INC EBX
        CMP EBX,dword ptr [rts_profile_small_heap_count_1005923c]
        JL L1001c7bb
    L1001c7ed:
        PUSH dword ptr [rts_profile_small_heap_entries_10059240]
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL EBP
        POP EBP
        POP EBX
        JMP L1001c828
    L1001c801:
        CMP EAX,0x2
        JNZ L1001c828
        MOV EDI,offset rts_profile_old_region_1002cf20
        MOV ESI,EDI
    L1001c80d:
        MOV EAX,dword ptr [ESI + 0x10]
        TEST EAX,EAX
        JZ L1001c822
        PUSH 0x8000
        PUSH 0x0
        PUSH EAX
        CALL dword ptr [VirtualFree]
    L1001c822:
        MOV ESI,dword ptr [ESI]
        CMP ESI,EDI
        JNZ L1001c80d
    L1001c828:
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapDestroy]
        POP EDI
        POP ESI
        RET
    }
}

}
