#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001df09, complete original body.
__declspec(naked) void __cdecl rts_profile_release_old_region_1001df09(void*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        PUSH 0x8000
        PUSH 0x0
        PUSH dword ptr [ESI + 0x10]
        CALL dword ptr [VirtualFree]
        CMP dword ptr [rts_profile_old_current_1002ef40],ESI
        JNZ L1001df2e
        MOV EAX,dword ptr [ESI + 0x4]
        MOV [rts_profile_old_current_1002ef40],EAX
    L1001df2e:
        CMP ESI,offset rts_profile_old_region_1002cf20
        JZ L1001df56
        MOV EAX,dword ptr [ESI + 0x4]
        MOV ECX,dword ptr [ESI]
        PUSH ESI
        PUSH 0x0
        MOV dword ptr [EAX],ECX
        MOV EAX,dword ptr [ESI]
        MOV ECX,dword ptr [ESI + 0x4]
        MOV dword ptr [EAX + 0x4],ECX
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapFree]
        POP ESI
        RET
    L1001df56:
        OR dword ptr [rts_profile_old_region_1002cf20 + 0x10],0xffffffff
        POP ESI
        RET
    }
}

}
