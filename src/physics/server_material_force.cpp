#include "model_material_force.h"

#include "core/model_frame_lookups.h"
#include "core/session_model_geometry.h"

#if !defined(__clang__) || !defined(_M_IX86) || !defined(NR2003_EXTENDED_X87)
#error Server material force requires the Clang i686 x87 profile.
#endif
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::server {
extern const std::uint32_t material_force_cap_006f5614;
extern const std::uint32_t material_force_quarter_006e950c;

// The data definitions follow the asm so these are memory operands.

// 00579A20..00579C29. Main 00579F10 has the same instruction bytes except
// for the three absolute operands, and its relative calls select Main lanes.
// Keep Server's native stack homes: the normal term is rounded for Y/Z but
// not X, and the second comparison/divide use the unsigned, capped limit.
__declspec(naked) long double __cdecl solve_material_force_00579a20(
    void*, void*, void*, std::uint32_t, std::uint32_t, float,
    const void*, const void*, const void*, float, float, std::uint32_t, float, float) {
    __asm {
        sub esp, 1ch
        fld dword ptr [esp + 54h]
        fmul dword ptr [esp + 54h]
        mov eax, [esp + 24h]
        push ebx
        push esi
        mov esi, [esp + 38h]
        push edi
        mov edi, [esp + 38h]
        fstp dword ptr [esp + 0ch]
        push esi
        push edi
        mov dword ptr [eax], 0
        call model_frame_channel_00579990
        fmul dword ptr [esp + 14h]
        push esi
        push edi
        fmul dword ptr [esp + 68h]
        call model_frame_channel_005799b0
        fmul dword ptr [esp + 60h]
        mov eax, [esp + 54h]
        mov ecx, [esp + 3ch]
        push esi
        push edi
        fmul dword ptr [esp + 78h]
        faddp st(1), st(0)
        fst dword ptr [esp + 48h]
        fmul dword ptr [eax]
        fstp dword ptr [ecx]
        fld dword ptr [esp + 48h]
        fmul dword ptr [eax + 4]
        fstp dword ptr [ecx + 4]
        fld dword ptr [esp + 48h]
        fmul dword ptr [eax + 8]
        fstp dword ptr [ecx + 8]
        call model_frame_channel_00579990
        fmul dword ptr [esp + 24h]
        mov eax, [esp + 64h]
        push esi
        push edi
        fmul dword ptr [esp + 7ch]
        fld st(0)
        fmul dword ptr [eax]
        fstp dword ptr [esp + 30h]
        fld st(0)
        fmul dword ptr [eax + 4]
        fstp dword ptr [esp + 34h]
        fmul dword ptr [eax + 8]
        fstp dword ptr [esp + 38h]
        call model_frame_channel_005799b0
        fmul dword ptr [esp + 74h]
        mov eax, [esp + 68h]
        lea ecx, [esp + 3ch]
        lea edx, [esp + 30h]
        add esp, 20h
        fmul dword ptr [esp + 60h]
        mov [esp + 60h], ecx
        mov [esp + 3ch], edx
        fld st(0)
        fmul dword ptr [eax]
        fstp dword ptr [esp + 1ch]
        fld st(0)
        fmul dword ptr [eax + 4]
        fstp dword ptr [esp + 20h]
        fmul dword ptr [eax + 8]
        lea eax, [esp + 10h]
        mov [esp + 38h], eax
        fstp dword ptr [esp + 24h]
        mov eax, [esp + 38h]
        mov ebx, [esp + 3ch]
        mov ecx, [esp + 60h]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
        fld dword ptr [esp + 18h]
        fmul dword ptr [esp + 18h]
        fld dword ptr [esp + 14h]
        fmul dword ptr [esp + 14h]
        faddp st(1), st(0)
        fld dword ptr [esp + 10h]
        fmul dword ptr [esp + 10h]
        faddp st(1), st(0)
        fsqrt
        fstp dword ptr [esp + 3ch]
        fld dword ptr [esp + 30h]
        fmul dword ptr [esp + 40h]
        fstp dword ptr [esp + 60h]
        mov eax, [esp + 60h]
        and eax, 7fffffffh
        mov [esp + 38h], eax
        fld dword ptr [esp + 38h]
        fcomp dword ptr [material_force_cap_006f5614]
        mov ecx, [esp + 38h]
        mov [esp + 60h], ecx
        fnstsw ax
        and eax, 4100h
        jne load_unit_scale
        mov dword ptr [esp + 60h], 471c4000h
    load_unit_scale:
        fld dword ptr [session_one_006e87d8]
        fld dword ptr [esp + 3ch]
        fcomp dword ptr [esp + 60h]
        fnstsw ax
        and eax, 4100h
        jne write_response
        fstp st(0)
        fld dword ptr [esp + 60h]
        fdiv dword ptr [esp + 3ch]
        mov edx, [esp + 60h]
        mov [esp + 3ch], edx
        fld dword ptr [esp + 10h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 10h]
        fld dword ptr [esp + 14h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 14h]
        fld dword ptr [esp + 18h]
        fmul st(0), st(1)
        fstp dword ptr [esp + 18h]
    write_response:
        fmul dword ptr [esp + 0ch]
        mov eax, [esp + 34h]
        lea ecx, [esp + 10h]
        mov [esp + 60h], ecx
        fmul dword ptr [esp + 5ch]
        fstp dword ptr [eax]
        mov eax, [esp + 2ch]
        mov ebx, [esp + 2ch]
        mov ecx, [esp + 60h]
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
        mov edx, [esp + 30h]
        mov [esp + 60h], edx
        mov eax, [esp + 60h]
        and eax, 7fffffffh
        mov [esp + 5ch], eax
        fld dword ptr [esp + 3ch]
        fmul dword ptr [material_force_quarter_006e950c]
        pop edi
        pop esi
        pop ebx
        fadd dword ptr [esp + 50h]
        add esp, 1ch
        ret
    }
}

const std::uint32_t material_force_cap_006f5614 = 0x471c4000;
const std::uint32_t material_force_quarter_006e950c = 0x3e800000;
} // namespace nr2003::server
