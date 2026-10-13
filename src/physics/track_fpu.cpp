#include "track_initialization.h"

namespace nr::physics {

// NR2003.exe 0x0056772E, complete original body.
__declspec(naked) void __cdecl save_track_fpu_0056772e(TrackFpuState*, std::uint32_t, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x4
        PUSH EBX
        MOV EAX,dword ptr [EBP + 0x8]
        MOV EDX,dword ptr [EBP + 0xc]
        MOV EBX,dword ptr [EBP + 0x10]
        FNSAVE [EAX]
        AND EDX,0x3
        SHL EDX,0xa
        AND EBX,0x3
        SHL EBX,0x8
        OR EDX,EBX
        OR EDX,0x3f
        MOV word ptr [EBP + -0x4],DX
        FLDCW word ptr [EBP + -0x4]
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

// NR2003.exe 0x0056775D, complete original body.
__declspec(naked) void __cdecl restore_track_fpu_0056775d(const TrackFpuState*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,dword ptr [EBP + 0x8]
        FRSTOR [EAX]
        POP EBP
        RET
    }
}

}

