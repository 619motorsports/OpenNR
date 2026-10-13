#include "track_fields.h"

namespace nr::physics {

// NR2003.exe 0x005113BA, complete original field builder.
__declspec(naked) void __cdecl build_track_field_005113ba(const void*, void*, float) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        MOV ECX,dword ptr [EAX + 0x4e]
        MOV EAX,dword ptr [ESP + 0x8]
        MOV ECX,dword ptr [ECX]
        MOV EDX,dword ptr [EAX]
        CMP EDX,0x1
        FLD qword ptr [ECX + 0x15]
        FLD qword ptr [ECX + 0x25]
        FSTP dword ptr [ESP + 0x8]
        FLD dword ptr [ECX + 0x1d]
        FPTAN
        FSTP st(0)
        FLD dword ptr [ECX + 0x2d]
        FPTAN
        FSTP st(0)
        FSTP dword ptr [ESP + 0x4]
        JNZ L005113f6
        FMUL dword ptr [EAX + 0x8]
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [EAX + 0x8]
        JMP L0051140e
    L005113f6:
        FLD dword ptr [EAX + 0x44]
        FSUB dword ptr [ECX + 0xc]
        FMUL dword ptr [EAX + 0x50]
        FMULP st(1), st(0)
        FLD dword ptr [EAX + 0x44]
        FSUB dword ptr [ECX + 0x10]
        FMUL dword ptr [EAX + 0x50]
        FMUL dword ptr [ESP + 0x4]
    L0051140e:
        FLD st(2)
        FSUB dword ptr [ESP + 0x8]
        XOR ECX,ECX
        OR EDX,0xffffffff
        MOV dword ptr [EAX + 0x68],0xe753c21c
        MOV dword ptr [EAX + 0x6c],ECX
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FLD st(1)
        FADD st(0),st(3)
        MOV dword ptr [EAX + 0x78],EDX
        MOV dword ptr [EAX + 0x7c],EDX
        MOV dword ptr [EAX + 0x98],ECX
        MOV dword ptr [EAX + 0x9c],ECX
        FADDP st(1), st(0)
        MOV dword ptr [EAX + 0xa0],ECX
        MOV dword ptr [EAX + 0xa4],ECX
        MOV dword ptr [EAX + 0xa8],ECX
        MOV dword ptr [EAX + 0xac],ECX
        FST dword ptr [ESP + 0x4]
        FSTP dword ptr [EAX + 0x80]
        FLD dword ptr [ESP + 0x8]
        FSUB st(0),st(3)
        FMUL dword ptr [track_field_three_006ea62c]
        FLD st(2)
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FADD st(0),st(2)
        FSUBP st(1), st(0)
        FST dword ptr [ESP + 0x8]
        FSTP st(1)
        FSTP dword ptr [EAX + 0x84]
        FSTP dword ptr [EAX + 0x88]
        FSTP dword ptr [EAX + 0x8c]
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [track_field_three_006ea62c]
        FSTP dword ptr [EAX + 0x90]
        FLD dword ptr [ESP + 0x8]
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FSTP dword ptr [EAX + 0x94]
        RET
    }
}

// NR2003.exe 0x005114AA, complete original field builder.
__declspec(naked) void __cdecl build_track_field_005114aa(const void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        PUSH ESI
        MOV ECX,dword ptr [EAX + 0x42]
        MOV EDX,dword ptr [EAX + 0x4e]
        MOV ECX,dword ptr [EDX + ECX*0x4 + -0x4]
        MOV EDX,dword ptr [ESP + 0xc]
        FLD qword ptr [ECX + 0x15]
        FLD qword ptr [ECX + 0x25]
        MOV EAX,dword ptr [EDX + 0x54]
        MOV ESI,dword ptr [EDX]
        FSTP dword ptr [ESP + 0xc]
        FLD dword ptr [ECX + 0x1d]
        FPTAN
        LEA EAX,[EAX + EAX*0x8]
        CMP ESI,0x1
        POP ESI
        LEA EAX,[EDX + EAX*0x8]
        FSTP st(0)
        FLD dword ptr [ECX + 0x2d]
        FPTAN
        FSTP st(0)
        FSTP dword ptr [ESP + 0x4]
        JNZ L005114f6
        FMUL dword ptr [EDX + 0x8]
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [EDX + 0x8]
        JMP L0051150e
    L005114f6:
        FLD dword ptr [EDX + 0x44]
        FSUB dword ptr [ECX + 0xc]
        FMUL dword ptr [EDX + 0x50]
        FMULP st(1), st(0)
        FLD dword ptr [EDX + 0x44]
        FSUB dword ptr [ECX + 0x10]
        FMUL dword ptr [EDX + 0x50]
        FMUL dword ptr [ESP + 0x4]
    L0051150e:
        FLD dword ptr [track_field_limit_006f4648]
        XOR ECX,ECX
        MOV dword ptr [EAX + 0xb0],0x6753c21c
        MOV dword ptr [EAX + 0xb4],ECX
        MOV dword ptr [EAX + 0xb8],0x3f800000
        MOV dword ptr [EAX + 0xbc],ECX
        OR EDX,0xffffffff
        FSUB dword ptr [EAX + 0x68]
        FSTP dword ptr [EAX + 0x70]
        FLD dword ptr [EAX + 0xb4]
        FSUB dword ptr [EAX + 0x6c]
        FSTP dword ptr [EAX + 0x74]
        FLD st(2)
        FSUB dword ptr [ESP + 0x8]
        MOV dword ptr [EAX + 0xc0],EDX
        MOV dword ptr [EAX + 0xc4],EDX
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FLD st(1)
        FADD st(0),st(3)
        FADDP st(1), st(0)
        FST dword ptr [ESP + 0x4]
        FSTP dword ptr [EAX + 0xc8]
        FLD dword ptr [ESP + 0x8]
        FSUB st(0),st(3)
        FMUL dword ptr [track_field_three_006ea62c]
        FLD st(2)
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FADD st(0),st(2)
        FSUBP st(1), st(0)
        FST dword ptr [ESP + 0x8]
        FSTP st(1)
        FSTP dword ptr [EAX + 0xcc]
        FSTP dword ptr [EAX + 0xd0]
        FSTP dword ptr [EAX + 0xd4]
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [track_field_three_006ea62c]
        FSTP dword ptr [EAX + 0xd8]
        FLD dword ptr [ESP + 0x8]
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FSTP dword ptr [EAX + 0xdc]
        MOV dword ptr [EAX + 0x98],ECX
        MOV dword ptr [EAX + 0x9c],ECX
        MOV dword ptr [EAX + 0xa0],ECX
        MOV dword ptr [EAX + 0xa4],ECX
        MOV dword ptr [EAX + 0xa8],ECX
        MOV dword ptr [EAX + 0xac],ECX
        RET
    }
}

