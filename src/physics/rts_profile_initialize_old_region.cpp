#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x1001ddc5, complete original body.
__declspec(naked) void* __cdecl rts_profile_initialize_old_region_1001ddc5() {
    __asm {
        CMP dword ptr [rts_profile_old_region_1002cf20 + 0x10],-0x1
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        JNZ L1001ddd9
        MOV ESI,offset rts_profile_old_region_1002cf20
        JMP L1001ddf6
    L1001ddd9:
        PUSH 0x2020
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapAlloc]
        MOV ESI,EAX
        TEST ESI,ESI
        JZ L1001df02
    L1001ddf6:
        MOV EBP,dword ptr [VirtualAlloc]
        PUSH 0x4
        PUSH 0x2000
        PUSH 0x400000
        PUSH 0x0
        CALL EBP
        MOV EDI,EAX
        TEST EDI,EDI
        JZ L1001deeb
        PUSH 0x4
        MOV EBX,0x10000
        PUSH 0x1000
        PUSH EBX
        PUSH EDI
        CALL EBP
        TEST EAX,EAX
        JZ L1001dedd
        MOV EAX,offset rts_profile_old_region_1002cf20
        CMP ESI,EAX
        JNZ L1001de55
        CMP dword ptr [rts_profile_old_region_1002cf20],0x0
        JNZ L1001de45
        MOV [rts_profile_old_region_1002cf20],EAX
    L1001de45:
        CMP dword ptr [rts_profile_old_region_1002cf20 + 0x4],0x0
        JNZ L1001de6a
        MOV [rts_profile_old_region_1002cf20 + 0x4],EAX
        JMP L1001de6a
    L1001de55:
        MOV dword ptr [ESI],EAX
        MOV EAX,[rts_profile_old_region_1002cf20 + 0x4]
        MOV dword ptr [ESI + 0x4],EAX
        MOV dword ptr [rts_profile_old_region_1002cf20 + 0x4],ESI
        MOV EAX,dword ptr [ESI + 0x4]
        MOV dword ptr [EAX],ESI
    L1001de6a:
        LEA EAX,[EDI + 0x400000]
        LEA ECX,[ESI + 0x98]
        MOV dword ptr [ESI + 0x14],EAX
        LEA EAX,[ESI + 0x18]
        MOV dword ptr [ESI + 0xc],ECX
        MOV dword ptr [ESI + 0x10],EDI
        MOV dword ptr [ESI + 0x8],EAX
        XOR EBP,EBP
        MOV ECX,0xf1
    L1001de8c:
        XOR EDX,EDX
        CMP EBP,0x10
        SETGE DL
        DEC EDX
        AND EDX,ECX
        DEC EDX
        INC EBP
        MOV dword ptr [EAX],EDX
        MOV dword ptr [EAX + 0x4],ECX
        ADD EAX,0x8
        CMP EBP,0x400
        JL L1001de8c
        PUSH EBX
        PUSH 0x0
        PUSH EDI
        CALL rts_profile_fill_bytes_1001e930
        ADD ESP,0xc
    L1001deb5:
        MOV EAX,dword ptr [ESI + 0x10]
        ADD EAX,EBX
        CMP EDI,EAX
        JNC L1001ded9
        OR byte ptr [EDI + 0xf8],0xff
        LEA EAX,[EDI + 0x8]
        MOV dword ptr [EDI],EAX
        MOV dword ptr [EDI + 0x4],0xf0
        ADD EDI,0x1000
        JMP L1001deb5
    L1001ded9:
        MOV EAX,ESI
        JMP L1001df04
    L1001dedd:
        PUSH 0x8000
        PUSH 0x0
        PUSH EDI
        CALL dword ptr [VirtualFree]
    L1001deeb:
        CMP ESI,offset rts_profile_old_region_1002cf20
        JZ L1001df02
        PUSH ESI
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapFree]
    L1001df02:
        XOR EAX,EAX
    L1001df04:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        RET
    }
}

}
