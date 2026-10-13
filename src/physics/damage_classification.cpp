#include "damage_classification.h"
#include "mechanical_drag.h"
#include "model_damage_totals.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::physics {

float suspension_problem_slip_angle_adj = 0.15f;
float tire_problem_slip_angle_adj = 0.15f;
static const double angle_scale = 1.2732395447359333;
static const float one = 1.0f;
static const float severe = 0.7f;
static const float step = 0.33f;
static const float combined_limit = 0.6f;
static const float field_limit = 0.9f;
static const float grip_limit = 0.75f;
static const float drag_limit = 0.0022686f;
static const float light_field_limit = 0.15f;
static const float light_combined_limit = 0.3f;
static const float light_drag_limit = 0.0007562f;
static const float minimum_grip = 0.25f;

// NR2003.exe 0x0051f8d0. See docs/physics.md.
__declspec(naked) float __cdecl damage_slip_grip_0051f8d0(void* car) {
    __asm {
        mov eax,dword ptr [esp + 04h]
        mov ecx,03f800000h
        fld dword ptr [eax + 0197eh]
        fmul double ptr angle_scale
        mov edx,dword ptr [eax + 01d1ah]
        mov dword ptr [eax + 01d56h],ecx
        cmp edx,ecx
        fstp dword ptr [esp + 04h]
        fld dword ptr [eax + 01cfah]
        fmul dword ptr [eax + 01a86h]
        jz loc_0051f91b
        fld dword ptr suspension_problem_slip_angle_adj
        fmul dword ptr [esp + 04h]
        fadd dword ptr [eax + 01d1ah]
        fstp dword ptr [eax + 01d56h]
    loc_0051f91b:
        cmp dword ptr [eax + 01d1eh],ecx
        jz loc_0051f93f
        fld dword ptr suspension_problem_slip_angle_adj
        fmul dword ptr [esp + 04h]
        fsubr dword ptr [eax + 01d1eh]
        fmul dword ptr [eax + 01d56h]
        fstp dword ptr [eax + 01d56h]
    loc_0051f93f:
        cmp dword ptr [eax + 01cfeh],ecx
        jz loc_0051f963
        fld dword ptr tire_problem_slip_angle_adj
        fmul dword ptr [esp + 04h]
        fadd dword ptr [eax + 01cfeh]
        fmul dword ptr [eax + 01d56h]
        fstp dword ptr [eax + 01d56h]
    loc_0051f963:
        cmp dword ptr [eax + 01d02h],ecx
        jz loc_0051f987
        fld dword ptr tire_problem_slip_angle_adj
        fmul dword ptr [esp + 04h]
        fsubr dword ptr [eax + 01d02h]
        fmul dword ptr [eax + 01d56h]
        fstp dword ptr [eax + 01d56h]
    loc_0051f987:
        fmul dword ptr [eax + 01d56h]
        fcom dword ptr minimum_grip
        fnstsw ax
        test ah,05h
        jp loc_0051f9a2
        fstp st(0)
        fld dword ptr minimum_grip
    loc_0051f9a2:
        ret
    }
}

// NR2003.exe 0x00548420. See docs/physics.md.
__declspec(naked) unsigned __cdecl damage_flag_00548420(const void* damage) {
    __asm {
        mov eax,dword ptr [esp + 04h]
        mov eax,dword ptr [eax + 0ch]
        shr eax,01ch
        and eax,01h
        ret
    }
}

