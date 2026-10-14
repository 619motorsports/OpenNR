#include "track_surface_population.h"
#include "track_fields.h"

namespace nr::physics {
using nr2003::core::seed_random_005f5650;
using nr2003::core::random_integer_005f5670;
using nr2003::core::random_normal_005f56e0;

// NR2003.exe 0x005102E0, complete original body.
__declspec(naked) void __cdecl midpoint_surface_sample_005102e0(float*, float*, float, float, float, float, float) {
    __asm {
        PUSH ECX
        FLD dword ptr [ESP + 0x10]
        FSUB dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [ESP + 0x20]
        PUSH EAX
        _emit 0xdc
        _emit 0xc0
        FADD dword ptr [ESP + 0x18]
        FADD dword ptr [ESP + 0x20]
        FSTP dword ptr [ESP + 0x4]
        FLD dword ptr [ESP + 0x1c]
        FSUB dword ptr [ESP + 0x14]
        FMUL dword ptr [track_field_three_006ea62c]
        FLD dword ptr [ESP + 0x18]
        _emit 0xdc
        _emit 0xc0
        FSUBP st(1), st(0)
        FSUB dword ptr [ESP + 0x20]
        FSTP dword ptr [ESP + 0x1c]
        CALL surface_random_offset_005103a0
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [surface_quarter_006ea50c]
        FLD dword ptr [ESP + 0x4]
        FMUL dword ptr [surface_eighth_006f4614]
        ADD ESP,0x4
        FADDP st(1), st(0)
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [track_half_006ea44c]
        FADDP st(1), st(0)
        FADD dword ptr [ESP + 0x10]
        FADDP st(1), st(0)
        FCOM dword ptr [surface_limit_006f45dc]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00510361
        FSTP st(0)
        FLD dword ptr [surface_limit_006f45dc]
    L00510361:
        FLD dword ptr [surface_limit_006f45dc]
        FCHS
        FSTP dword ptr [ESP + 0x10]
        FCOM dword ptr [ESP + 0x10]
        FNSTSW AX
        TEST AH,0x5
        JP L0051037e
        FSTP st(0)
        FLD dword ptr [ESP + 0x10]
    L0051037e:
        MOV ECX,dword ptr [ESP + 0x8]
        MOV EDX,dword ptr [ESP + 0xc]
        FSTP dword ptr [ECX]
        _emit 0xd9
        _emit 0x44
        _emit 0x24
        _emit 0x00
        FMUL dword ptr [surface_three_quarters_006ed6c8]
        FADD dword ptr [ESP + 0x18]
        FADD dword ptr [ESP + 0x14]
        FSTP dword ptr [EDX]
        POP ECX
        RET
    }
}

}
