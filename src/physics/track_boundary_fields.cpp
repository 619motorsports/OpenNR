#include "track_fields.h"

namespace nr::physics {

// NR2003.exe 0x0051172A, complete original field builder.
__declspec(naked) void __cdecl build_track_field_0051172a(const void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x8]
        XOR ECX,ECX
        MOV dword ptr [EAX + 0x578],ECX
        MOV dword ptr [EAX + 0x57c],ECX
        MOV dword ptr [EAX + 0x580],ECX
        MOV dword ptr [EAX + 0x584],0xe753c21c
        MOV dword ptr [EAX + 0x588],ECX
        MOV dword ptr [EAX + 0x598],ECX
        MOV dword ptr [EAX + 0x594],ECX
        MOV dword ptr [EAX + 0x590],ECX
        MOV dword ptr [EAX + 0x58c],ECX
        RET
    }
}

// NR2003.exe 0x0051177A, complete original field builder.
__declspec(naked) void __cdecl build_track_field_0051177a(const void*, void*) {
    __asm {
        MOV ECX,dword ptr [ESP + 0x8]
        MOV EAX,dword ptr [ECX + 0x58]
        LEA EAX,[EAX + EAX*0x8]
        LEA EAX,[ECX + EAX*0x4 + 0x59c]
        XOR ECX,ECX
        MOV dword ptr [EAX],ECX
        MOV dword ptr [EAX + 0x4],ECX
        MOV dword ptr [EAX + 0x8],ECX
        MOV dword ptr [EAX + 0xc],0x6753c21c
        MOV dword ptr [EAX + 0x10],ECX
        MOV dword ptr [EAX + 0x20],ECX
        MOV dword ptr [EAX + 0x1c],ECX
        MOV dword ptr [EAX + 0x18],ECX
        MOV dword ptr [EAX + 0x14],ECX
        RET
    }
}

// NR2003.exe 0x005117BA, complete original field builder.
__declspec(naked) void __cdecl build_track_field_005117ba(const void*, void*, std::int32_t) {
    __asm {
        PUSH ECX
        MOV EAX,dword ptr [ESP + 0x8]
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x14]
        MOV ECX,dword ptr [EAX + 0x52]
        MOV EAX,dword ptr [ESP + 0x18]
        PUSH EDI
        MOV EBX,dword ptr [ECX + EAX*0x4 + -0x4]
        LEA EDX,[EAX + EAX*0x8]
        MOV EAX,dword ptr [EBX + 0xc]
        MOV ECX,dword ptr [EBX + 0x10]
        LEA EDI,[ESI + EDX*0x4 + 0x578]
        MOV EDX,dword ptr [EBX + 0x15]
        PUSH EDX
        MOV dword ptr [ESP + 0x18],EAX
        MOV dword ptr [ESP + 0x20],ECX
        CALL map_track_material_00579d60
        FLD dword ptr [ESP + 0x20]
        FSUB dword ptr [ESP + 0x18]
        MOV ECX,dword ptr [ESP + 0x18]
        MOV dword ptr [EDI],EAX
        MOV EAX,dword ptr [EBX + 0x19]
        MOV dword ptr [EDI + 0xc],ECX
        MOV dword ptr [EDI + 0x4],EAX
        ADD ESP,0x4
        FST dword ptr [EDI + 0x10]
        FMUL dword ptr [track_zero_006ea454]
        CMP dword ptr [ESI],0x1
        FADD dword ptr [ESP + 0x14]
        FSTP dword ptr [ESP + 0x14]
        JNZ L0051185a
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_zero_006ea454]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x40]
        FADDP st(1), st(0)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + 0x14]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_zero_006ea454]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x44]
        FADDP st(1), st(0)
        FSTP dword ptr [EDI + 0x18]
        JMP L00511899
    L0051185a:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x1c]
        FSINCOS
        FSTP dword ptr [ESP + 0xc]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x18]
        FMUL st(0), st(1)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + 0x14]
        FLD dword ptr [ESP + 0xc]
        FMUL st(0), st(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [EDI + 0x18]
        FSTP st(0)
    L00511899:
        FLD dword ptr [EDI + 0xc]
        FADD dword ptr [EDI + 0x10]
        CMP dword ptr [ESI],0x1
        FSTP dword ptr [ESP + 0x14]
        JNZ L005118d4
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x40]
        FADDP st(1), st(0)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + 0x1c]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x44]
        FADDP st(1), st(0)
        FSTP dword ptr [EDI + 0x20]
        JMP L0051190d
    L005118d4:
        FLD dword ptr [ESI + 0x50]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x1c]
        FSINCOS
        FSTP dword ptr [ESP + 0xc]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x18]
        FMUL st(0), st(1)
        FADD dword ptr [ESI + 0x30]
        FSTP dword ptr [EDI + 0x1c]
        FLD dword ptr [ESP + 0xc]
        FMUL st(0), st(1)
        FSUBR dword ptr [ESI + 0x34]
        FSTP dword ptr [EDI + 0x20]
        FSTP st(0)
    L0051190d:
        FLD dword ptr [EDI + 0x1c]
        FSUB dword ptr [EDI + 0x14]
        XOR EDX,EDX
        FSTP dword ptr [EDI + 0x1c]
        FLD dword ptr [EDI + 0x20]
        FSUB dword ptr [EDI + 0x18]
        FSTP dword ptr [EDI + 0x20]
        MOV DL,byte ptr [EBX + 0x14]
        MOV dword ptr [EDI + 0x8],EDX
        POP EDI
        POP ESI
        POP EBX
        POP ECX
        RET
    }
}

}

