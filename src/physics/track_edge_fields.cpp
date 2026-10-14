#include "track_edges.h"

namespace nr::physics {

// NR2003.exe 0x0051193A, complete original field builder.
__declspec(naked) void __cdecl build_track_field_0051193a(const void*, void*) {
    __asm {
        PUSH EBX
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0xc]
        XOR EBX,EBX
        CMP byte ptr [EDI + 0x41],BL
        JNZ L00511ac6
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x14]
        MOV EDX,dword ptr [ESI + 0x5c]
        LEA EAX,[ESI + 0x944]
        INC EDX
        LEA ECX,[ESI + 0x930]
        MOV dword ptr [ESI + 0x5c],EDX
        PUSH EAX
        MOV dword ptr [ESI + 0x8d8],EBX
        MOV dword ptr [ESI + 0x8dc],EBX
        FLD dword ptr [ESI + 0x5a8]
        FADD dword ptr [ESI + 0x5ac]
        PUSH ECX
        MOV ECX,dword ptr [ESI + 0x5a4]
        CMP ECX,EBX
        SETG DL
        PUSH EDX
        SUB ESP,0x10
        FSTP qword ptr [ESP + 0x8]
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x5a8]
        FSTP qword ptr [ESP]
        PUSH EDI
        CALL build_track_curve_005f65a0
        MOV EDX,dword ptr [ESI + 0x5a4]
        ADD ESP,0x20
        FLD dword ptr [ESI + 0x5a8]
        FADD dword ptr [ESI + 0x5ac]
        LEA EAX,[ESI + 0x980]
        CMP EDX,EBX
        LEA ECX,[ESI + 0x96c]
        PUSH EAX
        FSUB dword ptr [track_edge_constant_006ecfc8]
        SETG DL
        PUSH ECX
        PUSH EDX
        SUB ESP,0x10
        FSTP qword ptr [ESP + 0x8]
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x5a8]
        FSUB dword ptr [track_edge_constant_006ecfc8]
        FSTP qword ptr [ESP]
        PUSH EDI
        CALL build_track_curve_005f65a0
        MOV dword ptr [ESI + 0x994],EBX
        MOV dword ptr [ESI + 0x958],EBX
        FLD dword ptr [ESI + 0x80]
        ADD ESP,0x20
        LEA EAX,[ESI + 0x9bc]
        FST dword ptr [ESI + 0x998]
        FSTP dword ptr [ESI + 0x95c]
        FLD dword ptr [ESI + 0x84]
        MOV ECX,0x5
        FST dword ptr [ESI + 0x99c]
        FSTP dword ptr [ESI + 0x960]
        FLD dword ptr [ESI + 0x88]
        FST dword ptr [ESI + 0x9a0]
        FSTP dword ptr [ESI + 0x964]
        FLD dword ptr [ESI + 0x8c]
        FST dword ptr [ESI + 0x9a4]
        FSTP dword ptr [ESI + 0x968]
        FLD dword ptr [ESI + 0x5ac]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x5a8]
        FSUB dword ptr [track_constant_006ea478]
        FSTP dword ptr [ESI + 0x928]
        FLD dword ptr [ESI + 0x5a8]
        FADD dword ptr [ESI + 0x5ac]
        MOV dword ptr [ESI + 0x9d0],0x41200000
        MOV dword ptr [ESI + 0x9d4],EBX
        MOV dword ptr [ESI + 0x9d8],0x49742400
        MOV dword ptr [ESI + 0x9dc],EBX
        FSUB dword ptr [track_constant_006ea478]
        FSTP dword ptr [ESI + 0x92c]
        POP ESI
    L00511abb:
        MOV dword ptr [EAX + -0x14],EBX
        MOV dword ptr [EAX],EBX
        ADD EAX,0x4
        DEC ECX
        JNZ L00511abb
    L00511ac6:
        POP EDI
        POP EBX
        RET
    }
}

