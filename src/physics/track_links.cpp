#include "track_links.h"

namespace nr::physics {

// NR2003.exe 0x0051208A, complete original body.
__declspec(naked) void __cdecl build_track_links_0051208a(std::int32_t) {
    __asm {
        SUB ESP,0x94
        MOV EAX,dword ptr [track_segment_count_00bad920]
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0xa8]
        LEA ECX,[EDI + 0x1]
        CMP ECX,EAX
        JL link_005120a9
        XOR ECX,ECX
    link_005120a9:
        MOV EAX,EDI
        MOV EDX,dword ptr [track_segments_00bcf734]
        SHL EAX,0x4
        ADD EAX,EDI
        LEA EAX,[EAX + EAX*0x4]
        LEA EDI,[EDI + EAX*0x4]
        MOV EAX,ECX
        SHL EAX,0x4
        ADD EAX,ECX
        SHL EDI,0x4
        LEA EAX,[EAX + EAX*0x4]
        ADD EDI,EDX
        LEA ESI,[ECX + EAX*0x4]
        MOV ECX,dword ptr [EDI + 0x18]
        SHL ESI,0x4
        ADD ESI,EDX
        AND ECX,0xfffffffc
        MOV dword ptr [EDI + 0x18],ECX
        MOV EBX,ECX
        MOV ECX,dword ptr [EDI + 0x54]
        MOV EAX,dword ptr [ESI + 0x54]
        CMP ECX,EAX
        JNZ link_00512138
        MOV EBP,0x1
        CMP ECX,EBP
        JLE link_00512126
        MOV EAX,ESI
        LEA EDX,[EDI + 0xb0]
        SUB EAX,EDI
        MOV dword ptr [ESP + 0x14],EAX
        JMP link_00512105
    link_00512101:
        MOV EAX,dword ptr [ESP + 0x14]
    link_00512105:
        FLD dword ptr [EDX + 0x4]
        FADD dword ptr [EDX]
        FSUB dword ptr [EAX + EDX*0x1]
        FABS
        FCOMP qword ptr [track_link_constant_006ed098]
        FNSTSW AX
        AND EAX,0x4100
        JZ link_00512126
        INC EBP
        ADD EDX,0x48
        CMP EBP,ECX
        JL link_00512101
    link_00512126:
        CMP EBP,ECX
        JNZ link_00512138
        OR EBX,0x1
        MOV dword ptr [EDI + 0x18],EBX
        MOV EAX,dword ptr [ESI + 0x18]
        OR AL,0x2
        MOV dword ptr [ESI + 0x18],EAX
    link_00512138:
        MOV EAX,dword ptr [EDI + 0x54]
        XOR EBX,EBX
        TEST EAX,EAX
        JLE link_0051219a
        LEA EDX,[EDI + 0x68]
    link_00512144:
        MOV EAX,dword ptr [ESI + 0x54]
        XOR EBP,EBP
        TEST EAX,EAX
        JLE link_0051218f
        LEA ECX,[ESI + 0x7c]
    link_00512150:
        FLD dword ptr [EDX]
        FADD dword ptr [EDX + 0x4]
        FSUB dword ptr [ECX + -0x14]
        FABS
        FCOMP qword ptr [track_link_constant_006ed098]
        FNSTSW AX
        TEST AH,0x5
        JP link_00512184
        FLD dword ptr [EDX + 0xc]
        FADD dword ptr [EDX + 0x8]
        FSUB dword ptr [ECX + -0xc]
        FABS
        FCOMP qword ptr [track_link_constant_006ed098]
        FNSTSW AX
        TEST AH,0x5
        JP link_00512184
        MOV dword ptr [EDX + 0x10],EBP
        MOV dword ptr [ECX],EBX
    link_00512184:
        MOV EAX,dword ptr [ESI + 0x54]
        INC EBP
        ADD ECX,0x48
        CMP EBP,EAX
        JL link_00512150
    link_0051218f:
        MOV EAX,dword ptr [EDI + 0x54]
        INC EBX
        ADD EDX,0x48
        CMP EBX,EAX
        JL link_00512144
    link_0051219a:
        MOV EAX,dword ptr [ESI + 0x5c]
        XOR EBP,EBP
        TEST EAX,EAX
        MOV dword ptr [ESP + 0x10],EBP
        JLE link_005121b1
        LEA EBP,[ESI + 0x8d8]
        MOV byte ptr [EBP + 0x8],0x1
    link_005121b1:
        MOV EAX,dword ptr [EDI + 0x5c]
        MOV dword ptr [ESP + 0x14],0x0
        TEST EAX,EAX
        JLE link_00512254
        LEA EBX,[EDI + 0x8e1]
    link_005121ca:
        PUSH ESI
        LEA ECX,[EBX + -0x9]
        PUSH EDI
        PUSH ECX
        CALL build_track_edge_planes_00512dea
        ADD ESP,0xc
        MOV byte ptr [EBX],0x1
        TEST EBP,EBP
        JZ link_0051223a
        MOV EDX,dword ptr [ESP + 0x10]
        MOV EAX,EDX
        SHL EAX,0x5
        ADD EAX,EDX
        LEA ECX,[ESI + EAX*0x8 + 0x8d8]
    link_005121f1:
        FLD dword ptr [EBX + 0x4b]
        FSUB dword ptr [EBP + 0x50]
        FCOM qword ptr [track_link_constant_006f4650]
        FNSTSW AX
        AND EAX,0x100
        JNZ link_00512234
        FCOMP qword ptr [track_link_constant_006ef4c8]
        FNSTSW AX
        TEST AH,0x41
        JP link_0051221a
        MOV byte ptr [EBX],0x0
        MOV byte ptr [EBP + 0x8],0x0
    link_0051221a:
        MOV EAX,dword ptr [ESI + 0x5c]
        INC EDX
        ADD ECX,0x108
        CMP EDX,EAX
        JGE link_00512230
        MOV EBP,ECX
        MOV byte ptr [ECX + 0x8],0x1
        JMP link_005121f1
    link_00512230:
        XOR EBP,EBP
        JMP link_00512236
    link_00512234:
        FSTP ST(0)
    link_00512236:
        MOV dword ptr [ESP + 0x10],EDX
    link_0051223a:
        MOV EAX,dword ptr [ESP + 0x14]
        MOV ECX,dword ptr [EDI + 0x5c]
        INC EAX
        ADD EBX,0x108
        CMP EAX,ECX
        MOV dword ptr [ESP + 0x14],EAX
        JL link_005121ca
    link_00512254:
        LEA ECX,[ESP + 0x60]
        PUSH ECX
        PUSH EDI
        CALL build_track_bounds_005125ba
        MOV EDX,dword ptr [ESP + 0xb0]
        MOV ECX,dword ptr [track_segment_count_00bad920]
        ADD ESP,0x8
        LEA ESI,[EDX + 0x1]
        CMP ESI,ECX
        JGE link_0051235a
        MOV EAX,ESI
        MOV EBP,ESI
        SHL EAX,0x4
        ADD EAX,ESI
        LEA EAX,[EAX + EAX*0x4]
        LEA EBX,[ESI + EAX*0x4]
        SHL EBX,0x4
        MOV dword ptr [ESP + 0x14],EBX
        SUB EBP,EDX
    link_00512292:
        MOV EDX,ECX
        MOV EAX,EBP
        SAR EDX,0x1
        CMP EBP,EDX
        JLE link_005122a0
        MOV EAX,ECX
        SUB EAX,EBP
    link_005122a0:
        CMP EAX,0x2
        JLE link_00512342
        MOV EAX,dword ptr [track_segments_00bcf734]
        LEA ECX,[ESP + 0x1c]
        ADD EAX,EBX
        PUSH ECX
        PUSH EAX
        MOV dword ptr [ESP + 0x20],EAX
        CALL build_track_bounds_005125ba
        LEA EDX,[ESP + 0x24]
        LEA EAX,[ESP + 0x68]
        PUSH EDX
        PUSH EAX
        CALL track_bounds_overlap_0051236a
        ADD ESP,0x10
        TEST AL,AL
        JZ link_0051233c
        LEA ECX,[ESP + 0x10]
        PUSH 0x8
        PUSH ECX
        MOV dword ptr [ESP + 0x18],0x0
        CALL nr2003::menus::mem_allocate_005cfce4
        ADD ESP,0x8
        TEST EAX,EAX
        JZ link_00512307
        MOV EDX,dword ptr [ESP + 0x10]
        MOV dword ptr [EDX],ESI
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [EDI + 0x1c]
        MOV dword ptr [ECX + 0x4],EAX
        MOV EDX,dword ptr [ESP + 0x10]
        MOV dword ptr [EDI + 0x1c],EDX
    link_00512307:
        LEA EAX,[ESP + 0x10]
        PUSH 0x8
        PUSH EAX
        CALL nr2003::menus::mem_allocate_005cfce4
        ADD ESP,0x8
        TEST EAX,EAX
        JZ link_0051233c
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0xa8]
        MOV EAX,dword ptr [ESP + 0x18]
        MOV dword ptr [ECX],EDX
        MOV EDX,dword ptr [ESP + 0x10]
        MOV ECX,dword ptr [EAX + 0x1c]
        MOV dword ptr [EDX + 0x4],ECX
        MOV ECX,dword ptr [ESP + 0x10]
        MOV dword ptr [EAX + 0x1c],ECX
    link_0051233c:
        MOV ECX,dword ptr [track_segment_count_00bad920]
    link_00512342:
        MOV EBX,dword ptr [ESP + 0x14]
        INC ESI
        INC EBP
        ADD EBX,0x1550
        CMP ESI,ECX
        MOV dword ptr [ESP + 0x14],EBX
        JL link_00512292
    link_0051235a:
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,0x94
        RET
    }
}

}

