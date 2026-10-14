#include "rts_profile_heap_backends.h"

namespace nr::physics {

// rts.dll 0x1001cecf, complete original body.
__declspec(naked) void __cdecl rts_profile_small_heap_free_1001cecf(void*, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x10
        MOV ECX,dword ptr [EBP + 0x8]
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EAX,dword ptr [ECX + 0x10]
        PUSH EDI
        MOV EDI,ESI
        ADD ESI,-0x4
        SUB EDI,dword ptr [ECX + 0xc]
        SHR EDI,0xf
        MOV ECX,EDI
        IMUL ECX,ECX,0x204
        LEA ECX,[ECX + EAX*0x1 + 0x144]
        MOV dword ptr [EBP + -0x10],ECX
        MOV ECX,dword ptr [ESI]
        DEC ECX
        TEST CL,0x1
        MOV dword ptr [EBP + -0x4],ECX
        JNZ L1001d1f3
        MOV EDX,dword ptr [ECX + ESI*0x1]
        LEA EBX,[ECX + ESI*0x1]
        MOV dword ptr [EBP + -0xc],EDX
        MOV EDX,dword ptr [ESI + -0x4]
        MOV dword ptr [EBP + -0x8],EDX
        MOV EDX,dword ptr [EBP + -0xc]
        TEST DL,0x1
        MOV dword ptr [EBP + 0xc],EBX
        JNZ L1001cfa5
        SAR EDX,0x4
        DEC EDX
        CMP EDX,0x3f
        JBE L1001cf33
        PUSH 0x3f
        POP EDX
    L1001cf33:
        MOV ECX,dword ptr [EBX + 0x4]
        CMP ECX,dword ptr [EBX + 0x8]
        JNZ L1001cf87
        CMP EDX,0x20
        JNC L1001cf5e
        MOV EBX,0x80000000
        MOV ECX,EDX
        SHR EBX,CL
        LEA ECX,[EDX + EAX*0x1 + 0x4]
        NOT EBX
        AND dword ptr [EAX + EDI*0x4 + 0x44],EBX
        DEC byte ptr [ECX]
        JNZ L1001cf7f
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX],EBX
        JMP L1001cf7f
    L1001cf5e:
        LEA ECX,[EDX + -0x20]
        MOV EBX,0x80000000
        SHR EBX,CL
        LEA ECX,[EDX + EAX*0x1 + 0x4]
        NOT EBX
        AND dword ptr [EAX + EDI*0x4 + 0xc4],EBX
        DEC byte ptr [ECX]
        JNZ L1001cf7f
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX + 0x4],EBX
    L1001cf7f:
        MOV ECX,dword ptr [EBP + -0x4]
        MOV EBX,dword ptr [EBP + 0xc]
        JMP L1001cf8a
    L1001cf87:
        MOV ECX,dword ptr [EBP + -0x4]
    L1001cf8a:
        MOV EDX,dword ptr [EBX + 0x8]
        MOV EBX,dword ptr [EBX + 0x4]
        ADD ECX,dword ptr [EBP + -0xc]
        MOV dword ptr [EDX + 0x4],EBX
        MOV EDX,dword ptr [EBP + 0xc]
        MOV dword ptr [EBP + -0x4],ECX
        MOV EBX,dword ptr [EDX + 0x4]
        MOV EDX,dword ptr [EDX + 0x8]
        MOV dword ptr [EBX + 0x8],EDX
    L1001cfa5:
        MOV EDX,ECX
        SAR EDX,0x4
        DEC EDX
        CMP EDX,0x3f
        JBE L1001cfb3
        PUSH 0x3f
        POP EDX
    L1001cfb3:
        MOV EBX,dword ptr [EBP + -0x8]
        AND EBX,0x1
        MOV dword ptr [EBP + -0xc],EBX
        JNZ L1001d056
        SUB ESI,dword ptr [EBP + -0x8]
        MOV EBX,dword ptr [EBP + -0x8]
        SAR EBX,0x4
        PUSH 0x3f
        MOV dword ptr [EBP + 0xc],ESI
        DEC EBX
        POP ESI
        CMP EBX,ESI
        JBE L1001cfd8
        MOV EBX,ESI
    L1001cfd8:
        ADD ECX,dword ptr [EBP + -0x8]
        MOV EDX,ECX
        MOV dword ptr [EBP + -0x4],ECX
        SAR EDX,0x4
        DEC EDX
        CMP EDX,ESI
        JBE L1001cfea
        MOV EDX,ESI
    L1001cfea:
        CMP EBX,EDX
        JZ L1001d051
        MOV ECX,dword ptr [EBP + 0xc]
        MOV ESI,dword ptr [ECX + 0x4]
        CMP ESI,dword ptr [ECX + 0x8]
        JNZ L1001d039
        CMP EBX,0x20
        JNC L1001d01a
        MOV ESI,0x80000000
        MOV ECX,EBX
        SHR ESI,CL
        NOT ESI
        AND dword ptr [EAX + EDI*0x4 + 0x44],ESI
        DEC byte ptr [EBX + EAX*0x1 + 0x4]
        JNZ L1001d039
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX],ESI
        JMP L1001d039
    L1001d01a:
        LEA ECX,[EBX + -0x20]
        MOV ESI,0x80000000
        SHR ESI,CL
        NOT ESI
        AND dword ptr [EAX + EDI*0x4 + 0xc4],ESI
        DEC byte ptr [EBX + EAX*0x1 + 0x4]
        JNZ L1001d039
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX + 0x4],ESI
    L1001d039:
        MOV ECX,dword ptr [EBP + 0xc]
        MOV ESI,dword ptr [ECX + 0x8]
        MOV ECX,dword ptr [ECX + 0x4]
        MOV dword ptr [ESI + 0x4],ECX
        MOV ECX,dword ptr [EBP + 0xc]
        MOV ESI,dword ptr [ECX + 0x4]
        MOV ECX,dword ptr [ECX + 0x8]
        MOV dword ptr [ESI + 0x8],ECX
    L1001d051:
        MOV ESI,dword ptr [EBP + 0xc]
        JMP L1001d059
    L1001d056:
        MOV EBX,dword ptr [EBP + 0x8]
    L1001d059:
        CMP dword ptr [EBP + -0xc],0x0
        JNZ L1001d067
        CMP EBX,EDX
        JZ L1001d0e8
    L1001d067:
        MOV ECX,dword ptr [EBP + -0x10]
        MOV EBX,dword ptr [ECX + EDX*0x8 + 0x4]
        LEA ECX,[ECX + EDX*0x8]
        MOV dword ptr [ESI + 0x4],EBX
        MOV dword ptr [ESI + 0x8],ECX
        MOV dword ptr [ECX + 0x4],ESI
        MOV ECX,dword ptr [ESI + 0x4]
        MOV dword ptr [ECX + 0x8],ESI
        MOV ECX,dword ptr [ESI + 0x4]
        CMP ECX,dword ptr [ESI + 0x8]
        JNZ L1001d0e8
        MOV CL,byte ptr [EDX + EAX*0x1 + 0x4]
        CMP EDX,0x20
        MOV byte ptr [EBP + 0xf],CL
        INC CL
        MOV byte ptr [EDX + EAX*0x1 + 0x4],CL
        JNC L1001d0bf
        CMP byte ptr [EBP + 0xf],0x0
        JNZ L1001d0ae
        MOV EBX,0x80000000
        MOV ECX,EDX
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX],EBX
    L1001d0ae:
        MOV EBX,0x80000000
        MOV ECX,EDX
        SHR EBX,CL
        LEA EAX,[EAX + EDI*0x4 + 0x44]
        OR dword ptr [EAX],EBX
        JMP L1001d0e8
    L1001d0bf:
        CMP byte ptr [EBP + 0xf],0x0
        JNZ L1001d0d5
        LEA ECX,[EDX + -0x20]
        MOV EBX,0x80000000
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX + 0x4],EBX
    L1001d0d5:
        LEA ECX,[EDX + -0x20]
        MOV EDX,0x80000000
        SHR EDX,CL
        LEA EAX,[EAX + EDI*0x4 + 0xc4]
        OR dword ptr [EAX],EDX
    L1001d0e8:
        MOV EAX,dword ptr [EBP + -0x4]
        MOV dword ptr [ESI],EAX
        MOV dword ptr [EAX + ESI*0x1 + -0x4],EAX
        MOV EAX,dword ptr [EBP + -0x10]
        DEC dword ptr [EAX]
        JNZ L1001d1f3
        MOV EAX,[rts_profile_small_heap_unused_10059238]
        TEST EAX,EAX
        JZ L1001d1e5
        MOV ECX,dword ptr [rts_profile_small_heap_group_1005922c]
        MOV ESI,dword ptr [VirtualFree]
        SHL ECX,0xf
        ADD ECX,dword ptr [EAX + 0xc]
        MOV EBX,0x8000
        PUSH 0x4000
        PUSH EBX
        PUSH ECX
        CALL ESI
        MOV ECX,dword ptr [rts_profile_small_heap_group_1005922c]
        MOV EAX,[rts_profile_small_heap_unused_10059238]
        MOV EDX,0x80000000
        SHR EDX,CL
        OR dword ptr [EAX + 0x8],EDX
        MOV EAX,[rts_profile_small_heap_unused_10059238]
        MOV ECX,dword ptr [rts_profile_small_heap_group_1005922c]
        MOV EAX,dword ptr [EAX + 0x10]
        AND dword ptr [EAX + ECX*0x4 + 0xc4],0x0
        MOV EAX,[rts_profile_small_heap_unused_10059238]
        MOV EAX,dword ptr [EAX + 0x10]
        DEC byte ptr [EAX + 0x43]
        MOV EAX,[rts_profile_small_heap_unused_10059238]
        MOV ECX,dword ptr [EAX + 0x10]
        CMP byte ptr [ECX + 0x43],0x0
        JNZ L1001d176
        AND dword ptr [EAX + 0x4],0xfffffffe
        MOV EAX,[rts_profile_small_heap_unused_10059238]
    L1001d176:
        CMP dword ptr [EAX + 0x8],-0x1
        JNZ L1001d1e5
        PUSH EBX
        PUSH 0x0
        PUSH dword ptr [EAX + 0xc]
        CALL ESI
        MOV EAX,[rts_profile_small_heap_unused_10059238]
        PUSH dword ptr [EAX + 0x10]
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapFree]
        MOV EAX,[rts_profile_small_heap_count_1005923c]
        MOV EDX,dword ptr [rts_profile_small_heap_entries_10059240]
        LEA EAX,[EAX + EAX*0x4]
        SHL EAX,0x2
        MOV ECX,EAX
        MOV EAX,[rts_profile_small_heap_unused_10059238]
        SUB ECX,EAX
        LEA ECX,[ECX + EDX*0x1 + -0x14]
        PUSH ECX
        LEA ECX,[EAX + 0x14]
        PUSH ECX
        PUSH EAX
        CALL rts_profile_move_bytes_1001f3a0
        MOV EAX,dword ptr [EBP + 0x8]
        ADD ESP,0xc
        DEC dword ptr [rts_profile_small_heap_count_1005923c]
        CMP EAX,dword ptr [rts_profile_small_heap_unused_10059238]
        JBE L1001d1db
        SUB dword ptr [EBP + 0x8],0x14
    L1001d1db:
        MOV EAX,[rts_profile_small_heap_entries_10059240]
        MOV [rts_profile_small_heap_cursor_10059230],EAX
    L1001d1e5:
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [rts_profile_small_heap_group_1005922c],EDI
        MOV [rts_profile_small_heap_unused_10059238],EAX
    L1001d1f3:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
