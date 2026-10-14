#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001e2c5, complete original body.
__declspec(naked) void* __cdecl rts_profile_allocate_old_slot_1001e2c5(void*, std::uint32_t, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        MOV ECX,dword ptr [EBP + 0x8]
        MOV EDX,dword ptr [EBP + 0x10]
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ECX + 0x4]
        PUSH EDI
        MOV EDI,dword ptr [ECX]
        LEA EBX,[ECX + 0xf8]
        CMP ESI,EDX
        MOV dword ptr [EBP + -0x4],EDI
        MOV EAX,EDI
        MOV dword ptr [EBP + 0x8],EBX
        JC L1001e30a
        LEA EAX,[EDI + EDX*0x1]
        MOV byte ptr [EDI],DL
        CMP EAX,EBX
        JNC L1001e2f9
        ADD dword ptr [ECX],EDX
        SUB dword ptr [ECX + 0x4],EDX
        JMP L1001e302
    L1001e2f9:
        AND dword ptr [ECX + 0x4],0x0
        LEA EAX,[ECX + 0x8]
        MOV dword ptr [ECX],EAX
    L1001e302:
        LEA EAX,[EDI + 0x8]
        JMP L1001e3d8
    L1001e30a:
        ADD ESI,EDI
        CMP byte ptr [ESI],0x0
        JZ L1001e313
        MOV EAX,ESI
    L1001e313:
        LEA ESI,[EAX + EDX*0x1]
        CMP ESI,EBX
        JNC L1001e35d
    L1001e31a:
        MOV BL,byte ptr [EAX]
        TEST BL,BL
        JNZ L1001e350
        PUSH 0x1
        LEA EBX,[EAX + 0x1]
        POP ESI
    L1001e326:
        CMP byte ptr [EBX],0x0
        JNZ L1001e32f
        INC EBX
        INC ESI
        JMP L1001e326
    L1001e32f:
        CMP ESI,EDX
        JNC L1001e381
        CMP EAX,dword ptr [EBP + -0x4]
        JNZ L1001e33d
        MOV dword ptr [ECX + 0x4],ESI
        JMP L1001e349
    L1001e33d:
        SUB dword ptr [EBP + 0xc],ESI
        CMP dword ptr [EBP + 0xc],EDX
        JC L1001e3e2
    L1001e349:
        MOV EDI,dword ptr [EBP + -0x4]
        MOV EAX,EBX
        JMP L1001e355
    L1001e350:
        MOVZX ESI,BL
        ADD EAX,ESI
    L1001e355:
        LEA ESI,[EAX + EDX*0x1]
        CMP ESI,dword ptr [EBP + 0x8]
        JC L1001e31a
    L1001e35d:
        LEA ESI,[ECX + 0x8]
    L1001e360:
        CMP ESI,EDI
        JNC L1001e3e2
        LEA EAX,[ESI + EDX*0x1]
        CMP EAX,dword ptr [EBP + 0x8]
        JNC L1001e3e2
        MOV AL,byte ptr [ESI]
        TEST AL,AL
        JNZ L1001e3b2
        PUSH 0x1
        LEA EBX,[ESI + 0x1]
        POP EAX
    L1001e378:
        CMP byte ptr [EBX],0x0
        JNZ L1001e3a2
        INC EBX
        INC EAX
        JMP L1001e378
    L1001e381:
        LEA EBX,[EAX + EDX*0x1]
        CMP EBX,dword ptr [EBP + 0x8]
        JNC L1001e392
        SUB ESI,EDX
        MOV dword ptr [ECX],EBX
        MOV dword ptr [ECX + 0x4],ESI
        JMP L1001e39b
    L1001e392:
        AND dword ptr [ECX + 0x4],0x0
        LEA ESI,[ECX + 0x8]
        MOV dword ptr [ECX],ESI
    L1001e39b:
        MOV byte ptr [EAX],DL
        ADD EAX,0x8
        JMP L1001e3d8
    L1001e3a2:
        CMP EAX,EDX
        JNC L1001e3b9
        SUB dword ptr [EBP + 0xc],EAX
        CMP dword ptr [EBP + 0xc],EDX
        JC L1001e3e2
        MOV ESI,EBX
        JMP L1001e360
    L1001e3b2:
        MOVZX EAX,AL
        ADD ESI,EAX
        JMP L1001e360
    L1001e3b9:
        LEA EBX,[ESI + EDX*0x1]
        CMP EBX,dword ptr [EBP + 0x8]
        JNC L1001e3ca
        SUB EAX,EDX
        MOV dword ptr [ECX],EBX
        MOV dword ptr [ECX + 0x4],EAX
        JMP L1001e3d3
    L1001e3ca:
        AND dword ptr [ECX + 0x4],0x0
        LEA EAX,[ECX + 0x8]
        MOV dword ptr [ECX],EAX
    L1001e3d3:
        MOV byte ptr [ESI],DL
        LEA EAX,[ESI + 0x8]
    L1001e3d8:
        IMUL ECX,ECX,0xf
        SHL EAX,0x4
        SUB EAX,ECX
        JMP L1001e3e4
    L1001e3e2:
        XOR EAX,EAX
    L1001e3e4:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