// NR2003.exe 0x0052fad0. See docs/physics.md.
__declspec(naked) void __fastcall classify_damage_0052fad0(void* car) {
    __asm {
        sub esp,024h
        push ebx
        push esi
        push edi
        mov edi,ecx
        mov eax,dword ptr [edi + 05b2h]
        push eax
        call get_model_damage_00567610
        mov esi,eax
        mov dword ptr [edi + 01b33h],00h
        add esp,04h
        mov eax,dword ptr [esi + 058h]
        mov ecx,dword ptr [esi + 060h]
        mov edx,dword ptr [esi + 05ch]
        mov dword ptr [esp + 0ch],eax
        mov eax,dword ptr [esi + 054h]
        mov dword ptr [esp + 01ch],ecx
        mov ecx,dword ptr [esi + 04ch]
        mov dword ptr [esp + 024h],eax
        mov eax,dword ptr [esi + 0ch]
        mov dword ptr [esp + 028h],ecx
        mov ecx,eax
        mov dword ptr [esp + 020h],edx
        mov edx,dword ptr [esi + 050h]
        shr ecx,01dh
        test cl,01h
        mov dword ptr [esp + 02ch],edx
        jnz loc_0052fb35
        shr eax,01eh
        test al,01h
        jnz loc_0052fb35
        xor bl,bl
        jmp loc_0052fb37
    loc_0052fb35:
        mov bl,01h
    loc_0052fb37:
        fld dword ptr [esi + 048h]
        fsubr dword ptr one
        fld dword ptr [esi + 044h]
        fsubr dword ptr one
        mov ax,word ptr [esi]
        fmulp st(1), st(0)
        fld dword ptr [esi + 040h]
        fsubr dword ptr one
        mov edx,eax
        mov ecx,eax
        shr edx,0ch
        fmulp st(1), st(0)
        fld dword ptr [esi + 03ch]
        fsubr dword ptr one
        and edx,03h
        mov dword ptr [esp + 014h],edx
        xor edx,edx
        fmulp st(1), st(0)
        shr ecx,0ah
        and ecx,03h
        mov dl,ah
        fsubr dword ptr one
        and edx,03h
        shr al,06h
        fstp dword ptr [esp + 018h]
        fild dword ptr [esp + 014h]
        mov dword ptr [esp + 014h],ecx
        and eax,03h
        fmul dword ptr step
        fsubr dword ptr one
        fild dword ptr [esp + 014h]
        mov dword ptr [esp + 014h],edx
        fmul dword ptr step
        fsubr dword ptr one
        fmulp st(1), st(0)
        fild dword ptr [esp + 014h]
        mov dword ptr [esp + 014h],eax
        mov ax,word ptr [esi + 02h]
        mov cl,al
        mov dl,al
        fmul dword ptr step
        shr cl,06h
        and ecx,03h
        fsubr dword ptr one
        mov dword ptr [esp + 010h],ecx
        mov cl,al
        shr dl,04h
        fmulp st(1), st(0)
        fild dword ptr [esp + 014h]
        and edx,03h
        shr cl,02h
        fmul dword ptr step
        and ecx,03h
        fsubr dword ptr one
        fmulp st(1), st(0)
        fsubr dword ptr one
        fstp dword ptr [esp + 014h]
        fild dword ptr [esp + 010h]
        mov dword ptr [esp + 010h],edx
        fmul dword ptr step
        fsubr dword ptr one
        fild dword ptr [esp + 010h]
        fmul dword ptr step
        fsubr dword ptr one
        fmulp st(1), st(0)
        mov dword ptr [esp + 010h],ecx
        and eax,03h
        fild dword ptr [esp + 010h]
        mov dword ptr [esp + 010h],eax
        push edi
        fmul dword ptr step
        fsubr dword ptr one
        fmulp st(1), st(0)
        fild dword ptr [esp + 014h]
        fmul dword ptr step
        fsubr dword ptr one
        fmulp st(1), st(0)
        fsubr dword ptr one
        fstp dword ptr [esp + 014h]
        call damage_slip_grip_0051f8d0
        add esp,04h
        mov ecx,edi
        fstp st(0)
        call compute_mechanical_drag
        fld dword ptr [esp + 0ch]
        fcomp dword ptr severe
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 010h]
        fcomp dword ptr severe
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 014h]
        fcomp dword ptr severe
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 018h]
        fcomp dword ptr combined_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 01ch]
        fcomp dword ptr field_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 020h]
        fcomp dword ptr field_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 024h]
        fcomp dword ptr field_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 028h]
        fcomp dword ptr field_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [esp + 02ch]
        fcomp dword ptr field_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fd5f
        fld dword ptr [edi + 01d56h]
        fcomp dword ptr grip_limit
        fnstsw ax
        test ah,05h
        jnp loc_0052fd5f
        fld dword ptr [edi + 01d52h]
        fcomp dword ptr drag_limit
        fnstsw ax
        and eax,04100h
        jnz loc_0052fd69
    loc_0052fd5f:
        mov dword ptr [edi + 01b33h],02h
    loc_0052fd69:
        cmp dword ptr [edi + 01b33h],01h
        jge loc_0052fe33
        fld dword ptr [esp + 0ch]
        fcomp dword ptr light_field_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fe29
        fld dword ptr [esp + 010h]
        fcomp dword ptr light_combined_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fe29
        fld dword ptr [esp + 014h]
        fcomp dword ptr light_combined_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fe29
        fld dword ptr [esp + 018h]
        fcomp dword ptr light_combined_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fe29
        test bl,bl
        jnz loc_0052fe29
        fld dword ptr [esp + 01ch]
        fcomp dword ptr light_combined_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fe29
        fld dword ptr [esp + 020h]
        fcomp dword ptr combined_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fe29
        fld dword ptr [edi + 01d56h]
        fcomp dword ptr field_limit
        fnstsw ax
        test ah,05h
        jnp loc_0052fe29
        fld dword ptr [edi + 01d52h]
        fcomp dword ptr light_drag_limit
        fnstsw ax
        and eax,04100h
        jz loc_0052fe29
        push esi
        call damage_flag_00548420
        add esp,04h
        test al,al
        jz loc_0052fe33
    loc_0052fe29:
        mov dword ptr [edi + 01b33h],01h
    loc_0052fe33:
        pop edi
        pop esi
        pop ebx
        add esp,024h
        ret
    }
}

}

