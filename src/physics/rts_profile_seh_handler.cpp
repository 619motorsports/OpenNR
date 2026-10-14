#include "rts_profile_heap.h"

namespace nr::physics {

// rts.dll 0x1001e730, complete original span.
__declspec(naked) std::int32_t __cdecl rts_profile_seh_handler_1001e730(EXCEPTION_RECORD*, void*, CONTEXT*, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x8
        PUSH EBX
        PUSH ESI
        PUSH EDI
        PUSH EBP
        CLD
        MOV EBX,dword ptr [EBP + 0xc]
        MOV EAX,dword ptr [EBP + 0x8]
        TEST dword ptr [EAX + 0x4],0x6
        JNZ L1001e7d0
        MOV dword ptr [EBP + -0x8],EAX
        MOV EAX,dword ptr [EBP + 0x10]
        MOV dword ptr [EBP + -0x4],EAX
        LEA EAX,[EBP + -0x8]
        MOV dword ptr [EBX + -0x4],EAX
        MOV ESI,dword ptr [EBX + 0xc]
        MOV EDI,dword ptr [EBX + 0x8]
    L1001e763:
        CMP ESI,-0x1
        JZ L1001e7c9
        LEA ECX,[ESI + ESI*0x2]
        CMP dword ptr [EDI + ECX*0x4 + 0x4],0x0
        JZ L1001e7b7
        PUSH ESI
        PUSH EBP
        LEA EBP,[EBX + 0x10]
        CALL dword ptr [EDI + ECX*0x4 + 0x4]
        POP EBP
        POP ESI
        MOV EBX,dword ptr [EBP + 0xc]
        OR EAX,EAX
        JZ L1001e7b7
        JS L1001e7c2
        MOV EDI,dword ptr [EBX + 0x8]
        PUSH EBX
        CALL rts_profile_seh_global_unwind_1001e638
        ADD ESP,0x4
        LEA EBP,[EBX + 0x10]
        PUSH ESI
        PUSH EBX
        CALL rts_profile_seh_local_unwind_1001e67a
        ADD ESP,0x8
        LEA ECX,[ESI + ESI*0x2]
        PUSH 0x1
        MOV EAX,dword ptr [EDI + ECX*0x4 + 0x8]
        CALL rts_profile_seh_notify_1001e70e
        MOV EAX,dword ptr [EDI + ECX*0x4]
        MOV dword ptr [EBX + 0xc],EAX
        CALL dword ptr [EDI + ECX*0x4 + 0x8]
    L1001e7b7:
        MOV EDI,dword ptr [EBX + 0x8]
        LEA ECX,[ESI + ESI*0x2]
        MOV ESI,dword ptr [EDI + ECX*0x4]
        JMP L1001e763
    L1001e7c2:
        MOV EAX,0x0
        JMP L1001e7e5
    L1001e7c9:
        MOV EAX,0x1
        JMP L1001e7e5
    L1001e7d0:
        PUSH EBP
        LEA EBP,[EBX + 0x10]
        PUSH -0x1
        PUSH EBX
        CALL rts_profile_seh_local_unwind_1001e67a
        ADD ESP,0x8
        POP EBP
        MOV EAX,0x1
    L1001e7e5:
        POP EBP
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}
