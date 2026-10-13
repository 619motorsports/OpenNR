#include "suspension_condition.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {

float suspension_problem_pitch_adj_coeff = 0.15f;
float suspension_problem_roll_adj_coeff = 0.15f;
static const float one = 1.0f;

// NR2003.exe 0x0052f020. Products remain in the x87 stack after float stores.
void __fastcall compute_suspension_condition(void* car) {
    __asm {
        mov ecx, car
        fld dword ptr [ecx + 01d72h]
        fmul dword ptr [ecx + 01d7ah]
        fst dword ptr [ecx + 01d1ah]
        fld dword ptr [ecx + 01d76h]
        fmul dword ptr [ecx + 01d7eh]
        fstp dword ptr [ecx + 01d1eh]
        fld dword ptr [ecx + 01d7eh]
        fmul dword ptr [ecx + 01d7ah]
        fstp dword ptr [ecx + 01d26h]
        fld dword ptr [ecx + 01d76h]
        fmul dword ptr [ecx + 01d72h]
        fst dword ptr [ecx + 01d22h]
        fld one
        fsub st(0), st(1)
        fmul suspension_problem_pitch_adj_coeff
        fstp dword ptr [ecx + 018e6h]
        fstp st(0)
        fld one
        fsub st(0), st(1)
        fmul suspension_problem_roll_adj_coeff
        fstp dword ptr [ecx + 018eah]
        fstp st(0)
    }
}

}
