#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001e0bd, complete original body.
__declspec(naked) void* __cdecl rts_profile_old_heap_allocate_1001e0bd(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        PUSH ECX
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [rts_profile_old_current_1002ef40]
        PUSH EDI
    L1001e0cb:
        MOV EDX,dword ptr [ESI + 0x10]
        CMP EDX,-0x1
        JZ L1001e176
        MOV EDI,dword ptr [ESI + 0x8]
        LEA ECX,[ESI + 0x2018]
        MOV EAX,EDI
        SUB EAX,ESI
        SUB EAX,0x18
        SAR EAX,0x3
        SHL EAX,0xc
        ADD EAX,EDX
        CMP EDI,ECX
        MOV dword ptr [EBP + -0x4],EAX
        JNC L1001e130
    L1001e0f6:
        MOV ECX,dword ptr [EDI]
        MOV EBX,dword ptr [EBP + 0x8]
        CMP ECX,EBX
        JL L1001e119
        CMP dword ptr [EDI + 0x4],EBX
        JBE L1001e119
        PUSH EBX
        PUSH ECX
        PUSH EAX
        CALL rts_profile_allocate_old_slot_1001e2c5
        ADD ESP,0xc
        TEST EAX,EAX
        JNZ L1001e188
        MOV EAX,dword ptr [EBP + -0x4]
        MOV dword ptr [EDI + 0x4],EBX
    L1001e119:
        ADD EDI,0x8
        LEA ECX,[ESI + 0x2018]
        ADD EAX,0x1000
        CMP EDI,ECX
        MOV dword ptr [EBP + -0x4],EAX
        JC L1001e0f6
        JMP L1001e133
    L1001e130:
        MOV EBX,dword ptr [EBP + 0x8]
    L1001e133:
        MOV EAX,dword ptr [ESI + 0x8]
        MOV ECX,dword ptr [ESI + 0x10]
        LEA EDI,[ESI + 0x18]
        MOV dword ptr [EBP + -0x8],EAX
        CMP EDI,EAX
        MOV dword ptr [EBP + -0x4],ECX
        JNC L1001e179
    L1001e146:
        MOV EAX,dword ptr [EDI]
        CMP EAX,EBX
        JL L1001e165
        CMP dword ptr [EDI + 0x4],EBX
        JBE L1001e165
        PUSH EBX
        PUSH EAX
        PUSH dword ptr [EBP + -0x4]
        CALL rts_profile_allocate_old_slot_1001e2c5
        ADD ESP,0xc
        TEST EAX,EAX
        JNZ L1001e188
        MOV dword ptr [EDI + 0x4],EBX
    L1001e165:
        ADD dword ptr [EBP + -0x4],0x1000
        ADD EDI,0x8
        CMP EDI,dword ptr [EBP + -0x8]
        JC L1001e146
        JMP L1001e179
    L1001e176:
        MOV EBX,dword ptr [EBP + 0x8]
    L1001e179:
        MOV ESI,dword ptr [ESI]
        CMP ESI,dword ptr [rts_profile_old_current_1002ef40]
        JZ L1001e198
        JMP L1001e0cb
    L1001e188:
        MOV dword ptr [rts_profile_old_current_1002ef40],ESI
        SUB dword ptr [EDI],EBX
        MOV dword ptr [ESI + 0x8],EDI
        JMP L1001e2c0
    L1001e198:
        MOV EAX,offset rts_profile_old_region_1002cf20
        MOV EDI,EAX
    L1001e19f:
        CMP dword ptr [EDI + 0x10],-0x1
        JZ L1001e1ab
        CMP dword ptr [EDI + 0xc],0x0
        JNZ L1001e1b7
    L1001e1ab:
        MOV EDI,dword ptr [EDI]
        CMP EDI,EAX
        JZ L1001e28c
        JMP L1001e19f
    L1001e1b7:
        MOV EBX,dword ptr [EDI + 0xc]
        AND dword ptr [EBP + -0x4],0x0
        MOV ESI,EBX
        MOV EAX,EBX
        SUB ESI,EDI
        SUB ESI,0x18
        SAR ESI,0x3
        SHL ESI,0xc
        ADD ESI,dword ptr [EDI + 0x10]
        CMP dword ptr [EBX],-0x1
        JNZ L1001e1e6
    L1001e1d5:
        CMP dword ptr [EBP + -0x4],0x10
        JGE L1001e1e6
        ADD EAX,0x8
        INC dword ptr [EBP + -0x4]
        CMP dword ptr [EAX],-0x1
        JZ L1001e1d5
    L1001e1e6:
        MOV EAX,dword ptr [EBP + -0x4]
        PUSH 0x4
        SHL EAX,0xc
        PUSH 0x1000
        PUSH EAX
        PUSH ESI
        MOV dword ptr [EBP + -0x8],EAX
        CALL dword ptr [VirtualAlloc]
        CMP EAX,ESI
        JNZ L1001e2be
        PUSH 0x0
        PUSH dword ptr [EBP + -0x8]
        PUSH ESI
        CALL rts_profile_fill_bytes_1001e930
        MOV EDX,dword ptr [EBP + -0x4]
        ADD ESP,0xc
        TEST EDX,EDX
        MOV ECX,EBX
        JLE L1001e24d
        LEA EAX,[ESI + 0x4]
        MOV dword ptr [EBP + -0x4],EDX
    L1001e223:
        OR byte ptr [EAX + 0xf4],0xff
        LEA EDX,[EAX + 0x4]
        MOV dword ptr [EAX + -0x4],EDX
        MOV EDX,0xf0
        MOV dword ptr [EAX],EDX
        MOV dword ptr [ECX],EDX
        MOV dword ptr [ECX + 0x4],0xf1
        ADD EAX,0x1000
        ADD ECX,0x8
        DEC dword ptr [EBP + -0x4]
        JNZ L1001e223
    L1001e24d:
        MOV dword ptr [rts_profile_old_current_1002ef40],EDI
        LEA EAX,[EDI + 0x2018]
    L1001e259:
        CMP ECX,EAX
        JNC L1001e269
        CMP dword ptr [ECX],-0x1
        JZ L1001e267
        ADD ECX,0x8
        JMP L1001e259
    L1001e267:
        CMP ECX,EAX
    L1001e269:
        SBB EAX,EAX
        AND EAX,ECX
        MOV dword ptr [EDI + 0xc],EAX
        MOV EAX,dword ptr [EBP + 0x8]
        MOV byte ptr [ESI + 0x8],AL
        MOV dword ptr [EDI + 0x8],EBX
        SUB dword ptr [EBX],EAX
        SUB dword ptr [ESI + 0x4],EAX
        LEA ECX,[ESI + EAX*0x1 + 0x8]
        LEA EAX,[ESI + 0x100]
        MOV dword ptr [ESI],ECX
        JMP L1001e2c0
    L1001e28c:
        CALL rts_profile_initialize_old_region_1001ddc5
        TEST EAX,EAX
        JZ L1001e2be
        MOV ECX,dword ptr [EAX + 0x10]
        MOV byte ptr [ECX + 0x8],BL
        LEA EDX,[ECX + EBX*0x1 + 0x8]
        MOV [rts_profile_old_current_1002ef40],EAX
        MOV dword ptr [ECX],EDX
        MOV EDX,0xf0
        SUB EDX,EBX
        MOV dword ptr [ECX + 0x4],EDX
        MOVZX EDX,BL
        SUB dword ptr [EAX + 0x18],EDX
        LEA EAX,[ECX + 0x100]
        JMP L1001e2c0
    L1001e2be:
        XOR EAX,EAX
    L1001e2c0:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
