#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001d501, complete original body.
__declspec(naked) void* __cdecl rts_profile_create_small_region_1001d501() {
    __asm {
        MOV EAX,[rts_profile_small_heap_count_1005923c]
        MOV ECX,dword ptr [rts_profile_small_heap_capacity_10059228]
        PUSH ESI
        PUSH EDI
        XOR EDI,EDI
        CMP EAX,ECX
        JNZ L1001d544
        LEA EAX,[ECX + ECX*0x4 + 0x50]
        SHL EAX,0x2
        PUSH EAX
        PUSH dword ptr [rts_profile_small_heap_entries_10059240]
        PUSH EDI
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapReAlloc]
        CMP EAX,EDI
        JZ L1001d594
        ADD dword ptr [rts_profile_small_heap_capacity_10059228],0x10
        MOV [rts_profile_small_heap_entries_10059240],EAX
        MOV EAX,[rts_profile_small_heap_count_1005923c]
    L1001d544:
        MOV ECX,dword ptr [rts_profile_small_heap_entries_10059240]
        PUSH 0x41c4
        PUSH 0x8
        LEA EAX,[EAX + EAX*0x4]
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        LEA ESI,[ECX + EAX*0x4]
        CALL dword ptr [HeapAlloc]
        CMP EAX,EDI
        MOV dword ptr [ESI + 0x10],EAX
        JZ L1001d594
        PUSH 0x4
        PUSH 0x2000
        PUSH 0x100000
        PUSH EDI
        CALL dword ptr [VirtualAlloc]
        CMP EAX,EDI
        MOV dword ptr [ESI + 0xc],EAX
        JNZ L1001d598
        PUSH dword ptr [ESI + 0x10]
        PUSH EDI
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapFree]
    L1001d594:
        XOR EAX,EAX
        JMP L1001d5af
    L1001d598:
        OR dword ptr [ESI + 0x8],0xffffffff
        MOV dword ptr [ESI],EDI
        MOV dword ptr [ESI + 0x4],EDI
        INC dword ptr [rts_profile_small_heap_count_1005923c]
        MOV EAX,dword ptr [ESI + 0x10]
        OR dword ptr [EAX],0xffffffff
        MOV EAX,ESI
    L1001d5af:
        POP EDI
        POP ESI
        RET
    }
}

}
