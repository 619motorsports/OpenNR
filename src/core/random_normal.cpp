#include "random.h"
#include "physics/track_edges.h"

namespace nr2003::core {
using nr::physics::track_edge_constant_006ea668;

// NR2003.exe 0x005F56E0, complete original body.
__declspec(naked) void __cdecl random_normal_005f56e0(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0xfffffff8
        SUB ESP,0x8
        MOV EDX,dword ptr [EBP + 0x8]
        JMP L005f56f0
    L005f56ee:
        FSTP st(0)
    L005f56f0:
        PUSH EDX
        CALL random_uniform_005f56b0
        FSTP qword ptr [ESP + 0x4]
        PUSH EDX
        CALL random_uniform_005f56b0
        FSUB qword ptr [track_edge_constant_006ea668]
        ADD ESP,0x8
        // Preserve the original zero-displacement encoding.
        _emit 0xdc
        _emit 0x74
        _emit 0x24
        _emit 0x00
        FMUL qword ptr [random_normal_scale_006f8b80]
        FLD st(0)
        FMUL st(0), st(1)
        // Preserve the original zero-displacement encoding.
        _emit 0xdd
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FMUL qword ptr [random_acceptance_scale_006f8b78]
        FSUBR qword ptr [random_five_006ed050]
        FLD st(1)
        FCOMPP
        FNSTSW AX
        AND EAX,0x4100
        JNZ L005f5753
        FLDLN2
        // Preserve the original zero-displacement encoding.
        _emit 0xdd
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FYL2X
        FMUL qword ptr [random_negative_four_006f8b70]
        FXCH st(1)
        FCOMPP
        FNSTSW AX
        AND EAX,0x4100
        JZ L005f56ee
        MOV ESP,EBP
        POP EBP
        RET
    L005f5753:
        FSTP st(0)
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}