// NR2003.exe 0x00511ACA, complete original field builder.
__declspec(naked) void __cdecl build_track_field_00511aca(const void*, void*) {
    __asm {
        PUSH ECX
        MOV EDX,dword ptr [ESP + 0x8]
        PUSH EBX
        XOR EBX,EBX
        MOV AL,byte ptr [EDX + 0x40]
        MOV dword ptr [ESP + 0x4],EBX
        CMP AL,BL
        JNZ L00511c65
        MOV EAX,dword ptr [ESP + 0x10]
        PUSH EBP
        PUSH ESI
        PUSH EDI
        MOV ECX,dword ptr [EAX + 0x5c]
        MOV EDI,dword ptr [EAX + 0x58]
        MOV EBP,dword ptr [EAX + 0x54]
        INC ECX
        MOV ESI,ECX
        LEA EDI,[EDI + EDI*0x8]
        SHL ESI,0x5
        ADD ESI,ECX
        LEA EBP,[EBP + EBP*0x8]
        CMP ECX,0x1
        MOV dword ptr [EAX + 0x5c],ECX
        LEA ESI,[EAX + ESI*0x8]
        LEA EDI,[EAX + EDI*0x4 + 0x578]
        LEA EBP,[EAX + EBP*0x8 + 0x68]
        JLE L00511b20
        LEA EAX,[ESI + 0x6c8]
        MOV dword ptr [ESP + 0x10],EAX
    L00511b20:
        LEA ECX,[ESI + 0x83c]
        MOV dword ptr [ESI + 0x7d0],EBX
        MOV dword ptr [ESI + 0x7d4],EBX
        PUSH ECX
        MOV ECX,dword ptr [EDI + 0x8]
        LEA EAX,[ESI + 0x828]
        FLD dword ptr [EDI + 0xc]
        FADD dword ptr [EDI + 0x10]
        CMP ECX,EBX
        PUSH EAX
        SETG CL
        FADD dword ptr [track_edge_constant_006ecfc8]
        PUSH ECX
        SUB ESP,0x10
        FSTP qword ptr [ESP + 0x8]
        FLD dword ptr [EDI + 0x10]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [EDI + 0xc]
        FADD dword ptr [track_edge_constant_006ecfc8]
        FSTP qword ptr [ESP]
        PUSH EDX
        CALL build_track_curve_005f65a0
        ADD ESP,0x20
        LEA EDX,[ESI + 0x878]
        FLD dword ptr [EDI + 0xc]
        LEA EAX,[ESI + 0x864]
        PUSH EDX
        FADD dword ptr [EDI + 0x10]
        PUSH EAX
        MOV EAX,dword ptr [EDI + 0x8]
        CMP EAX,EBX
        MOV EDX,dword ptr [ESP + 0x20]
        SETG CL
        PUSH ECX
        SUB ESP,0x10
        FSTP qword ptr [ESP + 0x8]
        FLD dword ptr [EDI + 0x10]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [EDI + 0xc]
        FSTP qword ptr [ESP]
        PUSH EDX
        CALL build_track_curve_005f65a0
        MOV dword ptr [ESI + 0x88c],EBX
        MOV dword ptr [ESI + 0x850],EBX
        FLD dword ptr [EBP + 0x18]
        ADD ESP,0x20
        LEA EAX,[ESI + 0x8b4]
        FST dword ptr [ESI + 0x890]
        FSTP dword ptr [ESI + 0x854]
        FLD dword ptr [EBP + 0x1c]
        MOV ECX,0x5
        FST dword ptr [ESI + 0x894]
        FSTP dword ptr [ESI + 0x858]
        FLD dword ptr [EBP + 0x20]
        FST dword ptr [ESI + 0x898]
        FSTP dword ptr [ESI + 0x85c]
        FLD dword ptr [EBP + 0x24]
        FST dword ptr [ESI + 0x89c]
        FSTP dword ptr [ESI + 0x860]
        FLD dword ptr [EDI + 0x10]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [EDI + 0xc]
        FADD dword ptr [track_constant_006ea478]
        FSTP dword ptr [ESI + 0x820]
        FLD dword ptr [EDI + 0xc]
        FADD dword ptr [EDI + 0x10]
        MOV dword ptr [ESI + 0x8c8],0x41200000
        MOV dword ptr [ESI + 0x8cc],EBX
        MOV dword ptr [ESI + 0x8d0],0x49742400
        MOV dword ptr [ESI + 0x8d4],EBX
        FADD dword ptr [track_constant_006ea478]
        POP EDI
        FSTP dword ptr [ESI + 0x824]
        POP ESI
        POP EBP
    L00511c54:
        MOV dword ptr [EAX + -0x14],EBX
        MOV dword ptr [EAX],EBX
        ADD EAX,0x4
        DEC ECX
        JNZ L00511c54
        MOV EAX,dword ptr [ESP + 0x4]
        JMP L00511c7e
    L00511c65:
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ECX + 0x5c]
        CMP EAX,EBX
        JLE L00511c92
        MOV EDX,EAX
        SHL EDX,0x5
        ADD EDX,EAX
        LEA EAX,[ECX + EDX*0x8 + 0x7d0]
    L00511c7e:
        CMP EAX,EBX
        JZ L00511c92
        MOV dword ptr [EAX + 0x100],0x49742400
        MOV dword ptr [EAX + 0x104],EBX
    L00511c92:
        POP EBX
        POP ECX
        RET
    }
}

