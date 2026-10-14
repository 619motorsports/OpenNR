#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x100191fc, complete original span.
__declspec(naked) void* __cdecl rts_profile_allocate_heap_100191fc(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -0x1
        PUSH offset rts_profile_allocate_scopes_10025598
        PUSH offset rts_profile_seh_handler_1001e730
        MOV EAX,dword ptr FS:[0x0]
        PUSH EAX
        MOV dword ptr FS:[0x0],ESP
        SUB ESP,0xc
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,[rts_profile_heap_mode_1005924c]
        CMP EAX,0x3
        JNZ L1001926c
        MOV ESI,dword ptr [EBP + 0x8]
        CMP ESI,dword ptr [rts_profile_small_heap_threshold_10059244]
        JA L100192cb
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        AND dword ptr [EBP + -0x4],0x0
        PUSH ESI
        CALL rts_profile_small_heap_allocate_1001d1f8
        POP ECX
        MOV dword ptr [EBP + -0x1c],EAX
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L10019263
        MOV EAX,dword ptr [EBP + -0x1c]
        TEST EAX,EAX
        JZ L100192cb
        JMP L100192e9
    L10019263:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        RET
    L1001926c:
        CMP EAX,0x2
        JNZ L100192cb
        MOV EAX,dword ptr [EBP + 0x8]
        TEST EAX,EAX
        JZ L10019280
        LEA ESI,[EAX + 0xf]
        AND ESI,0xfffffff0
        JMP L10019283
    L10019280:
        PUSH 0x10
        POP ESI
    L10019283:
        MOV dword ptr [EBP + 0x8],ESI
        CMP ESI,dword ptr [rts_profile_old_heap_threshold_1002ef44]
        JA L100192bc
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        MOV dword ptr [EBP + -0x4],0x1
        MOV EAX,ESI
        SHR EAX,0x4
        PUSH EAX
        CALL rts_profile_old_heap_allocate_1001e0bd
        POP ECX
        MOV dword ptr [EBP + -0x1c],EAX
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L100192c2
        MOV EAX,dword ptr [EBP + -0x1c]
        TEST EAX,EAX
        JNZ L100192e9
    L100192bc:
        PUSH ESI
        JMP L100192db
        // The second scope entry starts before the direct cleanup call target.
        MOV ESI,dword ptr [EBP + 0x8]
    L100192c2:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        RET
    L100192cb:
        MOV EAX,dword ptr [EBP + 0x8]
        TEST EAX,EAX
        JNZ L100192d5
        PUSH 0x1
        POP EAX
    L100192d5:
        ADD EAX,0xf
        AND AL,0xf0
        PUSH EAX
    L100192db:
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapAlloc]
    L100192e9:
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
