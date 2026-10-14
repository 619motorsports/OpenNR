#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x1001c732, complete original body.
__declspec(naked) std::int32_t __cdecl rts_profile_initialize_heap_1001c732(std::int32_t) {
    __asm {
        XOR EAX,EAX
        PUSH 0x0
        CMP dword ptr [ESP + 0x8],EAX
        PUSH 0x1000
        SETZ AL
        PUSH EAX
        CALL dword ptr [HeapCreate]
        TEST EAX,EAX
        MOV [rts_profile_heap_handle_10059248],EAX
        JZ L1001c788
        CALL rts_profile_select_heap_1001c5ea
        CMP EAX,0x3
        MOV [rts_profile_heap_mode_1005924c],EAX
        JNZ L1001c76e
        PUSH 0x3f8
        CALL rts_profile_initialize_small_heap_1001ce5c
        POP ECX
        JMP L1001c778
    L1001c76e:
        CMP EAX,0x2
        JNZ L1001c78b
        CALL rts_profile_initialize_old_region_1001ddc5
    L1001c778:
        TEST EAX,EAX
        JNZ L1001c78b
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapDestroy]
    L1001c788:
        XOR EAX,EAX
        RET
    L1001c78b:
        PUSH 0x1
        POP EAX
        RET
    }
}

}
