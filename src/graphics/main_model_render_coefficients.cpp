#include "main_model_render_preparation.h"
#include "menus/sound_bank_pcm.h"
#include "physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using menus::sound_bank_mix_threshold_006ef6d8;

// NR2003.exe 00556E30..005571DC. Material and row are captured before the first aliased output.
__declspec(noinline) void __cdecl update_model_render_surface_coefficients_00556e30(
    void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    void* volatile model = reinterpret_cast<void*>(incoming[0]);
    std::uint32_t volatile row = incoming[1];
    std::uint32_t volatile material = incoming[2];
    auto* material_output = reinterpret_cast<volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(model) + 0x120Bu + row * 4u);
    *material_output = material;
    std::uint16_t status;
    __asm {
        mov esi, material
        fld dword ptr [preparation_state_0074ca2c + esi * 4]
        fcomp dword ptr [preparation_state_00c014f0 + esi * 4]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) != 0) goto zero_level;
    __asm {
        mov esi, material
        fld dword ptr [preparation_state_0074ca1c + esi * 4]
        fcomp dword ptr [preparation_state_00c014e0 + esi * 4]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) != 0 || material == 0) goto zero_level;
    if (material > 4u) return;
    if (material == 1) {
        __asm {
            mov esi, material
            mov ebx, incoming
            fld dword ptr [ebx + 10h]
            fsub dword ptr [preparation_state_00c014e0 + esi * 4]
            fld dword ptr [preparation_state_0074ca1c + esi * 4]
            fsub dword ptr [preparation_state_00c014e0 + esi * 4]
            fdivp st(1), st(0)
            fmul dword ptr [preparation_state_0074ca04]
            fcom dword ptr [track_one_006e97d8]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            __asm {fstp st(0)
                fld dword ptr [track_one_006e97d8]}
        } else {
            __asm {fcom dword ptr [track_zero_006ea454]
                fnstsw ax
                mov status, ax}
            if ((status & 0x0500u) == 0x0100u) {
                __asm {fstp st(0)
                    fld dword ptr [track_zero_006ea454]}
            }
        }
        __asm {
            mov ebx, incoming
            mov esi, material
            fld dword ptr [track_one_006e97d8]
            fsub st(0), st(1)
            fmul dword ptr [ebx + 0Ch]
            fld st(1)
            fmul dword ptr [ebx + 10h]
            faddp st(1), st(0)
            fcom dword ptr [preparation_state_00c014f0 + esi * 4]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) != 0) {
            __asm {fstp st(0)
                fstp st(0)}
            goto zero_level;
        }
        __asm {
            mov esi, material
            mov ecx, model
            mov edx, row
            fsub dword ptr [preparation_state_00c014f0 + esi * 4]
            fld dword ptr [preparation_state_0074ca2c + esi * 4]
            fsub dword ptr [preparation_state_00c014f0 + esi * 4]
            fdivp st(1), st(0)
            fst dword ptr [ecx + edx * 4 + 11CBh]
            fcomp dword ptr [track_one_006e97d8]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11CBu + row * 4u) = 0x3F800000;
        }
        __asm {
            mov ecx, model
            mov edx, row
            fcom dword ptr [track_one_006e97d8]
            fst dword ptr [ecx + edx * 4 + 11EBh]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            __asm fstp st(0)
            *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11EBu + row * 4u) = 0x3F800000;
        } else {
            __asm {fcomp dword ptr [track_zero_006ea454]
                fnstsw ax
                mov status, ax}
            if ((status & 0x0500u) == 0x0100u) {
                *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11EBu + row * 4u) = 0;
            }
        }
        __asm {
            mov ebx, incoming
            fld dword ptr [ebx + 14h]
            fcomp dword ptr [preparation_state_0074ca80]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) != 0) {
            *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11DBu + row * 4u) = 0x3F800000;
            return;
        }
        __asm {
            mov ebx, incoming
            fld dword ptr [ebx + 14h]
            fcomp dword ptr [preparation_state_0074ca84]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            const auto value = *reinterpret_cast<volatile std::uint32_t*>(
                reinterpret_cast<std::uintptr_t>(preparation_state_0074ca3c) + material * 4u);
            *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11DBu + row * 4u) = value;
            return;
        }
        auto* destination = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11DBu + row * 4u);
        __asm {
            mov ebx, incoming
            mov ecx, destination
            fld dword ptr [ebx + 14h]
            fsub dword ptr [preparation_state_0074ca80]
            fld dword ptr [preparation_state_0074ca84]
            fsub dword ptr [preparation_state_0074ca80]
            fdivp st(1), st(0)
            fsubr dword ptr [track_one_006e97d8]
            fld st(0)
            fmul st(0), st(1)
            fmulp st(1), st(0)
            fcom dword ptr [track_one_006e97d8]
            fst dword ptr [ecx]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            __asm fstp st(0)
            *destination = 0x3F800000;
        } else {
            __asm {
                mov esi, material
                fcomp dword ptr [preparation_state_0074ca3c + esi * 4]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x0500u) == 0x0100u) {
                *destination = *reinterpret_cast<volatile std::uint32_t*>(
                    reinterpret_cast<std::uintptr_t>(preparation_state_0074ca3c) + material * 4u);
            }
        }
        return;
    }
    // Materials two through four retain their extended blend until the public float store.
    __asm {
        mov ebx, incoming
        fld dword ptr [ebx + 0Ch]
        fcomp qword ptr [sound_bank_mix_threshold_006ef6d8]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0500u) == 0x0100u) {
        __asm fld dword ptr [track_one_006e97d8]
    } else {
        __asm {
            mov ebx, incoming
            mov esi, material
            fld dword ptr [ebx + 10h]
            fdiv dword ptr [ebx + 0Ch]
            fcom dword ptr [preparation_state_0074ca1c + esi * 4]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) {
            __asm {fstp st(0)
                fld dword ptr [track_one_006e97d8]}
        } else {
            __asm {
                mov esi, material
                fdiv dword ptr [preparation_state_0074ca1c + esi * 4]
                fcom dword ptr [track_one_006e97d8]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x4100u) == 0) {
                __asm {fstp st(0)
                    fld dword ptr [track_one_006e97d8]}
            } else {
                __asm {fcom dword ptr [track_zero_006ea454]
                    fnstsw ax
                    mov status, ax}
                if ((status & 0x0500u) == 0x0100u) {
                    __asm {fstp st(0)
                        fld dword ptr [track_zero_006ea454]}
                }
            }
        }
    }
    __asm {
        mov ebx, incoming
        mov esi, material
        fld dword ptr [track_one_006e97d8]
        fsub st(0), st(1)
        fmul dword ptr [ebx + 0Ch]
        fld st(1)
        fmul dword ptr [ebx + 10h]
        faddp st(1), st(0)
        fstp dword ptr [ebx + 0Ch]
        fld dword ptr [preparation_state_0074ca5c + esi * 4]
        fst dword ptr [ebx + 10h]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x0100u) != 0) {
        __asm fstp st(0)
        goto zero_level;
    }
    __asm {
        mov ebx, incoming
        mov esi, material
        fld dword ptr [ebx + 0Ch]
        fcomp dword ptr [preparation_state_00c014f0 + esi * 4]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) != 0) {
        __asm fstp st(0)
        goto zero_level;
    }
    __asm {
        mov ebx, incoming
        mov esi, material
        mov ecx, model
        mov edx, row
        fld dword ptr [ebx + 0Ch]
        fsub dword ptr [preparation_state_00c014f0 + esi * 4]
        fld dword ptr [preparation_state_0074ca2c + esi * 4]
        fsub dword ptr [preparation_state_00c014f0 + esi * 4]
        fdivp st(1), st(0)
        fst dword ptr [ecx + edx * 4 + 11CBh]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) {
        *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11CBu + row * 4u) = 0x3F800000;
    }
    __asm {
        mov ecx, model
        mov edx, row
        fcom dword ptr [track_one_006e97d8]
        fst dword ptr [ecx + edx * 4 + 11EBh]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) {
        __asm fstp st(0)
        *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11EBu + row * 4u) = 0x3F800000;
    } else {
        __asm {fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax}
        if ((status & 0x0500u) == 0x0100u) {
            *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11EBu + row * 4u) = 0;
        }
    }
    __asm {
        mov ecx, model
        mov eax, [ecx + 5AEh]
        fld dword ptr [eax + 44h]
        fld dword ptr [eax + 48h]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fsqrt
        fstp st(2)
        fstp st(0)
        mov ebx, incoming
        fdiv dword ptr [ebx + 10h]
        fsub dword ptr [track_one_006e97d8]
        mov esi, material
        fmul dword ptr [preparation_state_0074ca6c + esi * 4]
        fadd dword ptr [track_one_006e97d8]
        fcom dword ptr [preparation_state_0074ca4c + esi * 4]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100u) == 0) {
        __asm {fstp st(0)
            mov esi, material
            fld dword ptr [preparation_state_0074ca4c + esi * 4]}
    } else {
        __asm {
            mov esi, material
            fcom dword ptr [preparation_state_0074ca3c + esi * 4]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x0500u) == 0x0100u) {
            __asm {fstp st(0)
                mov esi, material
                fld dword ptr [preparation_state_0074ca3c + esi * 4]}
        }
    }
    __asm {
        mov ecx, model
        mov edx, row
        fstp dword ptr [ecx + edx * 4 + 11DBh]
    }
    return;
zero_level:
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x11CBu + row * 4u) = 0;
}
}
#pragma optimize("", on)
