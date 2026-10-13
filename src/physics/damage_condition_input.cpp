#include "damage_condition_input.h"
#include "damage_update.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {

float tire_damage_condition_0074bc1c[4] = {1.0f, 0.95f, 0.87f, 0.7f};
std::uint32_t tire_damage_state_0074bc2c[4] = {0, 2, 4, 4};
float suspension_damage_condition_0074bc3c[4] = {1.0f, 0.98f, 0.93f, 0.85f};
std::uint32_t suspension_damage_state_0074bc4c[4] = {0, 2, 2, 4};
static const float zero = 0.0f;
static const float half = 0.5f;
static const float quarter = 0.25f;

__declspec(naked) void __fastcall apply_damage_conditions_0052e270(void*, void*, std::uint32_t, const void*) {
    __asm {
        push edi
        mov edi, [esp + 0ch]
        mov edx, ecx
        fld dword ptr [edi + 058h]
        fcom zero
        fst dword ptr [edx + 01d82h]
        fnstsw ax
        test ah, 044h
        jp first_nonzero
        fstp st(0)
        xor eax, eax
        jmp first_store
    first_nonzero:
        fcomp half
        fnstsw ax
        test ah, 5
        mov eax, 2
        jnp first_store
        mov eax, 4
    first_store:
        push ebx
        push esi
        mov [edx + 01d32h], eax
        xor ebx, ebx
        lea esi, [edx + 01d62h]
    tire_loop:
        mov ax, [edi + 2]
        mov cl, bl
        and eax, 0fffh
        add cl, cl
        shr eax, cl
        add esi, 4
        and eax, 3
        inc ebx
        cmp ebx, 4
        mov ecx, tire_damage_state_0074bc2c[eax * 4]
        mov [esi - 07ch], ecx
        mov eax, tire_damage_condition_0074bc1c[eax * 4]
        mov [esi - 4], eax
        jl tire_loop
        xor ebx, ebx
        lea esi, [edx + 01d72h]
    suspension_loop:
        mov ax, [edi]
        mov cl, bl
        shr eax, 6
        and eax, 0ffh
        add cl, cl
        shr eax, cl
        add esi, 4
        and eax, 3
        inc ebx
        cmp ebx, 4
        mov ecx, suspension_damage_state_0074bc4c[eax * 4]
        mov [esi - 06ch], ecx
        mov eax, suspension_damage_condition_0074bc3c[eax * 4]
        mov [esi - 4], eax
        jl suspension_loop
        fld dword ptr [edi + 05ch]
        fcom zero
        fst dword ptr [edx + 01d86h]
        pop esi
        pop ebx
        fnstsw ax
        test ah, 044h
        jp second_nonzero
        fstp st(0)
        xor ecx, ecx
        jmp second_store
    second_nonzero:
        fcomp half
        mov ecx, 2
        fnstsw ax
        test ah, 5
        jnp second_store
        mov ecx, 4
    second_store:
        mov [edx + 01d2ah], ecx
        fld dword ptr [edi + 054h]
        fcom zero
        fst dword ptr [edx + 01d8ah]
        fnstsw ax
        test ah, 044h
        jp third_nonzero
        fstp st(0)
        xor eax, eax
        jmp third_store
    third_nonzero:
        fcomp half
        fnstsw ax
        test ah, 5
        mov eax, 8
        jnp third_store
        mov eax, 0ch
    third_store:
        or ecx, eax
        mov [edx + 01d2ah], ecx
        mov eax, [edi + 0ch]
        shr eax, 01ch
        and al, 1
        mov [edx + 01d9ah], al
        jz disable_done
        or ecx, 4
        mov [edx + 01d2ah], ecx
    disable_done:
        test byte ptr [edi + 0fh], 1
        jz positive_done
        fld dword ptr [edi + 054h]
        fcomp zero
        fnstsw ax
        and eax, 04100h
        jnz positive_done
        mov eax, [edx + 01d2ah]
        or al, 010h
        mov [edx + 01d2ah], eax
    positive_done:
        mov eax, [edx + 01d2ah]
        test al, 4
        jz state_cleanup_done
        and al, 0fdh
        mov [edx + 01d2ah], eax
    state_cleanup_done:
        fld dword ptr [edi + 04ch]
        fcom zero
        fst dword ptr [edx + 01d8eh]
        fnstsw ax
        test ah, 044h
        jp fourth_nonzero
        fstp st(0)
        xor eax, eax
        jmp fourth_store
    fourth_nonzero:
        fcomp half
        fnstsw ax
        test ah, 5
        mov eax, 8
        jnp fourth_store
        mov eax, 0ch
    fourth_store:
        mov [edx + 01d42h], eax
        fld dword ptr [edi + 050h]
        fcom zero
        fst dword ptr [edx + 01d92h]
        fnstsw ax
        test ah, 044h
        jp fifth_nonzero
        fstp st(0)
        xor eax, eax
        jmp fifth_store
    fifth_nonzero:
        fcomp half
        fnstsw ax
        test ah, 5
        mov eax, 8
        jnp fifth_store
        mov eax, 0ch
    fifth_store:
        mov [edx + 01d46h], eax
        lea eax, [edi + 03ch]
        mov dword ptr [edx + 01d96h], 0
        mov ecx, 4
        pop edi
    damage_average:
        fld dword ptr [eax]
        fadd dword ptr [edx + 01d96h]
        add eax, 4
        dec ecx
        fstp dword ptr [edx + 01d96h]
        jnz damage_average
        fld dword ptr [edx + 01d96h]
        fmul quarter
        fcom zero
        fst dword ptr [edx + 01d96h]
        fnstsw ax
        test ah, 044h
        jp average_nonzero
        xor eax, eax
        mov ecx, edx
        fstp st(0)
        mov [edx + 01d3ah], eax
        call update_damage
        ret 8
    average_nonzero:
        fcomp half
        fnstsw ax
        test ah, 5
        mov eax, 2
        jnp average_store
        mov eax, 4
    average_store:
        mov ecx, edx
        mov [edx + 01d3ah], eax
        call update_damage
        ret 8
    }
}

}
