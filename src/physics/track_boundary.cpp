#include "track_coordinates.h"

namespace nr::physics {

// NR2003.exe 0x005195D0 through 0x00519616.
__declspec(naked) std::uint32_t __fastcall track_boundary_nonnegative_005195d0(
    TrackBoundary*, float, float, float, float) {
    __asm {
        MOV EAX,dword ptr [ECX + 0x8]
        TEST EAX,EAX
        JZ L005195ef
        FLD dword ptr [ESP + 0xc]
        FSUB dword ptr [ECX + 0x14]
        FMUL dword ptr [ECX + 0x20]
        FLD dword ptr [ESP + 0x10]
        FSUB dword ptr [ECX + 0x18]
        FMUL dword ptr [ECX + 0x1c]
        FSUBP st(1), st(0)
        JMP L005195fd
    L005195ef:
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [ECX + 0x10]
        FADD dword ptr [ECX + 0xc]
        FSUB dword ptr [ESP + 0x8]
    L005195fd:
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        AND EAX,0x100
        JNZ L00519614
        MOV EAX,0x1
        RET 0x10
    L00519614:
        XOR EAX,EAX
        RET 0x10
    }
}

}

