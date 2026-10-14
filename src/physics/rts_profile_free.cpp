#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x1001a9b6, complete original span.
__declspec(naked) void __cdecl rts_profile_crt_free_1001a9b6(void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -0x1
        PUSH offset rts_profile_free_scopes_10025600
        PUSH offset rts_profile_seh_handler_1001e730
        MOV EAX,dword ptr FS:[0x0]
        PUSH EAX
        MOV dword ptr FS:[0x0],ESP
        SUB ESP,0x18
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV ESI,dword ptr [EBP + 0x8]
        TEST ESI,ESI
        JZ L1001aa90
        MOV EAX,[rts_profile_heap_mode_1005924c]
        CMP EAX,0x3
        JNZ L1001aa29
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        AND dword ptr [EBP + -0x4],0x0
        PUSH ESI
        CALL rts_profile_small_heap_find_1001cea4
        POP ECX
        MOV dword ptr [EBP + -0x1c],EAX
        TEST EAX,EAX
        JZ L1001aa11
        PUSH ESI
        PUSH EAX
        CALL rts_profile_small_heap_free_1001cecf
        POP ECX
        POP ECX
    L1001aa11:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L1001aa20
        CMP dword ptr [EBP + -0x1c],0x0
        JMP L1001aa71
    L1001aa20:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        RET
    L1001aa29:
        CMP EAX,0x2
        JNZ L1001aa81
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        MOV dword ptr [EBP + -0x4],0x1
        LEA EAX,[EBP + -0x20]
        PUSH EAX
        LEA EAX,[EBP + -0x28]
        PUSH EAX
        PUSH ESI
        CALL rts_profile_old_heap_find_1001e021
        ADD ESP,0xc
        MOV dword ptr [EBP + -0x24],EAX
        TEST EAX,EAX
        JZ L1001aa64
        PUSH EAX
        PUSH dword ptr [EBP + -0x20]
        PUSH dword ptr [EBP + -0x28]
        CALL rts_profile_old_heap_free_1001e078
        ADD ESP,0xc
    L1001aa64:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L1001aa78
        CMP dword ptr [EBP + -0x24],0x0
    L1001aa71:
        JNZ L1001aa90
        PUSH dword ptr [EBP + 0x8]
        JMP L1001aa82
    L1001aa78:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        RET
    L1001aa81:
        PUSH ESI
    L1001aa82:
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapFree]
    L1001aa90:
        MOV ECX,dword ptr [EBP + -0x10]
        MOV dword ptr FS:[0x0],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
