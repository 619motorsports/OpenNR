#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001d1f8, complete original body.
__declspec(naked) void* __cdecl rts_profile_small_heap_allocate_1001d1f8(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x14
        MOV EAX,[rts_profile_small_heap_count_1005923c]
        MOV EDX,dword ptr [rts_profile_small_heap_entries_10059240]
        PUSH EBX
        PUSH ESI
        LEA EAX,[EAX + EAX*0x4]
        PUSH EDI
        LEA EDI,[EDX + EAX*0x4]
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + -0x4],EDI
        LEA ECX,[EAX + 0x17]
        AND ECX,0xfffffff0
        MOV dword ptr [EBP + -0x10],ECX
        SAR ECX,0x4
        DEC ECX
        CMP ECX,0x20
        JGE L1001d238
        OR ESI,0xffffffff
        SHR ESI,CL
        OR dword ptr [EBP + -0x8],0xffffffff
        MOV dword ptr [EBP + -0xc],ESI
        JMP L1001d248
    L1001d238:
        ADD ECX,-0x20
        OR EAX,0xffffffff
        XOR ESI,ESI
        SHR EAX,CL
        MOV dword ptr [EBP + -0xc],ESI
        MOV dword ptr [EBP + -0x8],EAX
    L1001d248:
        MOV EAX,[rts_profile_small_heap_cursor_10059230]
        MOV EBX,EAX
        CMP EBX,EDI
        MOV dword ptr [EBP + 0x8],EBX
        JNC L1001d26f
    L1001d256:
        MOV ECX,dword ptr [EBX + 0x4]
        MOV EDI,dword ptr [EBX]
        AND ECX,dword ptr [EBP + -0x8]
        AND EDI,ESI
        OR ECX,EDI
        JNZ L1001d26f
        ADD EBX,0x14
        CMP EBX,dword ptr [EBP + -0x4]
        MOV dword ptr [EBP + 0x8],EBX
        JC L1001d256
    L1001d26f:
        CMP EBX,dword ptr [EBP + -0x4]
        JNZ L1001d2ed
        MOV EBX,EDX
    L1001d276:
        CMP EBX,EAX
        MOV dword ptr [EBP + 0x8],EBX
        JNC L1001d292
        MOV ECX,dword ptr [EBX + 0x4]
        MOV EDI,dword ptr [EBX]
        AND ECX,dword ptr [EBP + -0x8]
        AND EDI,ESI
        OR ECX,EDI
        JNZ L1001d290
        ADD EBX,0x14
        JMP L1001d276
    L1001d290:
        CMP EBX,EAX
    L1001d292:
        JNZ L1001d2ed
    L1001d294:
        CMP EBX,dword ptr [EBP + -0x4]
        JNC L1001d2aa
        CMP dword ptr [EBX + 0x8],0x0
        JNZ L1001d2a7
        ADD EBX,0x14
        MOV dword ptr [EBP + 0x8],EBX
        JMP L1001d294
    L1001d2a7:
        CMP EBX,dword ptr [EBP + -0x4]
    L1001d2aa:
        JNZ L1001d2d2
        MOV EBX,EDX
    L1001d2ae:
        CMP EBX,EAX
        MOV dword ptr [EBP + 0x8],EBX
        JNC L1001d2c2
        CMP dword ptr [EBX + 0x8],0x0
        JNZ L1001d2c0
        ADD EBX,0x14
        JMP L1001d2ae
    L1001d2c0:
        CMP EBX,EAX
    L1001d2c2:
        JNZ L1001d2d2
        CALL rts_profile_create_small_region_1001d501
        MOV EBX,EAX
        TEST EBX,EBX
        MOV dword ptr [EBP + 0x8],EBX
        JZ L1001d2e6
    L1001d2d2:
        PUSH EBX
        CALL rts_profile_commit_small_group_1001d5b2
        POP ECX
        MOV ECX,dword ptr [EBX + 0x10]
        MOV dword ptr [ECX],EAX
        MOV EAX,dword ptr [EBX + 0x10]
        CMP dword ptr [EAX],-0x1
        JNZ L1001d2ed
    L1001d2e6:
        XOR EAX,EAX
        JMP L1001d4fc
    L1001d2ed:
        MOV dword ptr [rts_profile_small_heap_cursor_10059230],EBX
        MOV EAX,dword ptr [EBX + 0x10]
        MOV EDX,dword ptr [EAX]
        CMP EDX,-0x1
        MOV dword ptr [EBP + -0x4],EDX
        JZ L1001d314
        MOV ECX,dword ptr [EAX + EDX*0x4 + 0xc4]
        MOV EDI,dword ptr [EAX + EDX*0x4 + 0x44]
        AND ECX,dword ptr [EBP + -0x8]
        AND EDI,ESI
        OR ECX,EDI
        JNZ L1001d34b
    L1001d314:
        MOV EDX,dword ptr [EAX + 0xc4]
        MOV ESI,dword ptr [EAX + 0x44]
        AND EDX,dword ptr [EBP + -0x8]
        AND ESI,dword ptr [EBP + -0xc]
        AND dword ptr [EBP + -0x4],0x0
        LEA ECX,[EAX + 0x44]
        OR EDX,ESI
        MOV ESI,dword ptr [EBP + -0xc]
        JNZ L1001d348
    L1001d331:
        MOV EDX,dword ptr [ECX + 0x84]
        INC dword ptr [EBP + -0x4]
        AND EDX,dword ptr [EBP + -0x8]
        ADD ECX,0x4
        MOV EDI,ESI
        AND EDI,dword ptr [ECX]
        OR EDX,EDI
        JZ L1001d331
    L1001d348:
        MOV EDX,dword ptr [EBP + -0x4]
    L1001d34b:
        MOV ECX,EDX
        XOR EDI,EDI
        IMUL ECX,ECX,0x204
        LEA ECX,[ECX + EAX*0x1 + 0x144]
        MOV dword ptr [EBP + -0xc],ECX
        MOV ECX,dword ptr [EAX + EDX*0x4 + 0x44]
        AND ECX,ESI
        JNZ L1001d374
        MOV ECX,dword ptr [EAX + EDX*0x4 + 0xc4]
        PUSH 0x20
        AND ECX,dword ptr [EBP + -0x8]
        POP EDI
    L1001d374:
        TEST ECX,ECX
        JL L1001d37d
        SHL ECX,0x1
        INC EDI
        JMP L1001d374
    L1001d37d:
        MOV ECX,dword ptr [EBP + -0xc]
        MOV EDX,dword ptr [ECX + EDI*0x8 + 0x4]
        MOV ECX,dword ptr [EDX]
        SUB ECX,dword ptr [EBP + -0x10]
        MOV ESI,ECX
        MOV dword ptr [EBP + -0x8],ECX
        SAR ESI,0x4
        DEC ESI
        CMP ESI,0x3f
        JLE L1001d39a
        PUSH 0x3f
        POP ESI
    L1001d39a:
        CMP ESI,EDI
        JZ L1001d4af
        MOV ECX,dword ptr [EDX + 0x4]
        CMP ECX,dword ptr [EDX + 0x8]
        JNZ L1001d40b
        CMP EDI,0x20
        JGE L1001d3da
        MOV EBX,0x80000000
        MOV ECX,EDI
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + -0x4]
        LEA EDI,[EAX + EDI*0x1 + 0x4]
        NOT EBX
        MOV dword ptr [EBP + -0x14],EBX
        AND EBX,dword ptr [EAX + ECX*0x4 + 0x44]
        MOV dword ptr [EAX + ECX*0x4 + 0x44],EBX
        DEC byte ptr [EDI]
        JNZ L1001d408
        MOV EBX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EBP + -0x14]
        AND dword ptr [EBX],ECX
        JMP L1001d40b
    L1001d3da:
        LEA ECX,[EDI + -0x20]
        MOV EBX,0x80000000
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + -0x4]
        LEA EDI,[EAX + EDI*0x1 + 0x4]
        LEA ECX,[EAX + ECX*0x4 + 0xc4]
        NOT EBX
        AND dword ptr [ECX],EBX
        DEC byte ptr [EDI]
        MOV dword ptr [EBP + -0x14],EBX
        JNZ L1001d408
        MOV EBX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EBP + -0x14]
        AND dword ptr [EBX + 0x4],ECX
        JMP L1001d40b
    L1001d408:
        MOV EBX,dword ptr [EBP + 0x8]
    L1001d40b:
        MOV ECX,dword ptr [EDX + 0x8]
        MOV EDI,dword ptr [EDX + 0x4]
        CMP dword ptr [EBP + -0x8],0x0
        MOV dword ptr [ECX + 0x4],EDI
        MOV ECX,dword ptr [EDX + 0x4]
        MOV EDI,dword ptr [EDX + 0x8]
        MOV dword ptr [ECX + 0x8],EDI
        JZ L1001d4bb
        MOV ECX,dword ptr [EBP + -0xc]
        MOV EDI,dword ptr [ECX + ESI*0x8 + 0x4]
        LEA ECX,[ECX + ESI*0x8]
        MOV dword ptr [EDX + 0x4],EDI
        MOV dword ptr [EDX + 0x8],ECX
        MOV dword ptr [ECX + 0x4],EDX
        MOV ECX,dword ptr [EDX + 0x4]
        MOV dword ptr [ECX + 0x8],EDX
        MOV ECX,dword ptr [EDX + 0x4]
        CMP ECX,dword ptr [EDX + 0x8]
        JNZ L1001d4ac
        MOV CL,byte ptr [ESI + EAX*0x1 + 0x4]
        CMP ESI,0x20
        MOV byte ptr [EBP + 0xb],CL
        JGE L1001d47d
        INC CL
        CMP byte ptr [EBP + 0xb],0x0
        MOV byte ptr [ESI + EAX*0x1 + 0x4],CL
        JNZ L1001d46b
        MOV EDI,0x80000000
        MOV ECX,ESI
        SHR EDI,CL
        OR dword ptr [EBX],EDI
    L1001d46b:
        MOV EDI,0x80000000
        MOV ECX,ESI
        SHR EDI,CL
        MOV ECX,dword ptr [EBP + -0x4]
        OR dword ptr [EAX + ECX*0x4 + 0x44],EDI
        JMP L1001d4ac
    L1001d47d:
        INC CL
        CMP byte ptr [EBP + 0xb],0x0
        MOV byte ptr [ESI + EAX*0x1 + 0x4],CL
        JNZ L1001d496
        LEA ECX,[ESI + -0x20]
        MOV EDI,0x80000000
        SHR EDI,CL
        OR dword ptr [EBX + 0x4],EDI
    L1001d496:
        MOV ECX,dword ptr [EBP + -0x4]
        LEA EDI,[EAX + ECX*0x4 + 0xc4]
        LEA ECX,[ESI + -0x20]
        MOV ESI,0x80000000
        SHR ESI,CL
        OR dword ptr [EDI],ESI
    L1001d4ac:
        MOV ECX,dword ptr [EBP + -0x8]
    L1001d4af:
        TEST ECX,ECX
        JZ L1001d4be
        MOV dword ptr [EDX],ECX
        MOV dword ptr [ECX + EDX*0x1 + -0x4],ECX
        JMP L1001d4be
    L1001d4bb:
        MOV ECX,dword ptr [EBP + -0x8]
    L1001d4be:
        MOV ESI,dword ptr [EBP + -0x10]
        ADD EDX,ECX
        LEA ECX,[ESI + 0x1]
        MOV dword ptr [EDX],ECX
        MOV dword ptr [EDX + ESI*0x1 + -0x4],ECX
        MOV ESI,dword ptr [EBP + -0xc]
        MOV ECX,dword ptr [ESI]
        TEST ECX,ECX
        LEA EDI,[ECX + 0x1]
        MOV dword ptr [ESI],EDI
        JNZ L1001d4f4
        CMP EBX,dword ptr [rts_profile_small_heap_unused_10059238]
        JNZ L1001d4f4
        MOV ECX,dword ptr [EBP + -0x4]
        CMP ECX,dword ptr [rts_profile_small_heap_group_1005922c]
        JNZ L1001d4f4
        AND dword ptr [rts_profile_small_heap_unused_10059238],0x0
    L1001d4f4:
        MOV ECX,dword ptr [EBP + -0x4]
        MOV dword ptr [EAX],ECX
        LEA EAX,[EDX + 0x4]
    L1001d4fc:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
