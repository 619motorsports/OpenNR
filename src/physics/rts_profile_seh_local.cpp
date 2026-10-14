#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x1001e67a, complete original span.
__declspec(naked) void __cdecl rts_profile_seh_local_unwind_1001e67a(void*, std::int32_t) {
    __asm {
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [ESP + 0x10]
        PUSH EAX
        PUSH -0x2
        PUSH offset rts_profile_seh_guard_1001e658
        PUSH dword ptr FS:[0x0]
        MOV dword ptr FS:[0x0],ESP
    L1001e697:
        MOV EAX,dword ptr [ESP + 0x20]
        MOV EBX,dword ptr [EAX + 0x8]
        MOV ESI,dword ptr [EAX + 0xc]
        CMP ESI,-0x1
        JZ L1001e6d4
        CMP ESI,dword ptr [ESP + 0x24]
        JZ L1001e6d4
        LEA ESI,[ESI + ESI*0x2]
        MOV ECX,dword ptr [EBX + ESI*0x4]
        MOV dword ptr [ESP + 0x8],ECX
        MOV dword ptr [EAX + 0xc],ECX
        CMP dword ptr [EBX + ESI*0x4 + 0x4],0x0
        JNZ L1001e6d2
        PUSH 0x101
        MOV EAX,dword ptr [EBX + ESI*0x4 + 0x8]
        CALL rts_profile_seh_notify_1001e70e
        CALL dword ptr [EBX + ESI*0x4 + 0x8]
    L1001e6d2:
        JMP L1001e697
    L1001e6d4:
        POP dword ptr FS:[0x0]
        ADD ESP,0xc
        POP EDI
        POP ESI
        POP EBX
        RET
    }
}

}
