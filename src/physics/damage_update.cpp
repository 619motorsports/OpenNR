#include "damage_update.h"
#include "mechanical_drag.h"
#include "suspension_condition.h"
#include "tire_condition.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {

float tire_cond_decel_scaling = 0.3f;
float suspension_cond_decel_scaling = 0.5f;
float damage_scale_00bef700 = 0.0f;
static const float one = 1.0f;
static const float zero = 0.0f;

// NR2003.exe 0x00547ec0.
__declspec(naked) float __cdecl get_damage_scale_00547ec0() {
    __asm {
        fld damage_scale_00bef700
        ret
    }
}

// NR2003.exe 0x0052eea0. The model-total dependency remains unresolved.
__declspec(naked) void __fastcall update_damage(void* car) {
    __asm {
        push esi
        mov esi, ecx
        call compute_tire_condition
        mov ecx, esi
        call compute_suspension_condition
        mov ecx, esi
        call compute_mechanical_drag
        mov al, byte ptr [esi + 01d9ah]
        test al, al
        je enabled
        fld zero
        jmp store_condition
    enabled:
        fld one
        fsub dword ptr [esi + 01d86h]
        fld one
        fsub dword ptr [esi + 01d82h]
        fmulp st(1), st(0)
    store_condition:
        fstp dword ptr [esi + 01d36h]
        fld one
        fsub dword ptr [esi + 01d96h]
        fld one
        fsub dword ptr [esi + 01d82h]
        lea eax, [esi + 01d5eh]
        lea ecx, [esi + 01d5ah]
        push eax
        push ecx
        fmul dword ptr [esi + 01d1eh]
        push esi
        fmul dword ptr [esi + 01d1ah]
        fmul dword ptr [esi + 01d02h]
        fmul dword ptr [esi + 01cfeh]
        fmul st(0), st(1)
        fsubr one
        fstp dword ptr [esi + 01d4ah]
        fld dword ptr [esi + 01d02h]
        fmul dword ptr [esi + 01cfeh]
        fsub one
        fmul tire_cond_decel_scaling
        fadd one
        fld dword ptr [esi + 01d22h]
        fsub one
        fmul suspension_cond_decel_scaling
        fadd one
        fmulp st(1), st(0)
        fmul st(0), st(1)
        fstp dword ptr [esi + 01d3eh]
        fstp st(0)
        call model_damage_totals_004101c0
        add esp, 12
        pop esi
        ret
    }
}

}
