#include "rts_profile_locale.h"

namespace nr::physics {

// rts.dll 0x1001a7ec, complete original body.
__declspec(naked) void __cdecl rts_profile_lock_1001a7ec(std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH ESI
        CMP dword ptr [EAX*0x4 + rts_profile_lock_table_1002cae0],0x0
        LEA ESI,[EAX*0x4 + rts_profile_lock_table_1002cae0]
        JNZ L1001a842
        PUSH EDI
        PUSH 0x18
        CALL rts_profile_crt_malloc_100191be
        MOV EDI,EAX
        POP ECX
        TEST EDI,EDI
        JNZ L1001a81b
        PUSH 0x11
        CALL rts_profile_crt_fatal_10017da5
        POP ECX
    L1001a81b:
        PUSH 0x11
        CALL rts_profile_lock_1001a7ec
        CMP dword ptr [ESI],0x0
        POP ECX
        PUSH EDI
        JNZ L1001a833
        CALL dword ptr [InitializeCriticalSection]
        MOV dword ptr [ESI],EDI
        JMP L1001a839
    L1001a833:
        CALL rts_profile_crt_free_1001a9b6
        POP ECX
    L1001a839:
        PUSH 0x11
        CALL rts_profile_unlock_1001a84d
        POP ECX
        POP EDI
    L1001a842:
        PUSH dword ptr [ESI]
        CALL dword ptr [EnterCriticalSection]
        POP ESI
        POP EBP
        RET
    }
}

}

