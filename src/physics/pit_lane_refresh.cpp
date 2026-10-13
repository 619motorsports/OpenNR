#include "pit_lane_query.h"
#include "track_frame.h"

namespace nr::physics {
namespace {
const float limit_006ed00c = 100.0F;
const float zero_006ea454 = 0.0F;
const float offset_006ea62c = 3.0F;
}

// NR2003.exe 0x00535DB0 through 0x0053600C. ECX holds the segment.
__declspec(naked) void __fastcall refresh_pit_lane_segment_00535db0(PitLaneSegment*) {
    __asm {
        SUB ESP,0x168
        PUSH EBX
        MOV EBX,ECX
        PUSH EBP
        XOR EBP,EBP
        MOV EAX,dword ptr [EBX + 0x4]
        PUSH ESI
        TEST EAX,EAX
        JLE L00535f72
        LEA EAX,[EBX + 0x29c]
        PUSH EDI
        MOV dword ptr [ESP + 0x14],EAX
    L00535dd3:
        MOV dword ptr [ESP + 0x10],0x42c80000
        CALL track_refresh_enabled_0050f7e0
        TEST AL,AL
        JZ L00535f4c
        TEST EBP,EBP
        JLE L00535e8c
        MOV EDX,dword ptr [EBX]
        PUSH EBP
        MOV ECX,EBX
        CALL dword ptr [EDX]
        MOV ESI,EAX
        MOV EAX,dword ptr [EBX]
        PUSH 0x0
        PUSH EBP
        MOV ECX,EBX
        CALL dword ptr [EAX]
        MOV ECX,dword ptr [EAX + 0x4]
        MOV EDX,dword ptr [ESI]
        PUSH ECX
        LEA EAX,[ESP + 0x20]
        PUSH EDX
        PUSH EAX
        CALL calculate_track_frame_005f5960
        MOV EDX,dword ptr [EBX]
        MOV ECX,0x16
        LEA ESI,[ESP + 0x28]
        LEA EDI,[ESP + 0xd8]
        rep movsd
        ADD ESP,0x10
        LEA ESI,[EBP + -0x1]
        MOV ECX,EBX
        PUSH ESI
        CALL dword ptr [EDX]
        MOV EDI,EAX
        MOV EAX,dword ptr [EBX]
        PUSH 0x0
        PUSH ESI
        MOV ECX,EBX
        CALL dword ptr [EAX]
        MOV ECX,dword ptr [EAX + 0x4]
        MOV EDX,dword ptr [EDI]
        PUSH ECX
        LEA EAX,[ESP + 0x20]
        PUSH EDX
        PUSH EAX
        CALL calculate_track_frame_005f5960
        FLD dword ptr [ESP + 0x28]
        FSUB dword ptr [ESP + 0xd8]
        FLD dword ptr [ESP + 0x2c]
        FSUB dword ptr [ESP + 0xdc]
        ADD ESP,0x10
        FLD st(0)
        fmul st(0), st(1)
        FLD st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        FSQRT
        FSTP st(2)
        FSTP st(0)
        FCOM dword ptr [limit_006ed00c]
        FNSTSW AX
        TEST AH,0x5
        JP L00535e8a
        FSTP dword ptr [ESP + 0x10]
        JMP L00535e8c
    L00535e8a:
        FSTP st(0)
    L00535e8c:
        MOV ECX,dword ptr [EBX + 0x4]
        DEC ECX
        CMP EBP,ECX
        JGE L00535f3b
        MOV EDX,dword ptr [EBX]
        PUSH EBP
        MOV ECX,EBX
        CALL dword ptr [EDX]
        MOV ESI,EAX
        MOV EAX,dword ptr [EBX]
        PUSH 0x0
        PUSH EBP
        MOV ECX,EBX
        CALL dword ptr [EAX]
        MOV ECX,dword ptr [EAX + 0x4]
        MOV EDX,dword ptr [ESI]
        PUSH ECX
        LEA EAX,[ESP + 0x78]
        PUSH EDX
        PUSH EAX
        CALL calculate_track_frame_005f5960
        MOV EDX,dword ptr [EBX]
        MOV ECX,0x16
        LEA ESI,[ESP + 0x80]
        LEA EDI,[ESP + 0x130]
        rep movsd
        ADD ESP,0x10
        LEA ESI,[EBP + 0x1]
        MOV ECX,EBX
        PUSH ESI
        CALL dword ptr [EDX]
        MOV EDI,EAX
        MOV EAX,dword ptr [EBX]
        PUSH 0x0
        PUSH ESI
        MOV ECX,EBX
        CALL dword ptr [EAX]
        MOV ECX,dword ptr [EAX + 0x4]
        MOV EDX,dword ptr [EDI]
        PUSH ECX
        LEA EAX,[ESP + 0x78]
        PUSH EDX
        PUSH EAX
        CALL calculate_track_frame_005f5960
        FLD dword ptr [ESP + 0x80]
        FSUB dword ptr [ESP + 0x130]
        FLD dword ptr [ESP + 0x84]
        FSUB dword ptr [ESP + 0x134]
        ADD ESP,0x10
        FLD st(0)
        fmul st(0), st(1)
        FLD st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        FSQRT
        FSTP st(2)
        FSTP st(0)
        FCOM dword ptr [ESP + 0x10]
        FNSTSW AX
        TEST AH,0x5
        JP L00535f39
        FSTP dword ptr [ESP + 0x10]
        JMP L00535f3b
    L00535f39:
        FSTP st(0)
    L00535f3b:
        FLD dword ptr [ESP + 0x10]
        FCOMP dword ptr [limit_006ed00c]
        FNSTSW AX
        TEST AH,0x44
        JP L00535f54
    L00535f4c:
        MOV dword ptr [ESP + 0x10],0x41200000
    L00535f54:
        MOV EAX,dword ptr [ESP + 0x14]
        MOV ECX,dword ptr [ESP + 0x10]
        INC EBP
        MOV dword ptr [EAX],ECX
        ADD EAX,0x4
        MOV dword ptr [ESP + 0x14],EAX
        MOV EAX,dword ptr [EBX + 0x4]
        CMP EBP,EAX
        JL L00535dd3
        POP EDI
    L00535f72:
        MOV EAX,dword ptr [EBX + 0x4]
        TEST EAX,EAX
        JLE L00536003
        MOV EDX,dword ptr [EBX]
        DEC EAX
        PUSH EAX
        MOV ECX,EBX
        CALL dword ptr [EDX]
        MOV ECX,dword ptr [EBX + 0x4]
        MOV ESI,EAX
        MOV EAX,dword ptr [EBX]
        DEC ECX
        PUSH ECX
        MOV ECX,EBX
        CALL dword ptr [EAX + 0x4]
        FSUBR dword ptr [ESI]
        FST dword ptr [EBX + 0xb]
        FCOMP dword ptr [zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP L00535fb0
        CALL track_length_00516e1a
        FADD dword ptr [EBX + 0xb]
        FSTP dword ptr [EBX + 0xb]
    L00535fb0:
        MOV EDX,dword ptr [EBX]
        PUSH 0x0
        MOV ECX,EBX
        CALL dword ptr [EDX]
        FLD dword ptr [EAX]
        FADD dword ptr [offset_006ea62c]
        FSTP dword ptr [EBX + 0xf]
        CALL track_length_00516e1a
        FCOMP dword ptr [EBX + 0xf]
        FNSTSW AX
        TEST AH,0x41
        JP L00535fdd
        CALL track_length_00516e1a
        FSUBR dword ptr [EBX + 0xf]
        FSTP dword ptr [EBX + 0xf]
    L00535fdd:
        FLD dword ptr [EBX + 0xb]
        FCOMP dword ptr [EBX + 0xf]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00535ffe
        MOV EAX,0x1
        POP ESI
        MOV byte ptr [EBX + 0xa],AL
        POP EBP
        POP EBX
        ADD ESP,0x168
        RET
    L00535ffe:
        XOR EAX,EAX
        MOV byte ptr [EBX + 0xa],AL
    L00536003:
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,0x168
        RET
    }
}

}