// NR2003.exe 0x005115EA, complete original field builder.
__declspec(naked) void __cdecl build_track_field_005115ea(const void*, void*, std::int32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        MOV EDX,dword ptr [ESP + 0x8]
        PUSH ESI
        MOV ECX,dword ptr [EAX + 0x4e]
        MOV EAX,dword ptr [ESP + 0x10]
        MOV ESI,dword ptr [EDX]
        MOV ECX,dword ptr [ECX + EAX*0x4 + -0x4]
        LEA EAX,[EAX + EAX*0x8]
        CMP ESI,0x1
        POP ESI
        FLD qword ptr [ECX + 0x15]
        FLD qword ptr [ECX + 0x25]
        LEA EAX,[EDX + EAX*0x8]
        FSTP dword ptr [ESP + 0xc]
        FLD dword ptr [ECX + 0x1d]
        FPTAN
        FSTP st(0)
        FLD dword ptr [ECX + 0x2d]
        FPTAN
        FSTP st(0)
        FSTP dword ptr [ESP + 0x4]
        JNZ L00511634
        FMUL dword ptr [EDX + 0x8]
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [EDX + 0x8]
        JMP L0051164c
    L00511634:
        FLD dword ptr [EDX + 0x44]
        FSUB dword ptr [ECX + 0xc]
        FMULP st(1), st(0)
        FMUL dword ptr [EDX + 0x50]
        FLD dword ptr [EDX + 0x44]
        FSUB dword ptr [ECX + 0x10]
        FMUL dword ptr [ESP + 0x4]
        FMUL dword ptr [EDX + 0x50]
    L0051164c:
        MOV EDX,dword ptr [ECX + 0xc]
        MOV dword ptr [EAX + 0x68],EDX
        FLD dword ptr [ECX + 0x10]
        FSUB dword ptr [ECX + 0xc]
        OR ECX,0xffffffff
        FSTP dword ptr [EAX + 0x6c]
        FLD dword ptr [EAX + 0x68]
        FSUB dword ptr [EAX + 0x20]
        FSTP dword ptr [EAX + 0x28]
        FLD dword ptr [EAX + 0x6c]
        FSUB dword ptr [EAX + 0x24]
        FSTP dword ptr [EAX + 0x2c]
        FLD st(2)
        FSUB dword ptr [ESP + 0xc]
        MOV dword ptr [EAX + 0x78],ECX
        MOV dword ptr [EAX + 0x7c],ECX
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FLD st(1)
        FADD st(0),st(3)
        FADDP st(1), st(0)
        FST dword ptr [ESP + 0x4]
        FSTP dword ptr [EAX + 0x80]
        FLD dword ptr [ESP + 0xc]
        FSUB st(0),st(3)
        FMUL dword ptr [track_field_three_006ea62c]
        FLD st(2)
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FADD st(0),st(2)
        FSUBP st(1), st(0)
        FST dword ptr [ESP + 0xc]
        FSTP st(1)
        FSTP dword ptr [EAX + 0x84]
        FSTP dword ptr [EAX + 0x88]
        FSTP dword ptr [EAX + 0x8c]
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [track_field_three_006ea62c]
        FSTP dword ptr [EAX + 0x90]
        FLD dword ptr [ESP + 0xc]
        // Keep the original DC C0 self-add encoding.
        _emit 0xDC
        _emit 0xC0
        FSTP dword ptr [EAX + 0x94]
        FLD dword ptr [ESP + 0x4]
        FSUB dword ptr [EAX + 0x38]
        FSTP dword ptr [EAX + 0x50]
        FLD dword ptr [EAX + 0x84]
        FSUB dword ptr [EAX + 0x3c]
        FSTP dword ptr [EAX + 0x54]
        FLD dword ptr [EAX + 0x88]
        FSUB dword ptr [EAX + 0x40]
        FSTP dword ptr [EAX + 0x58]
        FLD dword ptr [EAX + 0x8c]
        FSUB dword ptr [EAX + 0x44]
        FSTP dword ptr [EAX + 0x5c]
        FLD dword ptr [EAX + 0x90]
        FSUB dword ptr [EAX + 0x48]
        FSTP dword ptr [EAX + 0x60]
        FLD dword ptr [EAX + 0x94]
        FSUB dword ptr [EAX + 0x4c]
        FSTP dword ptr [EAX + 0x64]
        RET
    }
}

}

