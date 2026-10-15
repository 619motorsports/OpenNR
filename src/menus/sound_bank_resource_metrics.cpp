#include "sound_bank_resource.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_surface_population.h"
#include "../network/discovery_configuration.h"

namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::surface_quarter_006ea50c;
using nr::physics::surface_three_quarters_006ed6c8;
using nr2003::network::discovery_minimum_interval_006e9804;

__declspec(naked) std::uint8_t __fastcall sound_bank_active_004eb470(SoundBankResource*, void*) {
    __asm {
        mov eax, ecx
        mov ecx, [eax + 0794h]
        test ecx, ecx
        jle bank_inactive
        mov ecx, [eax + 0790h]
        mov ecx, [ecx]
        test ecx, ecx
        jz bank_inactive
        mov edx, [ecx + 0b9h]
        mov ecx, [eax + edx * 4 + 0610h]
        test ecx, ecx
        jz bank_inactive
        fld dword ptr [eax + 0694h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jnz bank_inactive
        mov eax, [ecx]
        call dword ptr [eax + 024h]
        test al, al
        jz bank_inactive
        mov al, 1
        ret
    bank_inactive:
        xor al, al
        ret
    }
}

__declspec(naked) float __fastcall sound_bank_child_metric_004ec170(SoundBankResource*, void*) {
    __asm {
        mov al, [ecx + 07c0h]
        push ebx
        push ebp
        push esi
        test al, al
        push edi
        jz bank_child_zero
        mov eax, [ecx + 014h]
        test eax, eax
        jz bank_child_zero
        mov eax, [eax + 01ch]
        test eax, eax
        jnz bank_child_mode_one
        mov eax, [ecx + 07a4h]
        test eax, eax
        jz bank_child_zero
        mov eax, [ecx + 07a0h]
        mov edx, [eax]
        mov eax, [edx + 0b9h]
        mov ecx, [ecx + eax * 4 + 0610h]
        test ecx, ecx
        jz bank_child_zero
        mov edx, [ecx]
        pop edi
        pop esi
        pop ebp
        pop ebx
        jmp dword ptr [edx + 01ch]
    bank_child_mode_one:
        cmp eax, 1
        jnz bank_child_mode_two
        mov eax, [ecx + 07b4h]
        test eax, eax
        jz bank_child_zero
        mov eax, [ecx + 07b0h]
        mov edx, [eax]
        mov eax, [edx + 0b9h]
        mov ecx, [ecx + eax * 4 + 0610h]
        test ecx, ecx
        jz bank_child_zero
        mov edx, [ecx]
        pop edi
        pop esi
        pop ebp
        pop ebx
        jmp dword ptr [edx + 01ch]
    bank_child_mode_two:
        cmp eax, 2
        jnz bank_child_zero
        mov edx, [ecx + 028h]
        xor eax, eax
        mov edi, [edx + 01820h]
        test edi, edi
        jle bank_child_zero
        lea esi, [edx + 017a0h]
        lea edx, [ecx + 0610h]
    bank_child_scan:
        cmp dword ptr [edx], 0
        jz bank_child_next
        mov ebx, [esi]
        mov ebp, [ebx + 0a4h]
        test ebp, ebp
        jz bank_child_found
    bank_child_next:
        inc eax
        add edx, 4
        add esi, 4
        cmp eax, edi
        jl bank_child_scan
    bank_child_zero:
        fld dword ptr [track_zero_006ea454]
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    bank_child_found:
        mov ecx, [ecx + eax * 4 + 0610h]
        pop edi
        pop esi
        pop ebp
        mov eax, [ecx]
        pop ebx
        jmp dword ptr [eax + 01ch]
    }
}

__declspec(naked) float __fastcall sound_bank_zero_rate_004ecb70(SoundBankResource*, void*) {
    __asm {
        mov eax, [ecx + 02ch]
        mov edx, [ecx + 028h]
        fld dword ptr [ecx + 018h]
        fdiv dword ptr [edx + eax * 4 + 0182ch]
        fcom dword ptr [surface_quarter_006ea50c]
        fnstsw ax
        test ah, 5
        jp bank_zero_rate_return
        fstp st(0)
        fld dword ptr [surface_quarter_006ea50c]
    bank_zero_rate_return:
        ret
    }
}

__declspec(naked) float __fastcall sound_bank_zero_blend_004ecba0(SoundBankResource*, void*) {
    __asm {
        mov eax, [ecx + 028h]
        fld dword ptr [eax + 01870h]
        fsub dword ptr [eax + 0186ch]
        fmul dword ptr [ecx + 01ch]
        fadd dword ptr [eax + 0186ch]
        ret
    }
}

__declspec(naked) float __fastcall sound_bank_zero_metric_004ec610(SoundBankResource*, void*) {
    __asm {
        mov eax, [ecx + 07a4h]
        test eax, eax
        jz bank_zero_metric_one
        mov eax, [ecx + 07a0h]
        mov edx, [eax]
        mov eax, [edx + 0b9h]
        mov ecx, [ecx + eax * 4 + 0610h]
        test ecx, ecx
        jz bank_zero_metric_one
        mov edx, [ecx]
        jmp dword ptr [edx + 01ch]
    bank_zero_metric_one:
        fld dword ptr [track_one_006e97d8]
        ret
    }
}

__declspec(naked) float __fastcall sound_bank_one_rate_004ecdb0(SoundBankResource*, void*) {
    __asm {
        mov eax, [ecx + 02ch]
        mov edx, [ecx + 028h]
        fld dword ptr [ecx + 018h]
        fdiv dword ptr [edx + eax * 4 + 0184ch]
        fmul dword ptr [ecx + 020h]
        fcom dword ptr [surface_quarter_006ea50c]
        fnstsw ax
        test ah, 5
        jp bank_one_rate_return
        fstp st(0)
        fld dword ptr [surface_quarter_006ea50c]
    bank_one_rate_return:
        ret
    }
}

__declspec(naked) float __fastcall sound_bank_one_blend_004ecde0(SoundBankResource*, void*) {
    __asm {
        push ecx
        mov eax, [ecx + 028h]
        fld dword ptr [eax + 01878h]
        fsub dword ptr [eax + 01874h]
        fmul dword ptr [ecx + 01ch]
        mov ecx, [ecx + 014h]
        test ecx, ecx
        fadd dword ptr [eax + 01874h]
        fst dword ptr [esp]
        jz bank_one_blend_return
        mov eax, [ecx + 01ch]
        test eax, eax
        jnz bank_one_blend_return
        fstp st(0)
        call sound_bank_parent_metric_004f03d0
        fcom dword ptr [surface_three_quarters_006ed6c8]
        fnstsw ax
        and eax, 04100h
        jnz bank_one_blend_zero
        fsub dword ptr [surface_three_quarters_006ed6c8]
        fmul dword ptr [esp]
        fmul dword ptr [discovery_minimum_interval_006e9804]
        pop ecx
        ret
    bank_one_blend_zero:
        fstp st(0)
        fld dword ptr [track_zero_006ea454]
    bank_one_blend_return:
        pop ecx
        ret
    }
}

__declspec(naked) float __fastcall sound_bank_parent_metric_004f03d0(void*, void*) {
    __asm {
        mov ecx, [ecx + 4]
        test ecx, ecx
        jz bank_parent_zero
        mov eax, [ecx]
        jmp dword ptr [eax + 01ch]
    bank_parent_zero:
        fld dword ptr [track_zero_006ea454]
        ret
    }
}

}
