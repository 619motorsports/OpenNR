#include "track_edges.h"

namespace nr::physics {

// NR2003.exe 0x005F65A0, complete original coefficient calculation.
__declspec(naked) void __cdecl build_track_curve_005f65a0(
    const void*, double, double, std::uint32_t, TrackCurveCoefficients*, TrackCurveCoefficients*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0xfffffff8
        SUB ESP,0x88
        MOV EAX,dword ptr [EBP + 0x8]
        FLD qword ptr [EAX + 0x20]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x18]
        FSINCOS
        // Keep the original fstp dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FSTP dword ptr [ESP + 0x8]
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FSTP dword ptr [ESP + 0x58]
        FLD dword ptr [ESP + 0x8]
        FSTP dword ptr [ESP + 0x5c]
        FLD dword ptr [ESP + 0x8]
        FCHS
        FSTP dword ptr [ESP + 0x10]
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FSTP dword ptr [ESP + 0x14]
        FLD qword ptr [EAX + 0x38]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x18]
        FSINCOS
        FSTP dword ptr [ESP + 0x8]
        // Keep the original fstp dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FLD dword ptr [ESP + 0x8]
        FSTP dword ptr [ESP + 0x50]
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FSTP dword ptr [ESP + 0x54]
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FCHS
        FSTP dword ptr [ESP + 0x38]
        FLD dword ptr [ESP + 0x8]
        FSTP dword ptr [ESP + 0x3c]
        FLD qword ptr [EAX + 0x10]
        // Keep the original fstp dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FLD qword ptr [EAX + 0x18]
        FSTP dword ptr [ESP + 0x4]
        FLD qword ptr [EAX + 0x28]
        FSTP dword ptr [ESP + 0x20]
        FLD qword ptr [EAX + 0x30]
        FSTP dword ptr [ESP + 0x24]
        FLD qword ptr [EBP + 0xc]
        FST dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x10]
        FMUL st(0), st(1)
        FSTP dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x14]
        FMUL st(0), st(1)
        FSTP dword ptr [ESP + 0x34]
        FSTP st(0)
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FADD dword ptr [ESP + 0x30]
        FLD dword ptr [ESP + 0x4]
        FADD dword ptr [ESP + 0x34]
        FSTP dword ptr [ESP + 0x34]
        FLD qword ptr [EBP + 0x14]
        FLD st(0)
        FLD dword ptr [ESP + 0x10]
        FMUL st(0), st(1)
        FLD dword ptr [ESP + 0x14]
        FMUL st(0), st(2)
        FSTP dword ptr [ESP + 0x44]
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 0x10]
        FSTP st(0)
        FSTP st(0)
        FLD dword ptr [ESP + 0x44]
        FADD dword ptr [ESP + 0x4]
        MOV EDX,dword ptr [EAX + 0xc]
        XOR ECX,ECX
        CMP EDX,ECX
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x38]
        FMUL st(0), st(1)
        FLD dword ptr [ESP + 0x3c]
        FMUL st(0), st(2)
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [ESP + 0x20]
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 0x8]
        FSTP st(0)
        FSTP st(0)
        FLD dword ptr [ESP + 0x24]
        FADD dword ptr [ESP + 0x44]
        FSTP dword ptr [ESP + 0xc]
        FLD dword ptr [ESP + 0x38]
        FMUL st(0), st(1)
        FLD dword ptr [ESP + 0x3c]
        FMUL st(0), st(2)
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [ESP + 0x20]
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 0x18]
        FSTP st(0)
        FSTP st(0)
        FLD dword ptr [ESP + 0x44]
        FADD dword ptr [ESP + 0x24]
        FSTP dword ptr [ESP + 0x1c]
        JZ L005f6a11
        CMP byte ptr [EBP + 0x1c],CL
        JNZ L005f6a11
        FLD qword ptr [EAX + 0x38]
        FSUB qword ptr [EAX + 0x20]
        FABS
        FCOM qword ptr [track_constant_006e97f8]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L005f6724
        FSUBR qword ptr [track_constant_006efb78]
    L005f6724:
        FMUL qword ptr [track_edge_constant_006ea668]
        FLD st(0)
        FSIN
        FABS
        FXCH st(1)
        FCOS
        FABS
        FLD dword ptr [ESP + 0x8]
        FSUB st(0),st(3)
        FSTP qword ptr [ESP + 0x38]
        FLD dword ptr [ESP + 0xc]
        FSUB dword ptr [ESP + 0x34]
        FSTP qword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x18]
        FSUB dword ptr [ESP + 0x10]
        FSTP qword ptr [ESP + 0x60]
        FLD dword ptr [ESP + 0x1c]
        FSUB dword ptr [ESP + 0x14]
        FSTP qword ptr [ESP + 0x80]
        FLD qword ptr [track_constant_006e9808]
        FSUB st(0),st(1)
        FSTP qword ptr [ESP + 0x40]
        FSTP st(0)
        FLD st(0)
        FMUL st(0), st(1)
        FMUL qword ptr [track_edge_constant_006e9838]
        FSTP st(1)
        FLD qword ptr [ESP + 0x20]
        FMUL qword ptr [ESP + 0x20]
        FLD qword ptr [ESP + 0x38]
        FMUL qword ptr [ESP + 0x38]
        FADDP st(1), st(0)
        FSQRT
        FMUL qword ptr [ESP + 0x40]
        // Keep the original self-add encoding.
        _emit 0xdc
        _emit 0xc0
        FDIV st(0),st(1)
        FLD dword ptr [ESP + 0x58]
        FMUL st(0), st(1)
        FLD dword ptr [ESP + 0x5c]
        FMUL st(0), st(2)
        FLD st(4)
        FADD st(0),st(2)
        FSTP dword ptr [ESP + 0x38]
        FADD dword ptr [ESP + 0x34]
        FSTP st(1)
        FLD dword ptr [ESP + 0x50]
        FMUL st(0), st(2)
        FLD dword ptr [ESP + 0x54]
        FMUL st(0), st(3)
        FLD dword ptr [ESP + 0x8]
        FSUB st(0),st(2)
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0xc]
        FXCH st(1)
        FSUBP st(1), st(0)
        FSTP dword ptr [ESP + 0x24]
        FSTP st(0)
        FLD dword ptr [ESP + 0x38]
        FMUL dword ptr [track_field_three_006ea62c]
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [track_field_three_006ea62c]
        FLD st(1)
        FSUB st(0),st(6)
        FSUB st(0),st(1)
        FADD dword ptr [ESP + 0x8]
        FSTP dword ptr [ESP + 0x70]
        FLD st(5)
        FMUL dword ptr [track_field_three_006ea62c]
        // Keep the original fstp dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FLD dword ptr [ESP + 0x38]
        FMUL dword ptr [track_edge_constant_006f3e2c]
        // Keep the original fsubr dword ptr [esp] zero displacement.
        _emit 0xd8
        _emit 0x6c
        _emit 0x24
        _emit 0x00
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 0x74]
        FSTP st(0)
        // Keep the original fsub dword ptr [esp] zero displacement.
        _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
        FSTP dword ptr [ESP + 0x78]
        FLD st(0)
        FMUL dword ptr [track_field_three_006ea62c]
        // Keep the original fstp dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [track_field_three_006ea62c]
        FLD dword ptr [ESP + 0x34]
        // Keep the original fsubr dword ptr [esp] zero displacement.
        _emit 0xd8
        _emit 0x6c
        _emit 0x24
        _emit 0x00
        FSUB st(0),st(1)
        FADD dword ptr [ESP + 0xc]
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x34]
        FMUL dword ptr [track_field_three_006ea62c]
        FSTP dword ptr [ESP + 0x8]
        FXCH st(1)
        FMUL dword ptr [track_edge_constant_006f3e2c]
        FSUBR dword ptr [ESP + 0x8]
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 0x24]
        FSTP st(0)
        FSTP st(0)
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FSUB dword ptr [ESP + 0x8]
        FSTP dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x34]
        FSTP dword ptr [ESP + 0x2c]
        FLD qword ptr [ESP + 0x80]
        FMUL qword ptr [ESP + 0x80]
        FLD qword ptr [ESP + 0x60]
        FMUL qword ptr [ESP + 0x60]
        FADDP st(1), st(0)
        FSQRT
        FMUL qword ptr [ESP + 0x40]
        // Keep the original self-add encoding.
        _emit 0xdc
        _emit 0xc0
        FDIVRP st(1), st(0)
        FLD dword ptr [ESP + 0x58]
        FMUL st(0), st(1)
        FLD dword ptr [ESP + 0x5c]
        FMUL st(0), st(2)
        FLD dword ptr [ESP + 0x10]
        FADD st(0),st(2)
        FSTP dword ptr [ESP + 0x40]
        FADD dword ptr [ESP + 0x14]
        FSTP st(1)
        FLD dword ptr [ESP + 0x50]
        FMUL st(0), st(2)
        FLD dword ptr [ESP + 0x54]
        FMUL st(0), st(3)
        FLD dword ptr [ESP + 0x18]
        FSUB st(0),st(2)
        MOV EAX,dword ptr [EBP + 0x20]
        FSTP dword ptr [ESP + 0x60]
        FLD dword ptr [ESP + 0x1c]
        FXCH st(1)
        FSUBP st(1), st(0)
        FSTP st(1)
        FLD dword ptr [ESP + 0x40]
        FMUL dword ptr [track_field_three_006ea62c]
        FLD dword ptr [ESP + 0x60]
        FMUL dword ptr [track_field_three_006ea62c]
        FLD st(1)
        FSUB dword ptr [ESP + 0x10]
        FSUB st(0),st(1)
        FADD dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP + 0x60]
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [track_field_three_006ea62c]
        // Keep the original fstp dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FLD dword ptr [ESP + 0x40]
        FMUL dword ptr [track_edge_constant_006f3e2c]
        // Keep the original fsubr dword ptr [esp] zero displacement.
        _emit 0xd8
        _emit 0x6c
        _emit 0x24
        _emit 0x00
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 0x64]
        FSTP st(0)
        // Keep the original fsub dword ptr [esp] zero displacement.
        _emit 0xd8
        _emit 0x64
        _emit 0x24
        _emit 0x00
        FSTP dword ptr [ESP + 0x68]
        FLD st(1)
        FMUL dword ptr [track_field_three_006ea62c]
        // Keep the original fstp dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FMUL dword ptr [track_field_three_006ea62c]
        FLD dword ptr [ESP + 0x14]
        // Keep the original fsubr dword ptr [esp] zero displacement.
        _emit 0xd8
        _emit 0x6c
        _emit 0x24
        _emit 0x00
        FSUB st(0),st(1)
        FADD dword ptr [ESP + 0x1c]
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [track_field_three_006ea62c]
        FSTP dword ptr [ESP + 0x8]
        FXCH st(1)
        FMUL dword ptr [track_edge_constant_006f3e2c]
        FSUBR dword ptr [ESP + 0x8]
        FADD st(0),st(1)
        FSTP dword ptr [ESP + 0x44]
        FSTP st(0)
        FSTP st(0)
        // Keep the original fld dword ptr [esp] zero displacement.
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FSUB dword ptr [ESP + 0x8]
        FSTP dword ptr [ESP + 0x48]
        FLD dword ptr [ESP + 0x14]
        FSTP dword ptr [ESP + 0x4c]
        FLD dword ptr [ESP + 0x60]
        FSUB dword ptr [ESP + 0x70]
        FSTP dword ptr [EAX]
        FLD dword ptr [ESP + 0x64]
        FADD dword ptr [ESP + 0x70]
        FSUB dword ptr [ESP + 0x74]
        FSTP dword ptr [EAX + 0x4]
        FLD dword ptr [ESP + 0x68]
        FADD dword ptr [ESP + 0x74]
        FSUB dword ptr [ESP + 0x78]
        FSTP dword ptr [EAX + 0x8]
        FLD dword ptr [ESP + 0x10]
        FADD dword ptr [ESP + 0x78]
        FSUB st(0),st(1)
        FSTP dword ptr [EAX + 0xc]
        FSTP dword ptr [EAX + 0x10]
        FLD dword ptr [ESP + 0x40]
        FSUB dword ptr [ESP + 0x20]
        MOV EAX,dword ptr [EBP + 0x24]
        FSTP dword ptr [EAX]
        FLD dword ptr [ESP + 0x44]
        FADD dword ptr [ESP + 0x20]
        MOV ECX,dword ptr [ESP + 0x2c]
        MOV dword ptr [EAX + 0x10],ECX
        FSUB dword ptr [ESP + 0x24]
        FSTP dword ptr [EAX + 0x4]
        FLD dword ptr [ESP + 0x48]
        FADD dword ptr [ESP + 0x24]
        FSUB dword ptr [ESP + 0x28]
        FSTP dword ptr [EAX + 0x8]
        FLD dword ptr [ESP + 0x4c]
        FADD dword ptr [ESP + 0x28]
        FSUB dword ptr [ESP + 0x2c]
        FSTP dword ptr [EAX + 0xc]
        MOV ESP,EBP
        POP EBP
        RET
    L005f6a11:
        FLD dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [EBP + 0x20]
        FSUB st(0),st(1)
        MOV dword ptr [EAX + 0x8],ECX
        MOV dword ptr [EAX + 0x4],ECX
        MOV dword ptr [EAX],ECX
        FSTP dword ptr [EAX + 0xc]
        FSTP dword ptr [EAX + 0x10]
        FLD dword ptr [ESP + 0x1c]
        MOV EAX,dword ptr [EBP + 0x24]
        FSUB dword ptr [ESP + 0x34]
        MOV dword ptr [EAX + 0x8],ECX
        MOV dword ptr [EAX + 0x4],ECX
        MOV dword ptr [EAX],ECX
        FSTP dword ptr [EAX + 0xc]
        FLD dword ptr [ESP + 0x34]
        FSTP dword ptr [EAX + 0x10]
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}

