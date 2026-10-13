#include "track_initialization.h"

namespace nr::physics {

// NR2003.exe 0x00510F00, complete original body.
__declspec(naked) double __cdecl initialize_track_segment_00510f00(const void*, float, std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x88
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x10]
        MOV dword ptr [EBP + -0x30],ECX
        MOV EDX,dword ptr [EAX + 0x14]
        MOV dword ptr [EBP + -0x2c],EDX
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x18]
        MOV dword ptr [EBP + -0x40],ECX
        MOV EDX,dword ptr [EAX + 0x1c]
        MOV dword ptr [EBP + -0x3c],EDX
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x28]
        MOV dword ptr [EBP + -0x38],ECX
        MOV EDX,dword ptr [EAX + 0x2c]
        MOV dword ptr [EBP + -0x34],EDX
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x30]
        MOV dword ptr [EBP + -0x8],ECX
        MOV EDX,dword ptr [EAX + 0x34]
        MOV dword ptr [EBP + -0x4],EDX
        MOV EAX,dword ptr [EBP + 0x10]
        IMUL EAX,EAX,0x1550
        MOV ECX,dword ptr [track_segments_00bcf734]
        ADD ECX,EAX
        MOV dword ptr [EBP + -0x14],ECX
        MOV EDX,dword ptr [EBP + 0x8]
        XOR EAX,EAX
        CMP dword ptr [EDX + 0xc],0x0
        SETNZ AL
        INC EAX
        MOV ECX,dword ptr [EBP + -0x14]
        MOV dword ptr [ECX],EAX
        MOV EDX,dword ptr [EBP + -0x14]
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x46]
        MOV dword ptr [EDX + 0x58],ECX
        MOV EDX,dword ptr [EBP + -0x14]
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x42]
        MOV dword ptr [EDX + 0x54],ECX
        MOV EDX,dword ptr [EBP + -0x14]
        MOV dword ptr [EDX + 0x5c],0x0
        MOV EAX,dword ptr [EBP + -0x14]
        MOV dword ptr [EAX + 0x60],0xffffffff
        MOV ECX,dword ptr [EBP + -0x14]
        MOV dword ptr [ECX + 0x64],0xffffffff
        MOV EDX,dword ptr [EBP + -0x14]
        MOV EAX,dword ptr [EBP + 0xc]
        MOV dword ptr [EDX + 0x4],EAX
        MOV ECX,dword ptr [EBP + -0x14]
        MOV dword ptr [ECX + 0x1c],0x0
        MOV EDX,dword ptr [EBP + -0x14]
        MOV dword ptr [EDX + 0x1544],0x0
        MOV EAX,dword ptr [EBP + -0x14]
        MOV dword ptr [EAX + 0x1540],0x0
        MOV ECX,dword ptr [EBP + -0x14]
        MOV dword ptr [ECX + 0x154c],0x0
        MOV EDX,dword ptr [EBP + -0x14]
        MOV dword ptr [EDX + 0x1548],0x0
        MOV EAX,dword ptr [EBP + -0x14]
        CMP dword ptr [EAX],0x1
        JNZ L005110c9
        FLD qword ptr [EBP + -0x38]
        FSUB qword ptr [EBP + -0x30]
        FSTP qword ptr [EBP + -0x28]
        FLD qword ptr [EBP + -0x8]
        FSUB qword ptr [EBP + -0x40]
        FSTP qword ptr [EBP + -0x20]
        FLD qword ptr [EBP + -0x28]
        FMUL qword ptr [EBP + -0x28]
        FLD qword ptr [EBP + -0x20]
        FMUL qword ptr [EBP + -0x20]
        FADDP st(1), st(0)
        CALL track_x87_006c6ea0
        FSTP qword ptr [EBP + -0x10]
        FLD qword ptr [EBP + -0x28]
        FDIV qword ptr [EBP + -0x10]
        FSTP qword ptr [EBP + -0x28]
        FLD qword ptr [EBP + -0x20]
        FDIV qword ptr [EBP + -0x10]
        FSTP qword ptr [EBP + -0x20]
        FLD qword ptr [EBP + -0x10]
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x8]
        FLD qword ptr [track_constant_006e9808]
        FDIV qword ptr [EBP + -0x10]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0xc]
        MOV EAX,dword ptr [EBP + -0x14]
        MOV dword ptr [EAX + 0x10],0x0
        FLD qword ptr [EBP + -0x10]
        FADD qword ptr [track_constant_006f4640]
        FDIV qword ptr [EBP + -0x10]
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x14]
        FLD qword ptr [EBP + -0x28]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x38]
        FLD qword ptr [EBP + -0x20]
        MOV EAX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EAX + 0x3c]
        MOV ECX,dword ptr [EBP + -0x14]
        FLD dword ptr [ECX + 0x3c]
        FCHS
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x40]
        MOV EAX,dword ptr [EBP + -0x14]
        MOV ECX,dword ptr [EBP + -0x14]
        MOV EDX,dword ptr [ECX + 0x38]
        MOV dword ptr [EAX + 0x44],EDX
        MOV EAX,dword ptr [EBP + -0x14]
        MOV ECX,dword ptr [EBP + -0x14]
        FLD dword ptr [EAX + 0x38]
        FMUL dword ptr [ECX + 0xc]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x38]
        MOV EAX,dword ptr [EBP + -0x14]
        MOV ECX,dword ptr [EBP + -0x14]
        FLD dword ptr [EAX + 0x3c]
        FMUL dword ptr [ECX + 0xc]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x3c]
        FLD qword ptr [EBP + -0x30]
        MOV EAX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EAX + 0x30]
        FLD qword ptr [EBP + -0x40]
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x34]
        JMP L0051127c
    L005110c9:
        MOV EDX,dword ptr [EBP + 0x8]
        MOV EAX,dword ptr [EBP + 0x8]
        FLD qword ptr [EDX + 0x38]
        FSUB qword ptr [EAX + 0x20]
        FSTP qword ptr [EBP + -0x10]
        FLD qword ptr [EBP + -0x10]
        FCOMP qword ptr [track_constant_006e97f8]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L005110f8
        FLD qword ptr [EBP + -0x10]
        FSUB qword ptr [track_constant_006efb78]
        FSTP qword ptr [EBP + -0x10]
        JMP L00511114
    L005110f8:
        FLD qword ptr [EBP + -0x10]
        FCOMP qword ptr [track_constant_006f4638]
        FNSTSW AX
        TEST AH,0x5
        JP L00511114
        FLD qword ptr [track_constant_006efb78]
        FADD qword ptr [EBP + -0x10]
        FSTP qword ptr [EBP + -0x10]
    L00511114:
        MOV ECX,dword ptr [EBP + 0x8]
        FLD qword ptr [ECX + 0x20]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x4c]
        FLD qword ptr [EBP + -0x10]
        MOV EAX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EAX + 0x50]
        FLD qword ptr [track_constant_006e9808]
        FDIV qword ptr [EBP + -0x10]
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x48]
        MOV EDX,dword ptr [EBP + 0x8]
        FLD qword ptr [EDX + 0x20]
        CALL track_x87_006c6df0
        FSTP qword ptr [EBP + -0x28]
        MOV EAX,dword ptr [EBP + 0x8]
        FLD qword ptr [EAX + 0x20]
        CALL track_x87_006c6d40
        FSTP qword ptr [EBP + -0x20]
        MOV ECX,dword ptr [EBP + 0x8]
        MOV EDX,dword ptr [EBP + 0x8]
        FLD qword ptr [ECX + 0x28]
        FSUB qword ptr [EDX + 0x10]
        FSTP qword ptr [EBP + -0x78]
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EBP + 0x8]
        FLD qword ptr [EAX + 0x30]
        FSUB qword ptr [ECX + 0x18]
        FSTP qword ptr [EBP + -0x80]
        FLD qword ptr [EBP + -0x78]
        FMUL qword ptr [EBP + -0x78]
        FLD qword ptr [EBP + -0x80]
        FMUL qword ptr [EBP + -0x80]
        FADDP st(1), st(0)
        FSTP qword ptr [EBP + -0x48]
        FLD qword ptr [EBP + -0x80]
        FMUL qword ptr [EBP + -0x28]
        FLD qword ptr [EBP + -0x78]
        FMUL qword ptr [EBP + -0x20]
        FSUBP st(1), st(0)
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FSTP qword ptr [EBP + -0x50]
        FLD qword ptr [EBP + -0x48]
        FDIV qword ptr [EBP + -0x50]
        FSTP qword ptr [EBP + -0x68]
        FLD qword ptr [EBP + -0x10]
        FMUL qword ptr [EBP + -0x68]
        FSTP qword ptr [EBP + -0x58]
        FLD qword ptr [EBP + -0x68]
        FMUL qword ptr [EBP + -0x20]
        MOV EDX,dword ptr [EBP + 0x8]
        FSUBR qword ptr [EDX + 0x10]
        FSTP qword ptr [EBP + -0x60]
        FLD qword ptr [EBP + -0x68]
        FMUL qword ptr [EBP + -0x28]
        MOV EAX,dword ptr [EBP + 0x8]
        FADD qword ptr [EAX + 0x18]
        FSTP qword ptr [EBP + -0x70]
        FLD qword ptr [EBP + -0x68]
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x44]
        FLD qword ptr [EBP + -0x60]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x30]
        FLD qword ptr [EBP + -0x70]
        MOV EAX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EAX + 0x34]
        FLD qword ptr [EBP + -0x20]
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x38]
        FLD qword ptr [EBP + -0x28]
        FST dword ptr [EBP + 0xffffff7c]
        FCHS
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x3c]
        MOV EAX,dword ptr [EBP + -0x14]
        MOV dword ptr [EAX + 0x10],0x3f800000
        FLD qword ptr [EBP + -0x10]
        FCOMP qword ptr [track_constant_006ea4b0]
        FNSTSW AX
        TEST AH,0x5
        JP L0051123b
        MOV ECX,dword ptr [EBP + -0x14]
        FLD dword ptr [ECX + 0x38]
        FCHS
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x38]
        MOV EAX,dword ptr [EBP + -0x14]
        FLD dword ptr [EAX + 0x3c]
        FCHS
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x3c]
        MOV EDX,dword ptr [EBP + -0x14]
        MOV dword ptr [EDX + 0x10],0xbf800000
    L0051123b:
        FLD qword ptr [EBP + -0x68]
        FABS
        MOV EAX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EAX + 0x40]
        FLD qword ptr [EBP + -0x58]
        MOV ECX,dword ptr [EBP + -0x14]
        FSTP dword ptr [ECX + 0x8]
        FLD qword ptr [track_constant_006e9808]
        FDIV qword ptr [EBP + -0x58]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0xc]
        FLD qword ptr [EBP + -0x58]
        FADD qword ptr [track_constant_006f4640]
        FDIV qword ptr [EBP + -0x58]
        MOV EAX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EAX + 0x14]
        MOV ECX,dword ptr [EBP + -0x14]
        FLD dword ptr [ECX + 0x40]
        FCOMP dword ptr [track_constant_006f4630]
    L0051127c:
        FLD qword ptr [EBP + -0x28]
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x20]
        FLD qword ptr [EBP + -0x20]
        MOV EAX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EAX + 0x24]
        MOV ECX,dword ptr [EBP + -0x14]
        MOV dword ptr [ECX + 0x28],0x0
        FLD qword ptr [EBP + -0x28]
        FMUL qword ptr [EBP + -0x30]
        FLD qword ptr [EBP + -0x20]
        FMUL qword ptr [EBP + -0x40]
        FADDP st(1), st(0)
        FST dword ptr [EBP + 0xffffff78]
        FCHS
        MOV EDX,dword ptr [EBP + -0x14]
        FSTP dword ptr [EDX + 0x2c]
        MOV EAX,dword ptr [EBP + -0x14]
        PUSH EAX
        MOV ECX,dword ptr [EBP + 0x8]
        PUSH ECX
        CALL build_track_field_005113ba
        ADD ESP,0x8
        MOV dword ptr [EBP + 0x10],0x1
        JMP L005112d6
    L005112cd:
        MOV EDX,dword ptr [EBP + 0x10]
        ADD EDX,0x1
        MOV dword ptr [EBP + 0x10],EDX
    L005112d6:
        MOV EAX,dword ptr [EBP + -0x14]
        MOV ECX,dword ptr [EBP + 0x10]
        CMP ECX,dword ptr [EAX + 0x54]
        JG L005112f7
        MOV EDX,dword ptr [EBP + 0x10]
        PUSH EDX
        MOV EAX,dword ptr [EBP + -0x14]
        PUSH EAX
        MOV ECX,dword ptr [EBP + 0x8]
        PUSH ECX
        CALL build_track_field_005115ea
        ADD ESP,0xc
        JMP L005112cd
    L005112f7:
        MOV EDX,dword ptr [EBP + -0x14]
        PUSH EDX
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH EAX
        CALL build_track_field_005114aa
        ADD ESP,0x8
        MOV ECX,dword ptr [EBP + -0x14]
        PUSH ECX
        MOV EDX,dword ptr [EBP + 0x8]
        PUSH EDX
        CALL build_track_field_0051172a
        ADD ESP,0x8
        MOV dword ptr [EBP + 0x10],0x1
        JMP L00511329
    L00511320:
        MOV EAX,dword ptr [EBP + 0x10]
        ADD EAX,0x1
        MOV dword ptr [EBP + 0x10],EAX
    L00511329:
        MOV ECX,dword ptr [EBP + -0x14]
        MOV EDX,dword ptr [EBP + 0x10]
        CMP EDX,dword ptr [ECX + 0x58]
        JG L0051134a
        MOV EAX,dword ptr [EBP + 0x10]
        PUSH EAX
        MOV ECX,dword ptr [EBP + -0x14]
        PUSH ECX
        MOV EDX,dword ptr [EBP + 0x8]
        PUSH EDX
        CALL build_track_field_005117ba
        ADD ESP,0xc
        JMP L00511320
    L0051134a:
        MOV EAX,dword ptr [EBP + -0x14]
        PUSH EAX
        MOV ECX,dword ptr [EBP + 0x8]
        PUSH ECX
        CALL build_track_field_0051177a
        ADD ESP,0x8
        MOV EDX,dword ptr [EBP + -0x14]
        PUSH EDX
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH EAX
        CALL build_track_field_0051193a
        ADD ESP,0x8
        MOV dword ptr [EBP + 0x10],0x0
        JMP L0051137c
    L00511373:
        MOV ECX,dword ptr [EBP + 0x10]
        ADD ECX,0x1
        MOV dword ptr [EBP + 0x10],ECX
    L0051137c:
        MOV EDX,dword ptr [EBP + 0x8]
        MOV EAX,dword ptr [EBP + 0x10]
        CMP EAX,dword ptr [EDX + 0x4a]
        JGE L0051139d
        MOV ECX,dword ptr [EBP + 0x10]
        PUSH ECX
        MOV EDX,dword ptr [EBP + -0x14]
        PUSH EDX
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH EAX
        CALL build_track_field_00511c9a
        ADD ESP,0xc
        JMP L00511373
    L0051139d:
        MOV ECX,dword ptr [EBP + -0x14]
        PUSH ECX
        MOV EDX,dword ptr [EBP + 0x8]
        PUSH EDX
        CALL build_track_field_00511aca
        ADD ESP,0x8
        MOV EAX,dword ptr [EBP + -0x14]
        FLD dword ptr [EBP + 0xc]
        FADD dword ptr [EAX + 0x8]
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}