// NR2003.exe 0x00511C9A, complete original field builder.
__declspec(naked) void __cdecl build_track_field_00511c9a(const void*, void*, std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0xfffffff8
        SUB ESP,0x8c
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [EBP + 0xc]
        PUSH EDI
        MOV EAX,dword ptr [ESI + 0x60]
        TEST EAX,EAX
        JGE L00511cb9
        MOV EAX,dword ptr [ESI + 0x5c]
        MOV dword ptr [ESI + 0x60],EAX
    L00511cb9:
        MOV EAX,dword ptr [ESI + 0x5c]
        MOV EBX,dword ptr [EBP + 0x8]
        MOV EDX,dword ptr [EBP + 0x10]
        MOV dword ptr [ESI + 0x64],EAX
        INC EAX
        MOV dword ptr [ESI + 0x5c],EAX
        MOV ECX,dword ptr [EBX + 0x56]
        MOV EDI,dword ptr [ECX + EDX*0x4]
        MOV ECX,EAX
        SHL ECX,0x5
        MOV EDX,dword ptr [EDI + 0x51]
        ADD ECX,EAX
        PUSH EDX
        LEA ESI,[ESI + ECX*0x8 + 0x7d0]
        CALL map_track_material_00579d60
        MOV dword ptr [ESI],EAX
        MOV EAX,dword ptr [EDI + 0x55]
        ADD ESP,0x4
        LEA ECX,[ESI + 0x6c]
        MOV dword ptr [ESI + 0x4],EAX
        MOV AL,byte ptr [EDI + 0x14]
        FLD dword ptr [EDI + 0x10]
        FADD qword ptr [EDI + 0x3d]
        LEA EDX,[ESI + 0x58]
        PUSH ECX
        PUSH EDX
        PUSH EAX
        SUB ESP,0x10
        FSTP qword ptr [ESP + 0x8]
        FLD dword ptr [EDI + 0xc]
        FADD qword ptr [EDI + 0x35]
        FSTP qword ptr [ESP]
        PUSH EBX
        CALL build_track_curve_005f65a0
        MOV AL,byte ptr [EDI + 0x14]
        ADD ESP,0x20
        FLD dword ptr [EDI + 0x10]
        FSUB qword ptr [EDI + 0x3d]
        LEA ECX,[ESI + 0xa8]
        LEA EDX,[ESI + 0x94]
        PUSH ECX
        PUSH EDX
        PUSH EAX
        SUB ESP,0x10
        FSTP qword ptr [ESP + 0x8]
        FLD dword ptr [EDI + 0xc]
        FSUB qword ptr [EDI + 0x35]
        FSTP qword ptr [ESP]
        PUSH EBX
        CALL build_track_curve_005f65a0
        MOV ECX,dword ptr [EDI + 0xc]
        ADD ESP,0x20
        MOV dword ptr [ESI + 0x50],ECX
        MOV EDX,dword ptr [EDI + 0x10]
        MOV dword ptr [ESI + 0x54],EDX
        FLD qword ptr [EDI + 0x35]
        FSTP dword ptr [ESI + 0xf8]
        FLD qword ptr [EDI + 0x3d]
        FSUB qword ptr [EDI + 0x35]
        FSTP dword ptr [ESI + 0xfc]
        MOV ECX,dword ptr [EBX + 0x42]
        SUB ECX,0x2
        JS L00511d93
        MOV EAX,dword ptr [EBX + 0x4e]
        LEA EDX,[EAX + ECX*0x4]
    L00511d7c:
        MOV EAX,dword ptr [EDX]
        FLD dword ptr [EDI + 0xc]
        FCOMP dword ptr [EAX + 0xc]
        FNSTSW AX
        TEST AH,0x5
        JP L00511d93
        DEC ECX
        SUB EDX,0x4
        TEST ECX,ECX
        JGE L00511d7c
    L00511d93:
        MOV EAX,dword ptr [EBX + 0x4e]
        MOV EDX,dword ptr [EAX + ECX*0x4]
        MOV EAX,dword ptr [EAX + ECX*0x4 + 0x4]
        MOV dword ptr [ESP + 0x10],EAX
        MOV EAX,dword ptr [EBP + 0xc]
        FLD qword ptr [EDX + 0x15]
        LEA ECX,[ECX + ECX*0x8]
        LEA EAX,[EAX + ECX*0x8 + 0xb0]
        MOV ECX,dword ptr [ESP + 0x10]
        FSUB qword ptr [ECX + 0x15]
        FLD dword ptr [ECX + 0xc]
        FSUB dword ptr [EDX + 0xc]
        FPATAN
        FSTP qword ptr [ESP + 0x40]
        FLD qword ptr [EDX + 0x25]
        FSUB qword ptr [ECX + 0x25]
        FLD dword ptr [ECX + 0x10]
        FSUB dword ptr [EDX + 0x10]
        MOV ECX,dword ptr [EBP + 0x10]
        TEST ECX,ECX
        FPATAN
        FSTP qword ptr [ESP + 0x48]
        JNZ L00511df3
        MOV dword ptr [ESI + 0x100],0x49742400
        MOV dword ptr [ESI + 0x104],0x0
        JMP L00511e15
    L00511df3:
        FLD qword ptr [ESP + 0x40]
        FCOS
        FMUL qword ptr [EDI + 0x15]
        FST dword ptr [ESI + 0x100]
        FLD qword ptr [ESP + 0x48]
        FCOS
        FMUL qword ptr [EDI + 0x1d]
        FSUB st(0),st(1)
        FSTP dword ptr [ESI + 0x104]
        FSTP st(0)
    L00511e15:
        FLD dword ptr [ESI + 0xfc]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xf8]
        FLD dword ptr [EAX + 0x4]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [EAX]
        FLD dword ptr [EAX + 0xc]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [EAX + 0x8]
        FLD dword ptr [ESI + 0x50]
        FSUB st(0),st(3)
        FSUB st(0),st(2)
        FDIV st(0),st(1)
        FSTP dword ptr [ESP + 0x1c]
        FXCH st(2)
        FADD dword ptr [ESI + 0x50]
        FSUB st(0),st(1)
        FDIV st(0),st(2)
        FSTP dword ptr [ESP + 0x18]
        FSTP st(1)
        FSTP st(0)
        FLD dword ptr [ESI + 0xfc]
        FADD dword ptr [ESI + 0xf8]
        FLD dword ptr [EAX]
        FADD dword ptr [EAX + 0x4]
        FLD dword ptr [EAX + 0xc]
        FADD dword ptr [EAX + 0x8]
        FLD dword ptr [ESI + 0x54]
        FSUB st(0),st(3)
        FSUB st(0),st(2)
        FDIV st(0),st(1)
        FSTP dword ptr [ESP + 0x14]
        FXCH st(2)
        FADD dword ptr [ESI + 0x54]
        FSUB st(0),st(1)
        FDIV st(0),st(2)
        FSTP dword ptr [ESP + 0x10]
        FSTP st(1)
        FSTP st(0)
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [EAX + 0x30]
        FADD dword ptr [EAX + 0x18]
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [EAX + 0x34]
        FADD dword ptr [EAX + 0x1c]
        FSTP dword ptr [ESP + 0x54]
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [EAX + 0x38]
        FADD dword ptr [EAX + 0x20]
        FSTP dword ptr [ESP + 0x58]
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [EAX + 0x3c]
        FADD dword ptr [EAX + 0x24]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [EAX + 0x30]
        FADD dword ptr [EAX + 0x18]
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [EAX + 0x34]
        FADD dword ptr [EAX + 0x1c]
        FSTP dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [EAX + 0x38]
        FADD dword ptr [EAX + 0x20]
        FSTP dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [EAX + 0x3c]
        FADD dword ptr [EAX + 0x24]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [EAX + 0x30]
        FADD dword ptr [EAX + 0x18]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [EAX + 0x34]
        FADD dword ptr [EAX + 0x1c]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [EAX + 0x38]
        FADD dword ptr [EAX + 0x20]
        FSTP dword ptr [ESP + 0x68]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [EAX + 0x3c]
        LEA ECX,[ESP + 0x84]
        LEA EDX,[ESP + 0x70]
        PUSH ECX
        PUSH EDX
        FADD dword ptr [EAX + 0x24]
        PUSH 0x0
        SUB ESP,0x10
        FSTP dword ptr [ESP + 0x88]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [EAX + 0x30]
        FADD dword ptr [EAX + 0x18]
        FSTP dword ptr [ESP + 0x4c]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [EAX + 0x34]
        FADD dword ptr [EAX + 0x1c]
        FSTP dword ptr [ESP + 0x50]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [EAX + 0x38]
        FADD dword ptr [EAX + 0x20]
        FSTP dword ptr [ESP + 0x54]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [EAX + 0x3c]
        FADD dword ptr [EAX + 0x24]
        FSTP dword ptr [ESP + 0x58]
        FXCH st(1)
        FSUB st(0),st(4)
        FSTP dword ptr [ESI + 0xbc]
        FADD st(0),st(3)
        FSUB dword ptr [ESP + 0x70]
        FSTP dword ptr [ESI + 0xc0]
        FLD dword ptr [ESP + 0x84]
        FADD dword ptr [ESP + 0x70]
        FSUB dword ptr [ESP + 0x74]
        FSTP dword ptr [ESI + 0xc4]
        FLD dword ptr [ESP + 0x88]
        FADD dword ptr [ESP + 0x74]
        FSUB st(0),st(2)
        FSTP dword ptr [ESI + 0xc8]
        FXCH st(1)
        FSTP dword ptr [ESI + 0xcc]
        FLD dword ptr [ESP + 0x4c]
        FSUB dword ptr [ESP + 0x3c]
        FSTP dword ptr [ESI + 0x80]
        FLD dword ptr [ESP + 0x50]
        FADD dword ptr [ESP + 0x3c]
        FSUB dword ptr [ESP + 0x40]
        FSTP dword ptr [ESI + 0x84]
        FLD dword ptr [ESP + 0x54]
        FADD dword ptr [ESP + 0x40]
        FSUB dword ptr [ESP + 0x44]
        FSTP dword ptr [ESI + 0x88]
        FLD dword ptr [ESP + 0x58]
        FADD dword ptr [ESP + 0x44]
        FSUB st(0),st(1)
        FSTP dword ptr [ESI + 0x8c]
        FSTP dword ptr [ESI + 0x90]
        FSTP st(0)
        FLD dword ptr [EDI + 0x10]
        FSTP qword ptr [ESP + 0x8]
        FLD dword ptr [EDI + 0xc]
        FSTP qword ptr [ESP]
        PUSH EBX
        CALL build_track_curve_005f65a0
        FLD qword ptr [ESP + 0x68]
        FSIN
        ADD ESP,0x20
        LEA EAX,[ESI + 0xe4]
        ADD ESI,0xd0
        MOV dword ptr [ESP + 0x10],EAX
        PUSH EAX
        PUSH ESI
        PUSH 0x0
        SUB ESP,0x10
        FMUL qword ptr [EDI + 0x1d]
        FADD dword ptr [EDI + 0x10]
        FSTP qword ptr [ESP + 0x8]
        FLD qword ptr [ESP + 0x5c]
        FSIN
        FMUL qword ptr [EDI + 0x15]
        FADD dword ptr [EDI + 0xc]
        FSTP qword ptr [ESP]
        PUSH EBX
        CALL build_track_curve_005f65a0
        MOV EAX,dword ptr [ESP + 0x30]
        ADD ESP,0x20
        XOR ECX,ECX
    L0051205d:
        FLD dword ptr [EAX + -0x14]
        FSUB dword ptr [ESP + ECX*0x1 + 0x70]
        ADD ECX,0x4
        ADD EAX,0x4
        CMP ECX,0x14
        FSTP dword ptr [EAX + -0x18]
        FLD dword ptr [EAX + -0x4]
        FSUB dword ptr [ESP + ECX*0x1 + 0x80]
        FSTP dword ptr [EAX + -0x4]
        JL L0051205d
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}

