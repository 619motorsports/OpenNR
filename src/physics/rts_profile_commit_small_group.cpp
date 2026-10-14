#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001d5b2, complete original body.
__declspec(naked) std::int32_t __cdecl rts_profile_commit_small_group_1001d5b2(void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        MOV ECX,dword ptr [EBP + 0x8]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV ESI,dword ptr [ECX + 0x10]
        MOV EAX,dword ptr [ECX + 0x8]
        XOR EBX,EBX
    L1001d5c4:
        TEST EAX,EAX
        JL L1001d5cd
        SHL EAX,0x1
        INC EBX
        JMP L1001d5c4
    L1001d5cd:
        MOV EAX,EBX
        PUSH 0x3f
        IMUL EAX,EAX,0x204
        POP EDX
        LEA EAX,[EAX + ESI*0x1 + 0x144]
        MOV dword ptr [EBP + -0x4],EAX
    L1001d5e2:
        MOV dword ptr [EAX + 0x8],EAX
        MOV dword ptr [EAX + 0x4],EAX
        ADD EAX,0x8
        DEC EDX
        JNZ L1001d5e2
        MOV EDI,EBX
        PUSH 0x4
        SHL EDI,0xf
        ADD EDI,dword ptr [ECX + 0xc]
        PUSH 0x1000
        PUSH 0x8000
        PUSH EDI
        CALL dword ptr [VirtualAlloc]
        TEST EAX,EAX
        JNZ L1001d615
        OR EAX,0xffffffff
        JMP L1001d6a8
    L1001d615:
        LEA EDX,[EDI + 0x7000]
        CMP EDI,EDX
        JA L1001d65b
        LEA EAX,[EDI + 0x10]
    L1001d622:
        OR dword ptr [EAX + -0x8],0xffffffff
        OR dword ptr [EAX + 0xfec],0xffffffff
        LEA ECX,[EAX + 0xffc]
        MOV dword ptr [EAX + -0x4],0xff0
        MOV dword ptr [EAX],ECX
        LEA ECX,[EAX + 0xffffeffc]
        MOV dword ptr [EAX + 0x4],ECX
        MOV dword ptr [EAX + 0xfe8],0xff0
        ADD EAX,0x1000
        LEA ECX,[EAX + -0x10]
        CMP ECX,EDX
        JBE L1001d622
    L1001d65b:
        MOV EAX,dword ptr [EBP + -0x4]
        LEA ECX,[EDI + 0xc]
        ADD EAX,0x1f8
        PUSH 0x1
        POP EDI
        MOV dword ptr [EAX + 0x4],ECX
        MOV dword ptr [ECX + 0x8],EAX
        LEA ECX,[EDX + 0xc]
        MOV dword ptr [EAX + 0x8],ECX
        MOV dword ptr [ECX + 0x4],EAX
        AND dword ptr [ESI + EBX*0x4 + 0x44],0x0
        MOV dword ptr [ESI + EBX*0x4 + 0xc4],EDI
        MOV AL,byte ptr [ESI + 0x43]
        MOV CL,AL
        INC CL
        TEST AL,AL
        MOV EAX,dword ptr [EBP + 0x8]
        MOV byte ptr [ESI + 0x43],CL
        JNZ L1001d698
        OR dword ptr [EAX + 0x4],EDI
    L1001d698:
        MOV EDX,0x80000000
        MOV ECX,EBX
        SHR EDX,CL
        NOT EDX
        AND dword ptr [EAX + 0x8],EDX
        MOV EAX,EBX
    L1001d6a8:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
