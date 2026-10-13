#include "track_coordinates.h"

namespace nr::physics {

// NR2003.exe 0x005150FA through 0x005155B7.
__declspec(naked) std::uint32_t __cdecl calculate_track_coordinates_005150fa(
    float*, float*, float*, float*, float*, float*, float*, float*, float*, float*, float*,
    float, float, std::uint32_t) {
    __asm {
        SUB ESP,0x14
        FLD dword ptr [ESP + 0x44]
        MOV EAX,dword ptr [ESP + 0x4c]
        PUSH EBX
        FCOM dword ptr [track_length_value_00bad918]
        MOV ECX,EAX
        XOR EDX,EDX
        MOV DL,byte ptr [ESP + 0x52]
        PUSH EBP
        SHR EAX,0x18
        MOV EBX,EAX
        AND ECX,0x7fff
        FNSTSW AX
        PUSH ESI
        PUSH EDI
        AND EAX,0x4100
        MOV dword ptr [ESP + 0x10],ECX
        MOV dword ptr [ESP + 0x18],EDX
        JNZ L00515148
    L00515133:
        FSUB dword ptr [track_length_value_00bad918]
        FCOM dword ptr [track_length_value_00bad918]
        FNSTSW AX
        AND EAX,0x4100
        JZ L00515133
    L00515148:
        FCOM dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP L00515168
    L00515155:
        FADD dword ptr [track_length_value_00bad918]
        FCOM dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JNP L00515155
    L00515168:
        MOV EDX,dword ptr [track_segment_count_00bad920]
        XOR EBP,EBP
        CMP ECX,EDX
        JL L00515180
        MOV dword ptr [ESP + 0x10],EBP
        MOV dword ptr [ESP + 0x18],EBP
        XOR EBX,EBX
        MOV ECX,EBP
    L00515180:
        MOV EAX,ECX
        SHL EAX,0x4
        ADD EAX,ECX
        LEA EAX,[EAX + EAX*0x4]
        LEA ESI,[ECX + EAX*0x4]
        MOV EAX,[track_segments_00bcf734]
        SHL ESI,0x4
        ADD ESI,EAX
        FCOM dword ptr [ESI + 0x4]
        FNSTSW AX
        TEST AH,0x5
        JP L005151bd
    L005151a1:
        CMP ECX,EBP
        JLE L005151b9
        FCOM dword ptr [ESI + 0xffffeab4]
        SUB ESI,0x1550
        DEC ECX
        FNSTSW AX
        TEST AH,0x5
        JNP L005151a1
    L005151b9:
        MOV dword ptr [ESP + 0x10],ECX
    L005151bd:
        DEC EDX
        CMP ECX,EDX
        JGE L005151e0
    L005151c2:
        FCOM dword ptr [ESI + 0x1554]
        FNSTSW AX
        AND EAX,0x100
        JNZ L005151dc
        ADD ESI,0x1550
        INC ECX
        CMP ECX,EDX
        JL L005151c2
    L005151dc:
        MOV dword ptr [ESP + 0x10],ECX
    L005151e0:
        MOV EAX,dword ptr [ESI]
        FSUB dword ptr [ESI + 0x4]
        CMP EAX,0x1
        JNZ L00515233
        FLD dword ptr [ESI + 0x40]
        MOV ECX,dword ptr [ESI + 0x44]
        MOV EAX,dword ptr [ESP + 0x28]
        FCHS
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x58]
        FMUL dword ptr [ESI + 0x40]
        MOV dword ptr [ESP + 0x54],ECX
        MOV ECX,dword ptr [ESP + 0x2c]
        FLD dword ptr [ESP + 0x54]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EAX]
        FLD dword ptr [ESP + 0x58]
        FMUL dword ptr [ESI + 0x44]
        FLD dword ptr [ESP + 0x14]
        FMUL st(0), st(2)
        FADDP st(1), st(0)
        FADD dword ptr [ESI + 0x34]
        FSTP dword ptr [ECX]
        FMUL dword ptr [ESI + 0xc]
        FSTP dword ptr [ESP + 0x5c]
        JMP L00515289
    L00515233:
        FMUL dword ptr [ESI + 0xc]
        FST dword ptr [ESP + 0x5c]
        FMUL dword ptr [ESI + 0x50]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x54]
        FLD dword ptr [ESP + 0x54]
        FSINCOS
        FSTP dword ptr [ESP + 0x20]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x58]
        FLD dword ptr [ESP + 0x1c]
        MOV EAX,dword ptr [ESP + 0x20]
        MOV ECX,dword ptr [ESP + 0x2c]
        FMUL st(0), st(1)
        MOV dword ptr [ESP + 0x54],EAX
        MOV EAX,dword ptr [ESP + 0x28]
        MOV EDX,dword ptr [ESP + 0x1c]
        FADD dword ptr [ESI + 0x30]
        MOV dword ptr [ESP + 0x14],EDX
        FSTP dword ptr [EAX]
        FLD dword ptr [ESP + 0x20]
        FMUL st(0), st(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [ECX]
        FSTP st(0)
    L00515289:
        MOV EDX,dword ptr [EAX]
        MOV EAX,dword ptr [ESI + 0x58]
        MOV ECX,dword ptr [ECX]
        CMP EBX,EAX
        MOV dword ptr [ESP + 0x28],ECX
        MOV dword ptr [ESP + 0x2c],EDX
        JL L0051529e
        MOV EBX,EAX
    L0051529e:
        LEA EAX,[EBX + EBX*0x8]
        LEA EDI,[ESI + EAX*0x4 + 0x578]
    L005152a8:
        CMP dword ptr [EDI + 0x8],EBP
        JZ L005152c5
        FLD dword ptr [ESP + 0x2c]
        FSUB dword ptr [EDI + 0x14]
        FMUL dword ptr [EDI + 0x20]
        FLD dword ptr [ESP + 0x28]
        FSUB dword ptr [EDI + 0x18]
        FMUL dword ptr [EDI + 0x1c]
        FSUBP st(1), st(0)
        JMP L005152d3
    L005152c5:
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [EDI + 0x10]
        FADD dword ptr [EDI + 0xc]
        FSUB dword ptr [ESP + 0x58]
    L005152d3:
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        AND EAX,0x100
        JZ L005152e8
        INC EBX
        ADD EDI,0x24
        JMP L005152a8
    L005152e8:
        MOV ECX,dword ptr [ESP + 0x28]
        MOV EDX,dword ptr [ESP + 0x2c]
        MOV EAX,dword ptr [ESP + 0x58]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x60]
        PUSH EDX
        SUB EDI,0x24
        PUSH EAX
        DEC EBX
        PUSH ECX
        MOV ECX,EDI
        MOV dword ptr [ESP + 0x30],EBX
        CALL track_boundary_nonnegative_005195d0
        TEST AL,AL
        JZ L00515336
    L0051530f:
        MOV EDX,dword ptr [ESP + 0x28]
        MOV EAX,dword ptr [ESP + 0x2c]
        MOV ECX,dword ptr [ESP + 0x58]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x60]
        SUB EDI,0x24
        PUSH EAX
        PUSH ECX
        PUSH EDX
        MOV ECX,EDI
        DEC EBX
        CALL track_boundary_nonnegative_005195d0
        TEST AL,AL
        JNZ L0051530f
        MOV dword ptr [ESP + 0x20],EBX
    L00515336:
        MOV EAX,dword ptr [ESI + 0x54]
        MOV EDX,dword ptr [ESP + 0x18]
        CMP EDX,EAX
        JL L00515343
        MOV EDX,EAX
    L00515343:
        FLD dword ptr [ESP + 0x5c]
        LEA EAX,[EDX + EDX*0x8]
        FMUL dword ptr [ESI + EAX*0x8 + 0x6c]
        LEA ECX,[ESI + EAX*0x8 + 0x68]
        FADD dword ptr [ECX]
        FCOMP dword ptr [ESP + 0x58]
        FNSTSW AX
        TEST AH,0x5
        JP L00515377
    L0051535f:
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0x4c]
        ADD ECX,0x48
        INC EDX
        FADD dword ptr [ECX]
        FCOMP dword ptr [ESP + 0x58]
        FNSTSW AX
        TEST AH,0x5
        JNP L0051535f
    L00515377:
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + -0x44]
        SUB ECX,0x48
        DEC EDX
        MOV dword ptr [ESP + 0x18],EDX
        FADD dword ptr [ECX]
        FCOMP dword ptr [ESP + 0x58]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L005153b3
    L00515395:
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + -0x44]
        SUB ECX,0x48
        DEC EDX
        FADD dword ptr [ECX]
        FCOMP dword ptr [ESP + 0x58]
        FNSTSW AX
        AND EAX,0x4100
        JZ L00515395
        MOV dword ptr [ESP + 0x18],EDX
    L005153b3:
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0xc]
        MOV EDX,dword ptr [ESP + 0x30]
        MOV EAX,dword ptr [ESP + 0x34]
        FADD dword ptr [ECX + 0x8]
        FDIVR dword ptr [track_one_006e97d8]
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0x4]
        FADD dword ptr [ECX]
        FSUBR dword ptr [ESP + 0x58]
        FMUL st(0), st(1)
        FSTP dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0x18]
        FADD dword ptr [ECX + 0x1c]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x20]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x24]
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0x30]
        FADD dword ptr [ECX + 0x34]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x38]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x3c]
        FMUL dword ptr [ESP + 0x28]
        FADDP st(1), st(0)
        FLD st(0)
        FSTP dword ptr [EDX]
        FSTP dword ptr [EAX]
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0x30]
        CMP dword ptr [ESI],0x1
        FADD dword ptr [ECX + 0x34]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x38]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x3c]
        FMULP st(1), st(0)
        FCHS
        JNZ L00515440
        FLD dword ptr [ESI + 0xc]
        JMP L00515450
    L00515440:
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x58]
        FMUL dword ptr [ESI + 0x50]
        FDIVR dword ptr [track_one_006e97d8]
    L00515450:
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0x40]
        MOV EBX,dword ptr [ESP + 0x38]
        MOV EBP,dword ptr [ESP + 0x3c]
        FADD dword ptr [ECX + 0x44]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x38]
        FMUL dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ECX + 0x28]
        FADD dword ptr [ECX + 0x2c]
        FMUL dword ptr [ESP + 0x5c]
        FADD dword ptr [ECX + 0x20]
        FADDP st(1), st(0)
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [ECX + 0xc]
        FADD dword ptr [ECX + 0x4]
        MOV ECX,0xbe7ffffd
        FMUL st(0), st(3)
        FADDP st(1), st(0)
        FMULP st(1), st(0)
        FCHS
        FLD dword ptr [ESP + 0x54]
        FMUL st(0), st(1)
        FLD st(2)
        FMUL dword ptr [ESP + 0x14]
        FSUBP st(1), st(0)
        FSTP dword ptr [EBX]
        FMUL dword ptr [ESP + 0x14]
        FXCH st(1)
        FMUL dword ptr [ESP + 0x54]
        FADDP st(1), st(0)
        FLD st(0)
        FSTP dword ptr [EBP]
        FLD dword ptr [EBX]
        FLD st(0)
        FMUL st(0), st(1)
        FLD st(2)
        FMUL st(0), st(3)
        FADDP st(1), st(0)
        FADD dword ptr [track_one_006e97d8]
        FSTP dword ptr [ESP + 0x2c]
        MOV EDX,dword ptr [ESP + 0x2c]
        FSTP st(0)
        FSTP st(0)
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [track_half_006ea44c]
        SUB ECX,EDX
        SHR ECX,0x1
        MOV dword ptr [ESP + 0x28],ECX
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [ESP + 0x28]
        FMUL st(0), st(1)
        FSUBR dword ptr [track_three_halves_006ea494]
        FMUL dword ptr [ESP + 0x28]
        FLD st(1)
        FMUL st(0), st(1)
        FMUL st(0), st(1)
        FSUBR dword ptr [track_three_halves_006ea494]
        FMULP st(1), st(0)
        FLD st(1)
        FMUL st(0), st(1)
        FMUL st(0), st(1)
        FSUBR dword ptr [track_three_halves_006ea494]
        FMULP st(1), st(0)
        FXCH st(1)
        FMUL st(0), st(1)
        FMUL st(0), st(1)
        FSUBR dword ptr [track_three_halves_006ea494]
        FMUL st(0), st(1)
        FSTP dword ptr [ESP + 0x28]
        MOV ECX,dword ptr [ESP + 0x58]
        LEA EDX,[ESP + 0x58]
        FSTP st(0)
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ESI + 0x8]
        PUSH EDX
        MOV EDX,dword ptr [EDI]
        PUSH EAX
        MOV EAX,dword ptr [ESP + 0x64]
        FADD dword ptr [ESI + 0x4]
        PUSH EAX
        PUSH ECX
        PUSH ECX
        FSTP dword ptr [ESP]
        PUSH EDX
        PUSH ESI
        CALL adjust_track_surface_00513eaa
        FLD dword ptr [ESP + 0x44]
        FMUL dword ptr [EBX]
        MOV EAX,dword ptr [ESP + 0x5c]
        MOV ECX,dword ptr [ESP + 0x68]
        MOV EDX,dword ptr [ESP + 0x6c]
        ADD ESP,0x1c
        FSTP dword ptr [EBX]
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [EBP]
        FSTP dword ptr [EBP]
        FLD dword ptr [ESP + 0x28]
        FSTP dword ptr [EAX]
        FILD dword ptr [EDI]
        MOV EAX,dword ptr [ESP + 0x44]
        FSTP dword ptr [ECX]
        FILD dword ptr [EDI + 0x4]
        MOV EDI,dword ptr [ESP + 0x18]
        MOV ECX,dword ptr [ESP + 0x48]
        FSTP dword ptr [EDX]
        FLD dword ptr [ESP + 0x54]
        MOV EDX,dword ptr [ESP + 0x10]
        FSTP dword ptr [EAX]
        MOV EAX,dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x14]
        SHL EAX,0x8
        FSTP dword ptr [ECX]
        OR EAX,EDI
        POP EDI
        SHL EAX,0x10
        OR EAX,EDX
        POP ESI
        POP EBP
        OR AH,0x80
        POP EBX
        ADD ESP,0x14
        RET
    }
}

}

