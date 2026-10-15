#include "sound_bank_playback_control.h"
#include "../network/socket_startup.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr2003::network::interrupt_count_005f7cd0;

// The non-popping stores retain live extended values for the next operations.
__declspec(naked) float __fastcall update_sound_bank_weights_004eb260(SoundBankResource*, void*) {
    __asm {
        sub esp, 020h
        push esi
        push edi
        mov esi, ecx
        call select_sound_bank_buckets_004eb1a0
        mov edi, [esi + 0794h]
        mov dword ptr [esp + 8], 0
        test edi, edi
        jle bank_weight_return
        push ebx
        push ebp
        call interrupt_count_005f7cd0
        mov ebx, eax
        xor ebp, ebp
        test edi, edi
        mov [esp + 018h], ebx
        jle bank_weight_normalize
        lea eax, [esi + 0694h]
        mov [esp + 014h], eax
    bank_weight_loop:
        mov eax, [esi + 0790h]
        test eax, eax
        jz bank_weight_sample
        mov ecx, [eax + ebp * 4]
        mov eax, [ecx + 0b9h]
        mov ecx, [esi + eax * 4 + 0610h]
        test ecx, ecx
        jz bank_weight_sample
        lea edx, [eax + eax * 2]
        lea ecx, [esi + eax]
        lea ecx, [ecx + edx * 4]
        mov dl, [ecx + 047ch]
        mov edi, [ecx + 0474h]
        test dl, dl
        lea edx, [eax + eax * 2 + 0108h]
        lea eax, [esi + eax + 058h]
        lea edx, [eax + edx * 4]
        mov eax, ebx
        jz bank_weight_fade_out
        sub eax, edi
        mov [esp + 01ch], eax
        fild dword ptr [esp + 01ch]
        fmul dword ptr [ecx + 0470h]
        fadd dword ptr [edx]
        fst dword ptr [edx]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 04100h
        jnz bank_weight_stamp
        mov dword ptr [edx], 03f800000h
        jmp bank_weight_stamp
    bank_weight_fade_out:
        sub eax, edi
        mov [esp + 01ch], eax
        fild dword ptr [esp + 01ch]
        fmul dword ptr [ecx + 0470h]
        fsubr dword ptr [edx]
        fst dword ptr [edx]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp bank_weight_stamp
        mov dword ptr [edx], 0
    bank_weight_stamp:
        mov [ecx + 0474h], ebx
    bank_weight_sample:
        mov ecx, [esi + 0790h]
        mov eax, [ecx + ebp * 4]
        test eax, eax
        jz bank_weight_absent
        mov edx, [eax + 0b9h]
        mov ecx, [esi + edx * 4 + 0610h]
        test ecx, ecx
        jz bank_weight_absent
        fld dword ptr [esi + 018h]
        push 0
        push ecx
        lea edi, [eax + 040h]
        lea eax, [esp + 030h]
        fstp dword ptr [esp]
        push eax
        mov ecx, edi
        call evaluate_sound_buffer_curve_004e9ce0
        fld dword ptr [esi + 01ch]
        push 0
        push ecx
        fstp dword ptr [esp]
        lea ecx, [esp + 028h]
        mov bl, al
        push ecx
        lea ecx, [edi + 018h]
        call evaluate_sound_buffer_curve_004e9ce0
        fld dword ptr [esp + 024h]
        fmul dword ptr [esp + 02ch]
        mov ecx, [esp + 014h]
        test bl, bl
        fstp dword ptr [ecx]
        jnz bank_weight_product
        test al, al
        jz bank_weight_restore_tick
    bank_weight_product:
        mov edx, [esi + 0790h]
        mov ebx, [esp + 018h]
        mov eax, [edx + ebp * 4]
        mov eax, [eax + 0b9h]
        add eax, 058h
        lea edx, [eax + eax * 2]
        add eax, esi
        fld dword ptr [eax + edx * 4]
        fmul dword ptr [ecx]
        fst dword ptr [ecx]
        fadd dword ptr [esp + 010h]
        fstp dword ptr [esp + 010h]
        jmp bank_weight_next
    bank_weight_restore_tick:
        mov ebx, [esp + 018h]
    bank_weight_absent:
        mov ecx, [esp + 014h]
        mov dword ptr [ecx], 0bf800000h
    bank_weight_next:
        mov ecx, [esp + 014h]
        mov eax, [esi + 0794h]
        inc ebp
        add ecx, 8
        cmp ebp, eax
        mov [esp + 014h], ecx
        jl bank_weight_loop
    bank_weight_normalize:
        fld dword ptr [esp + 010h]
        fadd dword ptr [sound_bank_weight_epsilon_006ea480]
        mov eax, [esi + 0794h]
        xor ecx, ecx
        pop ebp
        pop ebx
        fdivr dword ptr [track_one_006e97d8]
        test eax, eax
        fstp dword ptr [esp + 014h]
        jle bank_weight_limit
        lea eax, [esi + 0694h]
    bank_weight_scale:
        fld dword ptr [esp + 014h]
        fmul dword ptr [eax]
        inc ecx
        add eax, 8
        fstp dword ptr [eax - 8]
        cmp ecx, [esi + 0794h]
        jl bank_weight_scale
    bank_weight_limit:
        fld dword ptr [esp + 8]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        and eax, 04100h
        jnz bank_weight_return
        fld dword ptr [track_one_006e97d8]
        pop edi
        pop esi
        add esp, 020h
        ret
    bank_weight_return:
        fld dword ptr [esp + 8]
        pop edi
        pop esi
        add esp, 020h
        ret
    }
}

}
