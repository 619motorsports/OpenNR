#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001e078, complete original body.
__declspec(naked) void __cdecl rts_profile_old_heap_free_1001e078(void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        MOV ECX,dword ptr [ESP + 0x8]
        SUB ECX,dword ptr [EAX + 0x10]
        SAR ECX,0xc
        LEA EAX,[EAX + ECX*0x8 + 0x18]
        MOV ECX,dword ptr [ESP + 0xc]
        MOVZX EDX,byte ptr [ECX]
        ADD dword ptr [EAX],EDX
        AND byte ptr [ECX],0x0
        CMP dword ptr [EAX],0xf0
        MOV dword ptr [EAX + 0x4],0xf1
        JNZ L1001e0bc
        INC dword ptr [rts_profile_old_empty_pages_10058d4c]
        CMP dword ptr [rts_profile_old_empty_pages_10058d4c],0x20
        JNZ L1001e0bc
        PUSH 0x10
        CALL rts_profile_collect_old_pages_1001df5f
        POP ECX
    L1001e0bc:
        RET
    }
}

}
