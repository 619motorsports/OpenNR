#include "track_links.h"

namespace nr::physics {

// NR2003.exe 0x00519540, complete original body.
__declspec(naked) void __fastcall calculate_track_point_00519540(const void*, void*, float, float, float*, float*) {
    __asm {
        MOV EAX,dword ptr [ECX]
        SUB ESP,0x8
        FLD dword ptr [ESP + 0xc]
        CMP EAX,0x1
        JNZ link_00519588
        FMUL dword ptr [ECX + 0x44]
        MOV EAX,dword ptr [ESP + 0x14]
        FMUL dword ptr [ECX + 0x8]
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [ECX + 0x40]
        FADDP ST(1),ST(0)
        FADD dword ptr [ECX + 0x30]
        FSTP dword ptr [EAX]
        FLD dword ptr [ESP + 0xc]
        FMUL dword ptr [ECX + 0x40]
        FMUL dword ptr [ECX + 0x8]
        FSUBR dword ptr [ECX + 0x34]
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [ECX + 0x44]
        MOV ECX,dword ptr [ESP + 0x18]
        FADDP ST(1),ST(0)
        FSTP dword ptr [ECX]
        ADD ESP,0x8
        RET 0x10
    link_00519588:
        FMUL dword ptr [ECX + 0x50]
        FADD dword ptr [ECX + 0x4c]
        FSTP dword ptr [ESP + 0xc]
        FLD dword ptr [ESP + 0xc]
        FSINCOS
        FSTP dword ptr [ESP + 0x4]
        // Keep the original zero-displacement encoding: FSTP dword ptr [ESP].
        _emit 0xd9
        _emit 0x5c
        _emit 0x24
        _emit 0x00
        FLD dword ptr [ECX + 0x44]
        FSUB dword ptr [ESP + 0x10]
        // Keep the original zero-displacement encoding: FLD dword ptr [ESP].
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        MOV EDX,dword ptr [ESP + 0x14]
        MOV EAX,dword ptr [ESP + 0x18]
        FMUL ST(0),ST(1)
        FADD dword ptr [ECX + 0x30]
        FSTP dword ptr [EDX]
        FLD dword ptr [ESP + 0x4]
        FMUL ST(0),ST(1)
        FSUBR dword ptr [ECX + 0x34]
        FSTP dword ptr [EAX]
        FSTP ST(0)
        ADD ESP,0x8
        RET 0x10
    }
}

// NR2003.exe 0x005F6A70, complete original body.
__declspec(naked) void __cdecl normalize_track_vector_005f6a70(float*) {
    __asm {
        MOV ECX,dword ptr [ESP + 0x4]
        FLD dword ptr [ECX + 0x8]
        FLD dword ptr [ECX + 0x4]
        FLD dword ptr [ECX]
        FLD ST(0)
        FMUL ST(0),ST(1)
        FLD ST(2)
        FMUL ST(0),ST(3)
        FADDP ST(1),ST(0)
        FLD ST(3)
        FMUL ST(0),ST(4)
        FADDP ST(1),ST(0)
        FSQRT
        FSTP ST(3)
        FSTP ST(0)
        FSTP ST(0)
        FLD ST(0)
        FABS
        FLD dword ptr [track_link_constant_006f8b88]
        FCOMPP
        FNSTSW AX
        AND EAX,0x4100
        JNZ link_005f6aba
        XOR EAX,EAX
        MOV dword ptr [ECX],0x3f800000
        FSTP ST(0)
        MOV dword ptr [ECX + 0x4],EAX
        MOV dword ptr [ECX + 0x8],EAX
        RET
    link_005f6aba:
        FDIVR dword ptr [track_one_006e97d8]
        FLD ST(0)
        FMUL dword ptr [ECX]
        FSTP dword ptr [ECX]
        FLD ST(0)
        FMUL dword ptr [ECX + 0x4]
        FSTP dword ptr [ECX + 0x4]
        FMUL dword ptr [ECX + 0x8]
        FSTP dword ptr [ECX + 0x8]
        RET
    }
}

}

