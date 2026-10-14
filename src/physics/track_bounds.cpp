#include "track_links.h"

namespace nr::physics {

// NR2003.exe 0x005125BA, complete original body.
__declspec(naked) void __cdecl build_track_bounds_005125ba(const void*, void*) {
    __asm {
        SUB ESP,0x20
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x2c]
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x34]
        MOV EAX,dword ptr [ESI + 0x58]
        MOV dword ptr [EDI],0x0
        LEA EAX,[EAX + EAX*0x8]
        FLD dword ptr [ESI + EAX*0x4 + 0x588]
        FMUL dword ptr [track_zero_006ea454]
        LEA EBX,[ESI + EAX*0x4 + 0x578]
        MOV EAX,dword ptr [ESI]
        CMP EAX,0x1
        FADD dword ptr [EBX + 0xc]
        FSTP dword ptr [ESP + 0x30]
        JNZ link_0051262e
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_zero_006ea454]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x40]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + 0x4]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_zero_006ea454]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FSTP dword ptr [EDI + 0x24]
        JMP link_0051266d
    link_0051262e:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x34]
        FSINCOS
        FSTP dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x1c]
        FMUL ST(0),ST(1)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + 0x4]
        FLD dword ptr [ESP + 0x18]
        FMUL ST(0),ST(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [EDI + 0x24]
        FSTP ST(0)
    link_0051266d:
        MOV EDX,dword ptr [EDI]
        INC EDX
        MOV dword ptr [EDI],EDX
        MOV ECX,dword ptr [ESI]
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_zero_006ea454]
        CMP ECX,0x1
        MOV EAX,EDX
        FADD dword ptr [ESI + 0x5a8]
        FSTP dword ptr [ESP + 0x30]
        JNZ link_005126cb
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_zero_006ea454]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x40]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + EAX*0x4 + 0x4]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_zero_006ea454]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FSTP dword ptr [EDI + EAX*0x4 + 0x24]
        JMP link_0051270c
    link_005126cb:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x34]
        FSINCOS
        FSTP dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x1c]
        FMUL ST(0),ST(1)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + EAX*0x4 + 0x4]
        FLD dword ptr [ESP + 0x18]
        FMUL ST(0),ST(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [EDI + EAX*0x4 + 0x24]
        FSTP ST(0)
    link_0051270c:
        MOV ECX,dword ptr [EDI]
        INC ECX
        MOV dword ptr [EDI],ECX
        MOV EAX,dword ptr [ESI]
        FLD dword ptr [ESI + 0x5ac]
        FADD dword ptr [ESI + 0x5a8]
        CMP EAX,0x1
        FSTP dword ptr [ESP + 0x30]
        JNZ link_00512756
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x40]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [ESP + 0x10]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FSTP dword ptr [ESP + 0xc]
        JMP link_00512791
    link_00512756:
        FLD dword ptr [ESI + 0x50]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x34]
        FSINCOS
        FSTP dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x1c]
        FMUL ST(0),ST(1)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [ESP + 0x10]
        FLD dword ptr [ESP + 0x18]
        FMUL ST(0),ST(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [ESP + 0xc]
        FSTP ST(0)
    link_00512791:
        CMP dword ptr [ESI],0x2
        JNZ link_00512b11
        FLD dword ptr [ESI + 0x44]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        AND EAX,0x4100
        JNZ link_00512b11
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_half_006ea44c]
        FADD dword ptr [ESI + 0x5a8]
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_half_006ea44c]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x30]
        FSINCOS
        FSTP dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x1c]
        FMUL ST(0),ST(1)
        CMP dword ptr [ESI],0x1
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x18]
        FMUL ST(0),ST(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [ESP + 0x30]
        FSTP ST(0)
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_link_constant_006ec6d8]
        FADD dword ptr [ESI + 0x5a8]
        FSTP dword ptr [ESP + 0x18]
        JNZ link_00512854
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x40]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_link_constant_006ec6d8]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_link_constant_006ec6d8]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        JMP link_00512893
    link_00512854:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_link_constant_006ec6d8]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x1c]
        FSINCOS
        FSTP dword ptr [ESP + 0x20]
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESP + 0x1c]
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x1c]
        FSUBR dword ptr [ESI + 0x34]
    link_00512893:
        FLD dword ptr [ESP + 0x34]
        FSUB ST(0),ST(2)
        CMP dword ptr [ESI],0x1
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x30]
        FSUB ST(0),ST(1)
        FSTP dword ptr [ESP + 0x14]
        FSTP ST(0)
        FSTP ST(0)
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_link_constant_006ea508]
        FSUBR dword ptr [ESI + 0x5a8]
        FSTP dword ptr [ESP + 0x18]
        JNZ link_005128f8
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x40]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_link_constant_006ea508]
        FSUBP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_link_constant_006f465c]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        JMP link_00512937
    link_005128f8:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_link_constant_006ea508]
        FSUBR dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x20]
        FSINCOS
        FSTP dword ptr [ESP + 0x28]
        FSTP dword ptr [ESP + 0x24]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESP + 0x18]
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [ESP + 0x18]
        FSUBR dword ptr [ESI + 0x34]
    link_00512937:
        MOV EAX,dword ptr [EDI]
        FLD dword ptr [EDI + EAX*0x4]
        FSUB ST(0),ST(2)
        LEA ECX,[EDI + EAX*0x4 + 0x24]
        LEA EDX,[EDI + EAX*0x4 + 0x4]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x18]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x24]
        FSTP dword ptr [ESP + 0x2c]
        FLD dword ptr [EDI + EAX*0x4 + 0x20]
        FSUB ST(0),ST(1)
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x3c]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x44]
        PUSH ECX
        PUSH EDX
        FSTP dword ptr [ESP + 0x40]
        MOV ECX,dword ptr [ESP + 0x40]
        MOV EDX,dword ptr [ESP + 0x3c]
        PUSH ECX
        MOV ECX,dword ptr [EDI + EAX*0x4 + 0x20]
        PUSH EDX
        MOV EDX,dword ptr [EDI + EAX*0x4]
        FSTP ST(0)
        PUSH ECX
        PUSH EDX
        FSTP ST(0)
        CALL track_line_intersection_00512d7a
        ADD ESP,0x28
        TEST AL,AL
        JZ link_0051298f
        INC dword ptr [EDI]
    link_0051298f:
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_link_constant_006f4658]
        CMP dword ptr [ESI],0x1
        FADD dword ptr [ESI + 0x5a8]
        FSTP dword ptr [ESP + 0x18]
        JNZ link_005129dc
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x40]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_link_constant_006f4658]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_link_constant_006f4658]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        JMP link_00512a1b
    link_005129dc:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_link_constant_006f4658]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x28]
        FSINCOS
        FSTP dword ptr [ESP + 0x20]
        FSTP dword ptr [ESP + 0x24]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESP + 0x1c]
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x1c]
        FSUBR dword ptr [ESI + 0x34]
    link_00512a1b:
        FLD dword ptr [ESP + 0x34]
        FSUB ST(0),ST(2)
        CMP dword ptr [ESI],0x1
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x30]
        FSUB ST(0),ST(1)
        FSTP dword ptr [ESP + 0x14]
        FSTP ST(0)
        FSTP ST(0)
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_link_constant_006efad8]
        FADD dword ptr [ESI + 0x5a8]
        FSTP dword ptr [ESP + 0x18]
        JNZ link_00512a80
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x40]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_link_constant_006efad8]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_link_constant_006efad8]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        JMP link_00512abf
    link_00512a80:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_link_constant_006efad8]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x28]
        FSINCOS
        FSTP dword ptr [ESP + 0x20]
        FSTP dword ptr [ESP + 0x24]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESP + 0x18]
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x18]
        FSUBR dword ptr [ESI + 0x34]
    link_00512abf:
        MOV EAX,dword ptr [EDI]
        FLD dword ptr [ESP + 0xc]
        LEA ECX,[EDI + EAX*0x4 + 0x24]
        LEA EDX,[EDI + EAX*0x4 + 0x4]
        MOV EAX,dword ptr [ESP + 0x14]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x20]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x38]
        PUSH EAX
        MOV EAX,dword ptr [ESP + 0x40]
        PUSH ECX
        PUSH EDX
        PUSH EAX
        FSUB ST(0),ST(1)
        SUB ESP,0x8
        MOV ECX,dword ptr [ESP + 0x2c]
        MOV EDX,dword ptr [ESP + 0x30]
        FSTP dword ptr [ESP + 0x4]
        FSTP ST(0)
        FLD dword ptr [ESP + 0x30]
        FSUB ST(0),ST(1)
        FSTP dword ptr [ESP]
        PUSH ECX
        PUSH EDX
        FSTP ST(0)
        CALL track_line_intersection_00512d7a
        ADD ESP,0x28
        TEST AL,AL
        JZ link_00512b11
        INC dword ptr [EDI]
    link_00512b11:
        MOV EAX,dword ptr [EDI]
        FLD dword ptr [ESP + 0x10]
        FSTP dword ptr [EDI + EAX*0x4 + 0x4]
        MOV ECX,dword ptr [EDI]
        FLD dword ptr [ESP + 0xc]
        FSTP dword ptr [EDI + ECX*0x4 + 0x24]
        MOV EDX,dword ptr [EDI]
        INC EDX
        MOV dword ptr [EDI],EDX
        MOV ECX,dword ptr [ESI]
        FLD dword ptr [EBX + 0x10]
        FADD dword ptr [EBX + 0xc]
        CMP ECX,0x1
        MOV EAX,EDX
        FSTP dword ptr [ESP + 0x30]
        JNZ link_00512b6b
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x40]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + EAX*0x4 + 0x4]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FSTP dword ptr [EDI + EAX*0x4 + 0x24]
        JMP link_00512ba6
    link_00512b6b:
        FLD dword ptr [ESI + 0x50]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x34]
        FSINCOS
        FSTP dword ptr [ESP + 0x24]
        FSTP dword ptr [ESP + 0x28]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x28]
        FMUL ST(0),ST(1)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + EAX*0x4 + 0x4]
        FLD dword ptr [ESP + 0x24]
        FMUL ST(0),ST(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [EDI + EAX*0x4 + 0x24]
        FSTP ST(0)
    link_00512ba6:
        MOV ECX,dword ptr [EDI]
        INC ECX
        MOV dword ptr [EDI],ECX
        MOV EAX,dword ptr [ESI]
        CMP EAX,0x2
        JNZ link_00512d66
        FLD dword ptr [ESI + 0x44]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_00512d66
        FLD dword ptr [EBX + 0x10]
        FMUL dword ptr [track_half_006ea44c]
        LEA EDX,[ESP + 0x14]
        LEA EAX,[ESP + 0x18]
        PUSH EDX
        PUSH EAX
        FADD dword ptr [EBX + 0xc]
        PUSH ECX
        MOV ECX,ESI
        FSTP dword ptr [ESP]
        PUSH 0x3f000000
        CALL calculate_track_point_00519540
        FLD dword ptr [EBX + 0x10]
        FMUL dword ptr [track_link_constant_006f4658]
        LEA ECX,[ESP + 0x30]
        LEA EDX,[ESP + 0x34]
        PUSH ECX
        PUSH EDX
        FADD dword ptr [EBX + 0xc]
        PUSH ECX
        MOV ECX,ESI
        FSTP dword ptr [ESP]
        PUSH 0x3ee66666
        CALL calculate_track_point_00519540
        FLD dword ptr [ESP + 0x18]
        FSUB dword ptr [ESP + 0x34]
        LEA EAX,[ESP + 0xc]
        LEA ECX,[ESP + 0x10]
        PUSH EAX
        PUSH ECX
        PUSH ECX
        MOV ECX,ESI
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [ESP + 0x20]
        FSUB dword ptr [ESP + 0x3c]
        FSTP dword ptr [ESP + 0x3c]
        FLD dword ptr [EBX + 0x10]
        FMUL dword ptr [track_link_constant_006efad8]
        FADD dword ptr [EBX + 0xc]
        FSTP dword ptr [ESP]
        PUSH 0x3f866666
        CALL calculate_track_point_00519540
        MOV EAX,dword ptr [EDI]
        FLD dword ptr [EDI + EAX*0x4]
        FSUB dword ptr [ESP + 0x10]
        LEA EDX,[EDI + EAX*0x4 + 0x24]
        LEA ECX,[EDI + EAX*0x4 + 0x4]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x34]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x3c]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [EDI + EAX*0x4 + 0x20]
        FSUB dword ptr [ESP + 0x14]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x20]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x28]
        PUSH EDX
        PUSH ECX
        FSTP dword ptr [ESP + 0x24]
        MOV EDX,dword ptr [ESP + 0x24]
        MOV ECX,dword ptr [ESP + 0x28]
        PUSH EDX
        MOV EDX,dword ptr [EDI + EAX*0x4 + 0x20]
        MOV EAX,dword ptr [EDI + EAX*0x4]
        PUSH ECX
        PUSH EDX
        PUSH EAX
        CALL track_line_intersection_00512d7a
        ADD ESP,0x28
        TEST AL,AL
        JZ link_00512cac
        INC dword ptr [EDI]
    link_00512cac:
        FLD dword ptr [EBX + 0x10]
        FMUL dword ptr [track_link_constant_006ec6d8]
        LEA ECX,[ESP + 0x30]
        LEA EDX,[ESP + 0x34]
        PUSH ECX
        PUSH EDX
        FADD dword ptr [EBX + 0xc]
        PUSH ECX
        MOV ECX,ESI
        FSTP dword ptr [ESP]
        PUSH 0x3f0ccccd
        CALL calculate_track_point_00519540
        FLD dword ptr [ESP + 0x18]
        FSUB dword ptr [ESP + 0x34]
        LEA EAX,[ESP + 0xc]
        LEA ECX,[ESP + 0x10]
        PUSH EAX
        PUSH ECX
        PUSH ECX
        MOV ECX,ESI
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [ESP + 0x20]
        FSUB dword ptr [ESP + 0x3c]
        FSTP dword ptr [ESP + 0x3c]
        FLD dword ptr [EBX + 0x10]
        FMUL dword ptr [track_link_constant_006ea508]
        FSUBR dword ptr [EBX + 0xc]
        FSTP dword ptr [ESP]
        PUSH 0xbd4ccccd
        CALL calculate_track_point_00519540
        FLD dword ptr [EDI + 0x4]
        FSUB dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [EDI]
        MOV ECX,dword ptr [ESP + 0x30]
        LEA EDX,[EDI + EAX*0x4 + 0x24]
        LEA EAX,[EDI + EAX*0x4 + 0x4]
        FSTP dword ptr [ESP + 0x10]
        FLD dword ptr [EDI + 0x24]
        FSUB dword ptr [ESP + 0xc]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x38]
        PUSH EAX
        MOV EAX,dword ptr [ESP + 0x1c]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x24]
        FSTP dword ptr [ESP + 0x18]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x1c]
        PUSH EAX
        MOV EAX,dword ptr [ESP + 0x24]
        PUSH ECX
        MOV ECX,dword ptr [EDI + 0x24]
        PUSH EDX
        MOV EDX,dword ptr [EDI + 0x4]
        PUSH EAX
        PUSH ECX
        PUSH EDX
        CALL track_line_intersection_00512d7a
        ADD ESP,0x28
        TEST AL,AL
        JZ link_00512d66
        INC dword ptr [EDI]
    link_00512d66:
        POP EDI
        POP ESI
        POP EBX
        ADD ESP,0x20
        RET
    }
}

}

