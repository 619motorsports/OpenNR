#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001df5f, complete original body.
__declspec(naked) void __cdecl rts_profile_collect_old_pages_1001df5f(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [rts_profile_old_region_1002cf20 + 0x4]
        PUSH EDI
    L1001df6c:
        CMP dword ptr [ESI + 0x10],-0x1
        JZ L1001e00a
        AND dword ptr [EBP + -0x4],0x0
        LEA EDI,[ESI + 0x2010]
        MOV EBX,0x3ff000
    L1001df85:
        CMP dword ptr [EDI],0xf0
        JNZ L1001dfc6
        MOV EAX,EBX
        PUSH 0x4000
        ADD EAX,dword ptr [ESI + 0x10]
        PUSH 0x1000
        PUSH EAX
        CALL dword ptr [VirtualFree]
        TEST EAX,EAX
        JZ L1001dfc6
        OR dword ptr [EDI],0xffffffff
        DEC dword ptr [rts_profile_old_empty_pages_10058d4c]
        MOV EAX,dword ptr [ESI + 0xc]
        TEST EAX,EAX
        JZ L1001dfbb
        CMP EAX,EDI
        JBE L1001dfbe
    L1001dfbb:
        MOV dword ptr [ESI + 0xc],EDI
    L1001dfbe:
        INC dword ptr [EBP + -0x4]
        DEC dword ptr [EBP + 0x8]
        JZ L1001dfd3
    L1001dfc6:
        SUB EBX,0x1000
        SUB EDI,0x8
        TEST EBX,EBX
        JGE L1001df85
    L1001dfd3:
        CMP dword ptr [EBP + -0x4],0x0
        MOV ECX,ESI
        MOV ESI,dword ptr [ESI + 0x4]
        JZ L1001e00a
        CMP dword ptr [ECX + 0x18],-0x1
        JNZ L1001e00a
        PUSH 0x1
        LEA EAX,[ECX + 0x20]
        POP EDX
    L1001dfea:
        CMP dword ptr [EAX],-0x1
        JNZ L1001dffb
        INC EDX
        ADD EAX,0x8
        CMP EDX,0x400
        JL L1001dfea
    L1001dffb:
        CMP EDX,0x400
        JNZ L1001e00a
        PUSH ECX
        CALL rts_profile_release_old_region_1001df09
        POP ECX
    L1001e00a:
        CMP ESI,dword ptr [rts_profile_old_region_1002cf20 + 0x4]
        JZ L1001e01c
        CMP dword ptr [EBP + 0x8],0x0
        JG L1001df6c
    L1001e01c:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
