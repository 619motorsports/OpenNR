#include "track_surface_population.h"
#include "track_fields.h"

namespace nr::physics {
using nr2003::core::seed_random_005f5650;
using nr2003::core::random_integer_005f5670;
using nr2003::core::random_normal_005f56e0;

// NR2003.exe 0x005103A0, complete original body.
__declspec(naked) void __cdecl surface_random_offset_005103a0(float) {
    __asm {
        PUSH ECX
        FLD dword ptr [ESP + 0x8]
        FCOMP dword ptr [surface_milli_006ea67c]
        FNSTSW AX
        TEST AH,0x5
        JP L005103ba
        MOV dword ptr [ESP + 0x8],0x3a83126f
    L005103ba:
        FLD dword ptr [surface_lengths_00ba71c4]
        FCOMP dword ptr [surface_milli_006ea67c]
        FNSTSW AX
        TEST AH,0x5
        JP L005103e4
        PUSH 0x0
        MOV dword ptr [ESP + 0xc],0x0
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L005103e4:
        FLD dword ptr [ESP + 0x8]
        FCOMP dword ptr [surface_lengths_00ba71c4]
        FNSTSW AX
        TEST AH,0x41
        JP L00510418
        FLD dword ptr [ESP + 0x8]
        FDIV dword ptr [surface_lengths_00ba71c4]
        PUSH 0x0
        FMUL dword ptr [surface_amplitudes_00bad900]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L00510418:
        FLD dword ptr [surface_lengths_00ba71c4 + 0x4]
        FSUB dword ptr [surface_lengths_00ba71c4]
        _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
        FCOMP dword ptr [surface_epsilon_006f4618]
        FLD dword ptr [ESP + 0x8]
        FNSTSW AX
        TEST AH,0x41
        JP L00510458
        FDIV dword ptr [surface_lengths_00ba71c4]
        PUSH 0x0
        FMUL dword ptr [surface_amplitudes_00bad900]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L00510458:
        FCOMP dword ptr [surface_lengths_00ba71c4 + 0x4]
        FNSTSW AX
        TEST AH,0x5
        JP L0051049a
        FLD dword ptr [ESP + 0x8]
        FSUB dword ptr [surface_lengths_00ba71c4]
        PUSH 0x0
        FDIV dword ptr [ESP + 0x4]
        FLD dword ptr [surface_amplitudes_00bad900 + 0x4]
        FSUB dword ptr [surface_amplitudes_00bad900]
        FMULP st(1), st(0)
        FADD dword ptr [surface_amplitudes_00bad900]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L0051049a:
        FLD dword ptr [surface_lengths_00ba71c4 + 0x8]
        FSUB dword ptr [surface_lengths_00ba71c4 + 0x4]
        _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
        FCOMP dword ptr [surface_epsilon_006f4618]
        FLD dword ptr [ESP + 0x8]
        FNSTSW AX
        TEST AH,0x41
        JP L005104da
        FDIV dword ptr [surface_lengths_00ba71c4 + 0x4]
        PUSH 0x0
        FMUL dword ptr [surface_amplitudes_00bad900 + 0x4]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L005104da:
        FCOMP dword ptr [surface_lengths_00ba71c4 + 0x8]
        FNSTSW AX
        TEST AH,0x5
        JP L0051051c
        FLD dword ptr [ESP + 0x8]
        FSUB dword ptr [surface_lengths_00ba71c4 + 0x4]
        PUSH 0x0
        FDIV dword ptr [ESP + 0x4]
        FLD dword ptr [surface_amplitudes_00bad900 + 0x8]
        FSUB dword ptr [surface_amplitudes_00bad900 + 0x4]
        FMULP st(1), st(0)
        FADD dword ptr [surface_amplitudes_00bad900 + 0x4]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L0051051c:
        FLD dword ptr [surface_lengths_00ba71c4 + 0xc]
        FSUB dword ptr [surface_lengths_00ba71c4 + 0x8]
        _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
        FCOMP dword ptr [surface_epsilon_006f4618]
        FLD dword ptr [ESP + 0x8]
        FNSTSW AX
        TEST AH,0x41
        JP L0051055c
        FDIV dword ptr [surface_lengths_00ba71c4 + 0x8]
        PUSH 0x0
        FMUL dword ptr [surface_amplitudes_00bad900 + 0x8]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L0051055c:
        FCOMP dword ptr [surface_lengths_00ba71c4 + 0xc]
        FLD dword ptr [ESP + 0x8]
        FNSTSW AX
        TEST AH,0x5
        JP L0051059e
        FSUB dword ptr [surface_lengths_00ba71c4 + 0x8]
        PUSH 0x0
        FDIV dword ptr [ESP + 0x4]
        FLD dword ptr [surface_amplitudes_00bad900 + 0xc]
        FSUB dword ptr [surface_amplitudes_00bad900 + 0x8]
        FMULP st(1), st(0)
        FADD dword ptr [surface_amplitudes_00bad900 + 0x8]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    L0051059e:
        FDIV dword ptr [surface_lengths_00ba71c4 + 0xc]
        PUSH 0x0
        FMUL dword ptr [surface_amplitudes_00bad900 + 0xc]
        FSTP dword ptr [ESP + 0xc]
        CALL random_normal_005f56e0
        FMUL dword ptr [ESP + 0xc]
        ADD ESP,0x8
        RET
    }
}

}
