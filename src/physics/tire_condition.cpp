#include "tire_condition.h"
#include "../core/crt_pow.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86 inline assembly.
#endif

using nr2003::core::crt_x87_pow_006c5c40;

namespace nr::physics {

float track_tire_wear_loss = 0.2f;
float track_tire_wear_exp = 1.0f;
static const float one = 1.0f;
static const float zero = 0.0f;
static const float quarter = 0.25f;

// Main 005100A0 and 005100B0 read the current tuning values.
__declspec(noinline) float __cdecl get_tire_wear_loss() {
    return static_cast<const volatile float&>(track_tire_wear_loss);
}

__declspec(noinline) float __cdecl get_tire_wear_exp() {
    return static_cast<const volatile float&>(track_tire_wear_exp);
}

// NR2003.exe 0x0054ef10, with the original recovered power intrinsic.
__declspec(naked) float __cdecl tire_wear_grip(float wear) {
    __asm {
        sub esp, 8
        fld dword ptr [esp + 12]
        fstp qword ptr [esp]
        call get_tire_wear_exp
        fld qword ptr [esp]
        fxch st(1)
        call crt_x87_pow_006c5c40
        fstp dword ptr [esp + 12]
        call get_tire_wear_loss
        fmul dword ptr [esp + 12]
        fsubr one
        add esp, 8
        ret
    }
}

// NR2003.exe 0x0052ef90.
void __fastcall compute_tire_condition(void* car) {
    float wear;
    __asm {
        mov esi, car
        fld dword ptr [esi + 01cbah]
        fadd dword ptr [esi + 01cb6h]
        fadd dword ptr [esi + 01cb2h]
        fadd dword ptr [esi + 01caeh]
        fmul quarter
        fst wear
        fcomp zero
        fnstsw ax
        test ah, 5
        jp nonnegative
        mov wear, 0
    nonnegative:
        mov eax, wear
        push eax
        call tire_wear_grip
        fstp dword ptr [esi + 01cfah]
        fld dword ptr [esi + 01d62h]
        fmul dword ptr [esi + 01d6ah]
        add esp, 4
        fstp dword ptr [esi + 01cfeh]
        fld dword ptr [esi + 01d66h]
        fmul dword ptr [esi + 01d6eh]
        fstp dword ptr [esi + 01d02h]
        fld dword ptr [esi + 01d6eh]
        fmul dword ptr [esi + 01d6ah]
        fstp dword ptr [esi + 01d06h]
    }
}

}
