#include "rts_native_heap_resize.h"

namespace nr::physics {

// rts.dll 0x100190d0, 238 bytes. Keep the native SEH frame and both register-restoring unwind entries.
__declspec(naked) std::uint32_t __cdecl rts_heap_size_100190d0(void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -0x1
        PUSH offset rts_size_scopes_10025580
        PUSH offset rts_profile_seh_handler_1001e730
        MOV EAX,FS:[0x0]
        PUSH EAX
        MOV dword ptr FS:[0x0],ESP
        SUB ESP,0x1c
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,[rts_profile_heap_mode_1005924c]
        CMP EAX,0x3
        JNZ L10019143
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        AND dword ptr [EBP + -0x4],0x0
        MOV ESI,dword ptr [EBP + 0x8]
        PUSH ESI
        CALL rts_profile_small_heap_find_1001cea4
        POP ECX
        MOV dword ptr [EBP + -0x1c],EAX
        TEST EAX,EAX
        JZ L10019125
        MOV ESI,dword ptr [ESI + -0x4]
        SUB ESI,0x9
        MOV dword ptr [EBP + -0x20],ESI
        JMP L10019128
    L10019125:
        MOV ESI,dword ptr [EBP + -0x20]
    L10019128:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L1001913a
        CMP dword ptr [EBP + -0x1c],0x0
        JMP L1001918c
        MOV ESI,dword ptr [EBP + -0x20]
    L1001913a:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        RET
    L10019143:
        CMP EAX,0x2
        JNZ L1001918e
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        MOV dword ptr [EBP + -0x4],0x1
        LEA EAX,[EBP + -0x24]
        PUSH EAX
        LEA EAX,[EBP + -0x2c]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        CALL rts_profile_old_heap_find_1001e021
        ADD ESP,0xc
        MOV dword ptr [EBP + -0x28],EAX
        TEST EAX,EAX
        JZ L1001917c
        MOVZX ESI,byte ptr [EAX]
        SHL ESI,0x4
        MOV dword ptr [EBP + -0x20],ESI
        JMP L1001917f
    L1001917c:
        MOV ESI,dword ptr [EBP + -0x20]
    L1001917f:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L100191b5
        CMP dword ptr [EBP + -0x28],0x0
    L1001918c:
        JNZ L100191a1
    L1001918e:
        PUSH dword ptr [EBP + 0x8]
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapSize]
        MOV ESI,EAX
    L100191a1:
        MOV EAX,ESI
        MOV ECX,dword ptr [EBP + -0x10]
        MOV dword ptr FS:[0x0],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
        MOV ESI,dword ptr [EBP + -0x20]
    L100191b5:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        RET
    }
}

}
