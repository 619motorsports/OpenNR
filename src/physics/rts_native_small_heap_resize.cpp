#include "rts_native_heap_resize.h"

namespace nr::physics {

// rts.dll 0x1001d6ad, 758 bytes. Keep the native carry/signed branches and ordered partial metadata writes.
__declspec(naked) std::int32_t __cdecl rts_resize_small_block_1001d6ad(void*, void*, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0xc
        MOV ECX,dword ptr [EBP + 0x8]
        MOV EAX,dword ptr [EBP + 0x10]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [EBP + 0xc]
        MOV EDX,EDI
        LEA ESI,[EAX + 0x17]
        SUB EDX,dword ptr [ECX + 0xc]
        MOV EAX,dword ptr [ECX + 0x10]
        AND ESI,0xfffffff0
        SHR EDX,0xf
        MOV ECX,EDX
        IMUL ECX,ECX,0x204
        LEA ECX,[ECX + EAX*0x1 + 0x144]
        MOV dword ptr [EBP + -0xc],ECX
        MOV ECX,dword ptr [EDI + -0x4]
        DEC ECX
        CMP ESI,ECX
        MOV dword ptr [EBP + 0x10],ECX
        MOV EBX,dword ptr [ECX + EDI*0x1 + -0x4]
        LEA EDI,[ECX + EDI*0x1 + -0x4]
        MOV dword ptr [EBP + -0x4],EBX
        JLE L1001d85b
        TEST BL,0x1
        JNZ L1001d854
        ADD EBX,ECX
        CMP ESI,EBX
        JG L1001d854
        MOV ECX,dword ptr [EBP + -0x4]
        SAR ECX,0x4
        DEC ECX
        CMP ECX,0x3f
        MOV dword ptr [EBP + -0x8],ECX
        JBE L1001d724
        PUSH 0x3f
        POP ECX
        MOV dword ptr [EBP + -0x8],ECX
    L1001d724:
        MOV EBX,dword ptr [EDI + 0x4]
        CMP EBX,dword ptr [EDI + 0x8]
        JNZ L1001d774
        CMP ECX,0x20
        JNC L1001d750
        MOV EBX,0x80000000
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + -0x8]
        LEA ECX,[ECX + EAX*0x1 + 0x4]
        NOT EBX
        AND dword ptr [EAX + EDX*0x4 + 0x44],EBX
        DEC byte ptr [ECX]
        JNZ L1001d774
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX],EBX
        JMP L1001d774
    L1001d750:
        ADD ECX,-0x20
        MOV EBX,0x80000000
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + -0x8]
        LEA ECX,[ECX + EAX*0x1 + 0x4]
        NOT EBX
        AND dword ptr [EAX + EDX*0x4 + 0xc4],EBX
        DEC byte ptr [ECX]
        JNZ L1001d774
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX + 0x4],EBX
    L1001d774:
        MOV ECX,dword ptr [EDI + 0x8]
        MOV EBX,dword ptr [EDI + 0x4]
        MOV dword ptr [ECX + 0x4],EBX
        MOV ECX,dword ptr [EDI + 0x4]
        MOV EDI,dword ptr [EDI + 0x8]
        MOV dword ptr [ECX + 0x8],EDI
        MOV ECX,dword ptr [EBP + 0x10]
        SUB ECX,ESI
        ADD dword ptr [EBP + -0x4],ECX
        CMP dword ptr [EBP + -0x4],0x0
        JLE L1001d842
        MOV EDI,dword ptr [EBP + -0x4]
        MOV ECX,dword ptr [EBP + 0xc]
        SAR EDI,0x4
        DEC EDI
        LEA ECX,[ECX + ESI*0x1 + -0x4]
        CMP EDI,0x3f
        JBE L1001d7ae
        PUSH 0x3f
        POP EDI
    L1001d7ae:
        MOV EBX,dword ptr [EBP + -0xc]
        LEA EBX,[EBX + EDI*0x8]
        MOV dword ptr [EBP + 0x10],EBX
        MOV EBX,dword ptr [EBX + 0x4]
        MOV dword ptr [ECX + 0x4],EBX
        MOV EBX,dword ptr [EBP + 0x10]
        MOV dword ptr [ECX + 0x8],EBX
        MOV dword ptr [EBX + 0x4],ECX
        MOV EBX,dword ptr [ECX + 0x4]
        MOV dword ptr [EBX + 0x8],ECX
        MOV EBX,dword ptr [ECX + 0x4]
        CMP EBX,dword ptr [ECX + 0x8]
        JNZ L1001d830
        MOV CL,byte ptr [EDI + EAX*0x1 + 0x4]
        CMP EDI,0x20
        MOV byte ptr [EBP + 0x13],CL
        INC CL
        MOV byte ptr [EDI + EAX*0x1 + 0x4],CL
        JNC L1001d807
        CMP byte ptr [EBP + 0x13],0x0
        JNZ L1001d7fa
        MOV EBX,0x80000000
        MOV ECX,EDI
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX],EBX
    L1001d7fa:
        LEA EAX,[EAX + EDX*0x4 + 0x44]
        MOV EDX,0x80000000
        MOV ECX,EDI
        JMP L1001d82c
    L1001d807:
        CMP byte ptr [EBP + 0x13],0x0
        JNZ L1001d81d
        LEA ECX,[EDI + -0x20]
        MOV EBX,0x80000000
        SHR EBX,CL
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX + 0x4],EBX
    L1001d81d:
        LEA EAX,[EAX + EDX*0x4 + 0xc4]
        LEA ECX,[EDI + -0x20]
        MOV EDX,0x80000000
    L1001d82c:
        SHR EDX,CL
        OR dword ptr [EAX],EDX
    L1001d830:
        MOV EDX,dword ptr [EBP + 0xc]
        MOV ECX,dword ptr [EBP + -0x4]
        LEA EAX,[EDX + ESI*0x1 + -0x4]
        MOV dword ptr [EAX],ECX
        MOV dword ptr [ECX + EAX*0x1 + -0x4],ECX
        JMP L1001d845
    L1001d842:
        MOV EDX,dword ptr [EBP + 0xc]
    L1001d845:
        LEA EAX,[ESI + 0x1]
        MOV dword ptr [EDX + -0x4],EAX
        MOV dword ptr [EDX + ESI*0x1 + -0x8],EAX
        JMP L1001d99b
    L1001d854:
        XOR EAX,EAX
        JMP L1001d99e
    L1001d85b:
        JGE L1001d99b
        MOV EBX,dword ptr [EBP + 0xc]
        SUB dword ptr [EBP + 0x10],ESI
        LEA ECX,[ESI + 0x1]
        MOV dword ptr [EBX + -0x4],ECX
        LEA EBX,[EBX + ESI*0x1 + -0x4]
        MOV ESI,dword ptr [EBP + 0x10]
        MOV dword ptr [EBP + 0xc],EBX
        SAR ESI,0x4
        DEC ESI
        MOV dword ptr [EBX + -0x4],ECX
        CMP ESI,0x3f
        JBE L1001d886
        PUSH 0x3f
        POP ESI
    L1001d886:
        TEST byte ptr [EBP + -0x4],0x1
        JNZ L1001d915
        MOV ESI,dword ptr [EBP + -0x4]
        SAR ESI,0x4
        DEC ESI
        CMP ESI,0x3f
        JBE L1001d89f
        PUSH 0x3f
        POP ESI
    L1001d89f:
        MOV ECX,dword ptr [EDI + 0x4]
        CMP ECX,dword ptr [EDI + 0x8]
        JNZ L1001d8ee
        CMP ESI,0x20
        JNC L1001d8ca
        MOV EBX,0x80000000
        MOV ECX,ESI
        SHR EBX,CL
        LEA ESI,[ESI + EAX*0x1 + 0x4]
        NOT EBX
        AND dword ptr [EAX + EDX*0x4 + 0x44],EBX
        DEC byte ptr [ESI]
        JNZ L1001d8eb
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX],EBX
        JMP L1001d8eb
    L1001d8ca:
        LEA ECX,[ESI + -0x20]
        MOV EBX,0x80000000
        SHR EBX,CL
        LEA ECX,[ESI + EAX*0x1 + 0x4]
        NOT EBX
        AND dword ptr [EAX + EDX*0x4 + 0xc4],EBX
        DEC byte ptr [ECX]
        JNZ L1001d8eb
        MOV ECX,dword ptr [EBP + 0x8]
        AND dword ptr [ECX + 0x4],EBX
    L1001d8eb:
        MOV EBX,dword ptr [EBP + 0xc]
    L1001d8ee:
        MOV ECX,dword ptr [EDI + 0x8]
        MOV ESI,dword ptr [EDI + 0x4]
        MOV dword ptr [ECX + 0x4],ESI
        MOV ECX,dword ptr [EDI + 0x4]
        MOV ESI,dword ptr [EDI + 0x8]
        MOV dword ptr [ECX + 0x8],ESI
        MOV ESI,dword ptr [EBP + 0x10]
        ADD ESI,dword ptr [EBP + -0x4]
        MOV dword ptr [EBP + 0x10],ESI
        SAR ESI,0x4
        DEC ESI
        CMP ESI,0x3f
        JBE L1001d915
        PUSH 0x3f
        POP ESI
    L1001d915:
        MOV ECX,dword ptr [EBP + -0xc]
        MOV EDI,dword ptr [ECX + ESI*0x8 + 0x4]
        LEA ECX,[ECX + ESI*0x8]
        MOV dword ptr [EBX + 0x4],EDI
        MOV dword ptr [EBX + 0x8],ECX
        MOV dword ptr [ECX + 0x4],EBX
        MOV ECX,dword ptr [EBX + 0x4]
        MOV dword ptr [ECX + 0x8],EBX
        MOV ECX,dword ptr [EBX + 0x4]
        CMP ECX,dword ptr [EBX + 0x8]
        JNZ L1001d992
        MOV CL,byte ptr [ESI + EAX*0x1 + 0x4]
        CMP ESI,0x20
        MOV byte ptr [EBP + 0xf],CL
        INC CL
        MOV byte ptr [ESI + EAX*0x1 + 0x4],CL
        JNC L1001d969
        CMP byte ptr [EBP + 0xf],0x0
        JNZ L1001d95c
        MOV EDI,0x80000000
        MOV ECX,ESI
        SHR EDI,CL
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX],EDI
    L1001d95c:
        LEA EAX,[EAX + EDX*0x4 + 0x44]
        MOV EDX,0x80000000
        MOV ECX,ESI
        JMP L1001d98e
    L1001d969:
        CMP byte ptr [EBP + 0xf],0x0
        JNZ L1001d97f
        LEA ECX,[ESI + -0x20]
        MOV EDI,0x80000000
        SHR EDI,CL
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX + 0x4],EDI
    L1001d97f:
        LEA EAX,[EAX + EDX*0x4 + 0xc4]
        LEA ECX,[ESI + -0x20]
        MOV EDX,0x80000000
    L1001d98e:
        SHR EDX,CL
        OR dword ptr [EAX],EDX
    L1001d992:
        MOV EAX,dword ptr [EBP + 0x10]
        MOV dword ptr [EBX],EAX
        MOV dword ptr [EAX + EBX*0x1 + -0x4],EAX
    L1001d99b:
        PUSH 0x1
        POP EAX
    L1001d99e:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
