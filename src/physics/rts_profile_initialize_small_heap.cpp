#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x1001ce5c, complete original body.
__declspec(naked) std::int32_t __cdecl rts_profile_initialize_small_heap_1001ce5c(std::uint32_t) {
    __asm {
        PUSH 0x140
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapAlloc]
        TEST EAX,EAX
        MOV [rts_profile_small_heap_entries_10059240],EAX
        JNZ L1001ce79
        RET
    L1001ce79:
        MOV ECX,dword ptr [ESP + 0x4]
        AND dword ptr [rts_profile_small_heap_unused_10059238],0x0
        AND dword ptr [rts_profile_small_heap_count_1005923c],0x0
        PUSH 0x1
        MOV [rts_profile_small_heap_cursor_10059230],EAX
        MOV dword ptr [rts_profile_small_heap_threshold_10059244],ECX
        MOV dword ptr [rts_profile_small_heap_capacity_10059228],0x10
        POP EAX
        RET
    }
}

}
