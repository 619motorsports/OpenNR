#include "mechanical_drag.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {

float suspension_mechanical_drag_coeff = 0.12408f;
float tire_failure_mechanical_drag_coeff = 0.12408f;

static const float surface_drag[] = {
    0.0025f, 0.0025f, 0.0025f, 0.0025f, 0.0025f, 0.04f, 0.02f, 0.3f, 0.3f, 0.01f,
    0.01f, 0.1f, 0.06f, 0.03f, 0.04f, 0.04f, 0.01f, 0.01f, 0.02f, 0.02f
};
static const float surface_speed_drag[] = {
    7e-7f, 7e-7f, 7e-7f, 1e-6f, 7e-7f, 4e-6f, 2e-6f, 1.5e-5f, 1.5e-5f, 3e-5f,
    1e-6f, 1e-5f, 6e-6f, 3e-6f, 4e-6f, 4e-6f, 1e-6f, 1e-6f, 2e-6f, 2e-6f
};
static const float one = 1.0f;
static const float base_drag = 7.56199952e-5f;
static const float limit_factor = 0.7f;

// NR2003.exe 0x0052f0a0. The x87 instructions preserve intermediate precision.
void __fastcall compute_mechanical_drag(void* car) {
    float speed;
    float speed_squared_drag;
    float limit;
    __asm {
        mov esi, car
        mov edx, 4
        mov dword ptr [esi + 01d4eh], 0
        lea eax, [esi + 01d62h]
        mov ecx, edx
    wheel_loop:
        cmp dword ptr [eax - 078h], edx
        jne suspension
        fld dword ptr [eax]
        fsub one
        fadd one
        fmul tire_failure_mechanical_drag_coeff
        fadd dword ptr [esi + 01d4eh]
        fstp dword ptr [esi + 01d4eh]
    suspension:
        cmp dword ptr [eax - 058h], 0
        je next_wheel
        fld dword ptr [eax + 010h]
        fsub one
        fadd one
        fmul suspension_mechanical_drag_coeff
        fadd dword ptr [esi + 01d4eh]
        fstp dword ptr [esi + 01d4eh]
    next_wheel:
        add eax, edx
        dec ecx
        jne wheel_loop
        mov eax, [esi + 01d4eh]
        mov [esi + 01d52h], eax
        mov eax, [esi + 05aeh]
        test eax, eax
        jz default_surface
        mov ecx, [eax + 04ch]
        mov edx, [eax + 044h]
        mov speed, edx
        jmp surface_value
    default_surface:
        mov ecx, 1
        mov speed, 0
    surface_value:
        fld dword ptr surface_speed_drag[ecx * 4]
        fmul speed
        fmul speed
        fstp speed_squared_drag
        fld dword ptr surface_drag[ecx * 4]
        fadd speed_squared_drag
        fdiv dword ptr [esi + 01af6h]
        fmul dword ptr [esi + 01ad2h]
        fadd dword ptr [esi + 01d4eh]
        fadd base_drag
        fst dword ptr [esi + 01d4eh]
        fld dword ptr [esi + 01972h]
        fmul limit_factor
        fstp limit
        fcomp limit
        fnstsw ax
        and eax, 04100h
        jne finished
        mov eax, limit
        mov [esi + 01d4eh], eax
    finished:
    }
}

}
