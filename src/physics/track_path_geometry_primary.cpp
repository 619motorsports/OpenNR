#include "track_path_geometry_dependencies.h"

#pragma runtime_checks("", off)
namespace nr::physics {
using nr2003::network::discovery_minimum_interval_006e9804;
using nr2003::core::track_pair_small_006e9814;
using nr2003::core::model_prepare_numerator_006e9818;
using nr2003::core::track_pair_three_006ea448;
using nr2003::core::damage_selection_threshold_006ea470;
using nr2003::menus::audio_percent_scale_006ea4a4;
using nr2003::menus::audio_fade_step_006ea4cc;
using nr2003::core::controller_step_constant_006ea504;
using nr2003::core::controller_step_constant_006ecfe8;
using nr2003::core::controller_step_constant_006ed000;
using nr2003::core::track_finish_floor_006ed020;
using nr2003::core::track_child_update_speed_bias_006efe48;
using nr2003::core::track_child_forward_scale_006f410c;
using nr2003::network::particle_merge_minimum_006f412c;
using nr2003::core::track_pair_grip_006f4164;
using nr2003::core::car_configuration_map_00725ab8;
using nr2003::core::car_template_head_00727280;
using nr2003::core::track_initial_banks_00734368;
using nr2003::core::model_prepare_scalar_00b8f258;
using nr2003::core::track_frame_row_00b8faa0;
using nr2003::core::model_weight_selection_00bdbd00;

// Main 0050A230, 4044 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __fastcall derive_track_path_controls_0050a230(void*,void*,std::uint32_t) {
    __asm {
        push	ebp
        mov	ebp, esp
        and	esp, -08h
        sub	esp, 019ch
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        push	ebx
        dec	eax
        push	esi
        mov	dword ptr [esp + 04ch], eax
        push	edi
        fild	dword ptr [esp + 050h]
        push	ecx
        mov	ebx, ecx
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        mov	edx, dword ptr [esp + 0ch]
        lea	ecx, [8*eax]
        sub	ecx, eax
        push	00h
        push	ecx
        lea	eax, [esp + 0a8h]
        fld	dword ptr [ebx + 4*ecx - 08h]
        fstp	dword ptr [esp]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        add	esp, 0ch
        add	ecx, -03h
        mov	dword ptr [esp + 054h], ecx
        fild	dword ptr [esp + 054h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        lea	edx, [8*eax]
        push	00h
        sub	edx, eax
        mov	eax, dword ptr [esp + 010h]
        push	ecx
        lea	ecx, [esp + 0100h]
        fld	dword ptr [ebx + 4*edx - 040h]
        fstp	dword ptr [esp]
        push	eax
        push	ecx
        call calculate_track_frame_005f5960
        fld	dword ptr [esp + 0b0h]
        fsub	dword ptr [esp + 0108h]
        lea	edx, [esp + 064h]
        push	edx
        fstp	dword ptr [esp + 068h]
        fld	dword ptr [esp + 0b8h]
        fsub	dword ptr [esp + 0110h]
        fstp	dword ptr [esp + 06ch]
        fld	dword ptr [esp + 0bch]
        fsub	dword ptr [esp + 0114h]
        fstp	dword ptr [esp + 070h]
        call normalize_track_vector_005f6a70
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 010h
        add	eax, -02h
        mov	dword ptr [esp + 054h], eax
        fild	dword ptr [esp + 054h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        lea	ecx, [8*eax]
        mov	edx, dword ptr [esp + 0ch]
        sub	ecx, eax
        push	00h
        push	ecx
        fld	dword ptr [ebx + 4*ecx - 024h]
        fstp	dword ptr [esp]
        lea	eax, [esp + 0a8h]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 010h
        lea	esi, [eax - 03h]
        test	esi, esi
        mov	dword ptr [esp + 01ch], esi
        jle branch_0050a489
        lea	edx, [8*esi]
        lea	ecx, [esi - 01h]
        sub	edx, esi
        mov	dword ptr [esp + 038h], ecx
        lea	edi, [ebx + 4*edx + 08h]
        mov	dword ptr [esp + 034h], edi
        jmp branch_0050a3ad
    branch_0050a3a5:
        mov	edi, dword ptr [esp + 034h]
        mov	esi, dword ptr [esp + 01ch]
    branch_0050a3ad:
        fild	dword ptr [esp + 038h]
        push	ecx
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        fstp	dword ptr [esp + 010h]
        fld	dword ptr [edi - 010h]
        mov	eax, dword ptr [esp + 010h]
        add	esp, 04h
        push	00h
        push	ecx
        lea	ecx, [esp + 0158h]
        fstp	dword ptr [esp]
        push	eax
        push	ecx
        call calculate_track_frame_005f5960
        lea	edx, [esp + 070h]
        lea	eax, [esp + 064h]
        push	edx
        push	esi
        mov	esi, dword ptr [ebp + 08h]
        push	edi
        lea	ecx, [esp + 0bch]
        push	eax
        lea	edx, [esp + 0118h]
        push	ecx
        lea	eax, [esp + 0174h]
        push	edx
        push	eax
        push	esi
        call solve_track_path_primary_0050b200
        add	esp, 030h
        cmp	esi, 0bh
        je branch_0050a41b
        fstp	dword ptr [edi]
        jmp branch_0050a41d
    branch_0050a41b:
        fstp	st(0)
    branch_0050a41d:
        mov	eax, dword ptr [esp + 068h]
        mov	edx, dword ptr [esp + 064h]
        mov	ecx, 016h
        lea	esi, [esp + 0f8h]
        lea	edi, [esp + 0a0h]
        mov	dword ptr [esp + 05ch], eax
        mov	eax, dword ptr [esp + 01ch]
        mov	dword ptr [esp + 058h], edx
        mov	edx, dword ptr [esp + 034h]
        dec	eax
        rep movsd
        mov	ecx, 016h
        lea	esi, [esp + 0150h]
        lea	edi, [esp + 0f8h]
        sub	edx, 01ch
        rep movsd
        mov	esi, dword ptr [esp + 038h]
        mov	ecx, dword ptr [esp + 060h]
        dec	esi
        mov	dword ptr [esp + 054h], ecx
        test	eax, eax
        mov	dword ptr [esp + 01ch], eax
        mov	dword ptr [esp + 038h], esi
        mov	dword ptr [esp + 034h], edx
        jg branch_0050a3a5
        mov	eax, dword ptr [track_frame_row_00b8faa0]
    branch_0050a489:
        mov	ecx, dword ptr [track_path_field_00b8fac0]
        mov	edx, dword ptr [ecx + 4*eax - 0ch]
        mov	dword ptr [ecx + 4*eax - 08h], edx
        mov	eax, dword ptr [track_path_field_00b8fac0]
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        mov	edx, dword ptr [eax + 4*ecx - 0ch]
        mov	dword ptr [eax + 4*ecx - 04h], edx
        mov	eax, dword ptr [track_path_field_00b8fabc]
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        mov	edx, dword ptr [eax + 4*ecx - 0ch]
        mov	dword ptr [eax + 4*ecx - 08h], edx
        mov	eax, dword ptr [track_path_field_00b8fabc]
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        mov	edx, dword ptr [eax + 4*ecx - 0ch]
        mov	dword ptr [eax + 4*ecx - 04h], edx
        mov	eax, dword ptr [ebp + 08h]
        cmp	eax, 0bh
        je branch_0050abc8
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	eax, -03h
        cmp	eax, 01h
        mov	dword ptr [esp + 01ch], eax
        jl branch_0050abc8
        mov	dword ptr [esp + 050h], 04h
        mov	esi, 0fffffff9h
        lea	edi, [ebx - 0bch]
    branch_0050a504:
        lea	ecx, [esi - 01h]
        mov	dword ptr [esp + 028h], 00h
        cmp	ecx, 01h
        mov	dword ptr [esp + 02ch], 00h
        mov	dword ptr [esp + 020h], 00h
        mov	dword ptr [esp + 024h], 00h
        jl branch_0050a573
        mov	edx, dword ptr [edi - 01ch]
        mov	dword ptr [esp + 04ch], edx
        fld	dword ptr [esp + 04ch]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40f8]
        fstp	qword ptr [esp + 040h]
        fld	dword ptr [esp + 04ch]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 040h]
        mov	eax, dword ptr [esp + 040h]
        mov	ecx, dword ptr [esp + 044h]
        mov	dword ptr [esp + 020h], eax
        mov	dword ptr [esp + 024h], ecx
        fstp	qword ptr [esp + 028h]
    branch_0050a573:
        cmp	esi, 01h
        jl branch_0050a5be
        mov	edx, dword ptr [edi]
        mov	dword ptr [esp + 038h], edx
        fld	dword ptr [esp + 038h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40e8]
        fstp	qword ptr [esp + 040h]
        fld	dword ptr [esp + 038h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 040h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 040h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a5be:
        lea	eax, [esi + 01h]
        cmp	eax, 01h
        mov	dword ptr [esp + 040h], eax
        jl branch_0050a611
        mov	eax, dword ptr [edi + 01ch]
        mov	dword ptr [esp + 034h], eax
        fld	dword ptr [esp + 034h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40e0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 034h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a611:
        lea	ecx, [esi + 02h]
        cmp	ecx, 01h
        jl branch_0050a660
        mov	edx, dword ptr [edi + 038h]
        mov	dword ptr [esp + 030h], edx
        fld	dword ptr [esp + 030h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 030h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a660:
        lea	eax, [esi + 03h]
        cmp	eax, 01h
        jl branch_0050a6af
        mov	ecx, dword ptr [edi + 054h]
        mov	dword ptr [esp + 03ch], ecx
        fld	dword ptr [esp + 03ch]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 03ch]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a6af:
        lea	edx, [esi + 04h]
        cmp	edx, 01h
        jl branch_0050a6fe
        mov	eax, dword ptr [edi + 070h]
        mov	dword ptr [esp + 0ch], eax
        fld	dword ptr [esp + 0ch]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 0ch]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a6fe:
        lea	ecx, [esi + 05h]
        cmp	ecx, 01h
        jl branch_0050a759
        mov	edx, dword ptr [edi + 08ch]
        mov	dword ptr [esp + 090h], edx
        fld	dword ptr [esp + 090h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 090h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a759:
        lea	eax, [esi + 06h]
        cmp	eax, 01h
        jl branch_0050a7b4
        mov	ecx, dword ptr [edi + 0a8h]
        mov	dword ptr [esp + 09ch], ecx
        fld	dword ptr [esp + 09ch]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 09ch]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a7b4:
        lea	edx, [esi + 07h]
        cmp	edx, 01h
        jl branch_0050a80f
        mov	eax, dword ptr [edi + 0c4h]
        mov	dword ptr [esp + 08ch], eax
        fld	dword ptr [esp + 08ch]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 08ch]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a80f:
        lea	ecx, [esi + 08h]
        cmp	ecx, 01h
        jl branch_0050a861
        mov	edx, dword ptr [edi + 0e0h]
        mov	dword ptr [esp + 070h], edx
        fld	dword ptr [esp + 070h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40c8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 070h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a861:
        mov	ecx, dword ptr [esp + 01ch]
        lea	eax, [esi + 09h]
        cmp	eax, ecx
        jg branch_0050a8b6
        mov	ecx, dword ptr [edi + 0fch]
        mov	dword ptr [esp + 078h], ecx
        fld	dword ptr [esp + 078h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 078h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a8b6:
        mov	eax, dword ptr [esp + 01ch]
        lea	edx, [esi + 0ah]
        cmp	edx, eax
        jg branch_0050a914
        mov	eax, dword ptr [edi + 0118h]
        mov	dword ptr [esp + 080h], eax
        fld	dword ptr [esp + 080h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 080h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a914:
        mov	eax, dword ptr [esp + 01ch]
        lea	ecx, [esi + 0bh]
        cmp	ecx, eax
        jg branch_0050a972
        mov	edx, dword ptr [edi + 0134h]
        mov	dword ptr [esp + 088h], edx
        fld	dword ptr [esp + 088h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 088h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a972:
        mov	ecx, dword ptr [esp + 01ch]
        lea	eax, [esi + 0ch]
        cmp	eax, ecx
        jg branch_0050a9c7
        mov	ecx, dword ptr [edi + 0150h]
        mov	dword ptr [esp + 06ch], ecx
        fld	dword ptr [esp + 06ch]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 06ch]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050a9c7:
        mov	eax, dword ptr [esp + 01ch]
        lea	edx, [esi + 0dh]
        cmp	edx, eax
        jg branch_0050aa1c
        mov	eax, dword ptr [edi + 016ch]
        mov	dword ptr [esp + 074h], eax
        fld	dword ptr [esp + 074h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 074h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050aa1c:
        mov	eax, dword ptr [esp + 01ch]
        lea	ecx, [esi + 0eh]
        cmp	ecx, eax
        jg branch_0050aa7a
        mov	edx, dword ptr [edi + 0188h]
        mov	dword ptr [esp + 098h], edx
        fld	dword ptr [esp + 098h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40d8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 098h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050aa7a:
        mov	ecx, dword ptr [esp + 01ch]
        lea	eax, [esi + 0fh]
        cmp	eax, ecx
        jg branch_0050aacf
        mov	ecx, dword ptr [edi + 01a4h]
        mov	dword ptr [esp + 07ch], ecx
        fld	dword ptr [esp + 07ch]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40e0]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 07ch]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050aacf:
        mov	eax, dword ptr [esp + 01ch]
        lea	edx, [esi + 010h]
        cmp	edx, eax
        jg branch_0050ab2d
        mov	eax, dword ptr [edi + 01c0h]
        mov	dword ptr [esp + 094h], eax
        fld	dword ptr [esp + 094h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40e8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 094h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050ab2d:
        mov	eax, dword ptr [esp + 01ch]
        add	esi, 011h
        cmp	esi, eax
        jg branch_0050ab8b
        mov	ecx, dword ptr [edi + 01dch]
        mov	dword ptr [esp + 084h], ecx
        fld	dword ptr [esp + 084h]
        fld	qword ptr [track_path_constant_006f4100]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [track_path_constant_006f40f8]
        fstp	qword ptr [esp + 010h]
        fld	dword ptr [esp + 084h]
        fld	qword ptr [track_path_constant_006f40f0]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 028h]
        fstp	qword ptr [esp + 028h]
        fld	qword ptr [esp + 010h]
        fadd	qword ptr [esp + 020h]
        fstp	qword ptr [esp + 020h]
    branch_0050ab8b:
        fld	qword ptr [esp + 028h]
        fdiv	qword ptr [esp + 020h]
        fld	qword ptr [track_path_constant_006f40c0]
        call nr2003::core::crt_x87_pow_006c5c40
        mov	edx, dword ptr [track_path_field_00b8faa4]
        mov	eax, dword ptr [esp + 050h]
        mov	esi, dword ptr [esp + 040h]
        mov	ecx, dword ptr [esp + 01ch]
        fstp	dword ptr [eax + edx]
        add	eax, 04h
        add	edi, 01ch
        mov	dword ptr [esp + 050h], eax
        lea	eax, [esi + 08h]
        cmp	eax, ecx
        jle branch_0050a504
    branch_0050abc8:
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        dec	ecx
        mov	dword ptr [esp + 040h], ecx
        push	ecx
        fild	dword ptr [esp + 044h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        lea	edx, [8*eax]
        push	00h
        sub	edx, eax
        mov	eax, dword ptr [esp + 010h]
        push	ecx
        lea	ecx, [esp + 0a8h]
        fld	dword ptr [ebx + 4*edx - 08h]
        fstp	dword ptr [esp]
        push	eax
        push	ecx
        call calculate_track_frame_005f5960
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        add	esp, 0ch
        add	edx, -03h
        mov	dword ptr [esp + 044h], edx
        fild	dword ptr [esp + 044h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        mov	edx, dword ptr [esp + 0ch]
        lea	ecx, [8*eax]
        sub	ecx, eax
        push	00h
        push	ecx
        lea	eax, [esp + 0100h]
        fld	dword ptr [ebx + 4*ecx - 040h]
        fstp	dword ptr [esp]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        fld	dword ptr [esp + 0b0h]
        fsub	dword ptr [esp + 0108h]
        lea	ecx, [esp + 064h]
        push	ecx
        fstp	dword ptr [esp + 068h]
        fld	dword ptr [esp + 0b8h]
        fsub	dword ptr [esp + 0110h]
        fstp	dword ptr [esp + 06ch]
        fld	dword ptr [esp + 0bch]
        fsub	dword ptr [esp + 0114h]
        fstp	dword ptr [esp + 070h]
        call normalize_track_vector_005f6a70
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        add	esp, 010h
        add	edx, -02h
        mov	dword ptr [esp + 044h], edx
        fild	dword ptr [esp + 044h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        mov	edx, dword ptr [esp + 0ch]
        lea	ecx, [8*eax]
        sub	ecx, eax
        push	00h
        push	ecx
        lea	eax, [esp + 0a8h]
        fld	dword ptr [ebx + 4*ecx - 024h]
        fstp	dword ptr [esp]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        mov	al, byte ptr [track_path_field_00bdbdd3]
        add	esp, 010h
        test	al, al
        mov	dword ptr [esp + 038h], 00h
        mov	dword ptr [esp + 034h], 00h
        je branch_0050ad63
        mov	eax, dword ptr [ebp + 08h]
        cmp	eax, 03h
        je branch_0050ad50
        cmp	eax, 04h
        je branch_0050ad50
        cmp	eax, 05h
        je branch_0050ad50
        cmp	eax, 06h
        je branch_0050ad3a
        cmp	eax, 07h
        je branch_0050ad3a
        cmp	eax, 08h
        jne branch_0050ad63
    branch_0050ad3a:
        mov	ecx, dword ptr [track_path_field_00bdbde0]
        mov	edx, dword ptr [track_path_field_00bdbde4]
        mov	dword ptr [esp + 038h], ecx
        mov	dword ptr [esp + 034h], edx
        jmp branch_0050ad63
    branch_0050ad50:
        mov	eax, dword ptr [track_path_field_00bdbdd8]
        mov	ecx, dword ptr [track_path_field_00bdbddc]
        mov	dword ptr [esp + 038h], eax
        mov	dword ptr [esp + 034h], ecx
    branch_0050ad63:
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        mov	dword ptr [esp + 03ch], 0bf800000h
        lea	esi, [edx - 03h]
        test	esi, esi
        mov	dword ptr [esp + 01ch], esi
        jle branch_0050aead
        lea	ecx, [8*esi]
        lea	eax, [esi - 01h]
        sub	ecx, esi
        mov	dword ptr [esp + 04ch], eax
        lea	edx, [ebx + 4*ecx + 08h]
        mov	dword ptr [esp + 030h], edx
        jmp branch_0050ad9e
    branch_0050ad9a:
        mov	esi, dword ptr [esp + 01ch]
    branch_0050ad9e:
        fild	dword ptr [esp + 04ch]
        push	ecx
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [esp + 034h]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        fld	dword ptr [eax - 010h]
        mov	edi, dword ptr [esp + 0ch]
        push	00h
        push	ecx
        lea	ecx, [esp + 0158h]
        fstp	dword ptr [esp]
        push	edi
        push	ecx
        call calculate_track_frame_005f5960
        mov	edx, dword ptr [esp + 044h]
        mov	eax, dword ptr [esp + 048h]
        push	edx
        push	eax
        push	edi
        call compare_track_path_range_0052f2c0
        add	esp, 01ch
        test	al, al
        je branch_0050adf6
        mov	dword ptr [esp + 03ch], 0bf800000h
    branch_0050adf6:
        mov	edx, dword ptr [track_path_field_00b8faa4]
        mov	ecx, dword ptr [esp + 03ch]
        push	ecx
        lea	ecx, [esp + 064h]
        mov	eax, dword ptr [edx + 4*esi]
        mov	edx, dword ptr [esp + 034h]
        push	eax
        push	ecx
        push	esi
        lea	eax, [esp + 064h]
        push	edx
        lea	ecx, [esp + 0b4h]
        push	eax
        lea	edx, [esp + 0110h]
        push	ecx
        mov	ecx, dword ptr [ebp + 08h]
        lea	eax, [esp + 016ch]
        push	edx
        push	eax
        push	ecx
        call solve_track_path_secondary_0050b530
        mov	eax, dword ptr [esp + 08ch]
        mov	edx, dword ptr [esp + 088h]
        mov	ecx, 016h
        lea	esi, [esp + 0120h]
        lea	edi, [esp + 0c8h]
        mov	dword ptr [esp + 080h], eax
        mov	eax, dword ptr [esp + 044h]
        mov	dword ptr [esp + 07ch], edx
        mov	edx, dword ptr [esp + 058h]
        add	esp, 028h
        rep movsd
        fstp	dword ptr [esp + 03ch]
        mov	ecx, 016h
        lea	esi, [esp + 0150h]
        lea	edi, [esp + 0f8h]
        dec	eax
        rep movsd
        mov	esi, dword ptr [esp + 04ch]
        mov	ecx, dword ptr [esp + 068h]
        dec	esi
        sub	edx, 01ch
        test	eax, eax
        mov	dword ptr [esp + 05ch], ecx
        mov	dword ptr [esp + 01ch], eax
        mov	dword ptr [esp + 04ch], esi
        mov	dword ptr [esp + 030h], edx
        jg branch_0050ad9a
    branch_0050aead:
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        push	ecx
        dec	edx
        mov	dword ptr [esp + 044h], edx
        fild	dword ptr [esp + 044h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        mov	edx, dword ptr [esp + 0ch]
        lea	ecx, [8*eax]
        sub	ecx, eax
        push	00h
        push	ecx
        lea	eax, [esp + 0a8h]
        fld	dword ptr [ebx + 4*ecx - 08h]
        fstp	dword ptr [esp]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        add	esp, 0ch
        add	ecx, -03h
        mov	dword ptr [esp + 044h], ecx
        fild	dword ptr [esp + 044h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        lea	edx, [8*eax]
        push	00h
        sub	edx, eax
        mov	eax, dword ptr [esp + 010h]
        push	ecx
        lea	ecx, [esp + 0100h]
        fld	dword ptr [ebx + 4*edx - 040h]
        fstp	dword ptr [esp]
        push	eax
        push	ecx
        call calculate_track_frame_005f5960
        fld	dword ptr [esp + 0b0h]
        fsub	dword ptr [esp + 0108h]
        lea	edx, [esp + 064h]
        push	edx
        fstp	dword ptr [esp + 068h]
        fld	dword ptr [esp + 0b8h]
        fsub	dword ptr [esp + 0110h]
        fstp	dword ptr [esp + 06ch]
        fld	dword ptr [esp + 0bch]
        fsub	dword ptr [esp + 0114h]
        fstp	dword ptr [esp + 070h]
        call normalize_track_vector_005f6a70
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 010h
        add	eax, -02h
        mov	dword ptr [esp + 044h], eax
        fild	dword ptr [esp + 044h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	esp, 04h
        fstp	dword ptr [esp + 0ch]
        mov	edx, dword ptr [esp + 0ch]
        lea	ecx, [8*eax]
        sub	ecx, eax
        push	00h
        push	ecx
        lea	eax, [esp + 0a8h]
        fld	dword ptr [ebx + 4*ecx - 024h]
        fstp	dword ptr [esp]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        add	esp, 010h
        fld	dword ptr [esp + 03ch]
        lea	esi, [ecx - 03h]
        test	esi, esi
        mov	dword ptr [esp + 01ch], esi
        jle branch_0050b149
        lea	eax, [8*esi]
        lea	edx, [esi - 01h]
        sub	eax, esi
        mov	dword ptr [esp + 04ch], edx
        lea	ecx, [ebx + 4*eax + 08h]
        mov	dword ptr [esp + 030h], ecx
        jmp branch_0050b01f
    branch_0050b017:
        fld	dword ptr [esp + 050h]
        mov	esi, dword ptr [esp + 01ch]
    branch_0050b01f:
        fcomp	dword ptr [esp + 03ch]
        fnstsw	ax
        test	ah, 041h
        jp branch_0050b14b
        fild	dword ptr [esp + 04ch]
        push	ecx
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        mov	edx, dword ptr [esp + 034h]
        mov	ecx, dword ptr [esp + 038h]
        fstp	dword ptr [esp + 010h]
        mov	eax, dword ptr [edx - 010h]
        mov	edx, dword ptr [esp + 03ch]
        mov	dword ptr [esp + 044h], eax
        mov	eax, dword ptr [esp + 010h]
        push	ecx
        push	edx
        push	eax
        call compare_track_path_range_0052f2c0
        add	esp, 010h
        test	al, al
        jne branch_0050b14b
        mov	ecx, dword ptr [esp + 040h]
        mov	edx, dword ptr [esp + 0ch]
        push	00h
        push	ecx
        lea	eax, [esp + 0158h]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        mov	ecx, dword ptr [esp + 04ch]
        mov	eax, dword ptr [track_path_field_00b8faa4]
        mov	edx, ecx
        mov	dword ptr [esp + 060h], ecx
        mov	ecx, dword ptr [eax + 4*esi]
        mov	eax, dword ptr [esp + 040h]
        push	edx
        lea	edx, [esp + 074h]
        push	ecx
        push	edx
        push	esi
        lea	ecx, [esp + 074h]
        push	eax
        lea	edx, [esp + 0c4h]
        push	ecx
        lea	eax, [esp + 0120h]
        push	edx
        mov	edx, dword ptr [ebp + 08h]
        lea	ecx, [esp + 017ch]
        push	eax
        push	ecx
        push	edx
        call solve_track_path_secondary_0050b530
        mov	eax, dword ptr [esp + 098h]
        mov	edx, dword ptr [esp + 0a0h]
        mov	ecx, 016h
        lea	esi, [esp + 0130h]
        lea	edi, [esp + 0d8h]
        mov	dword ptr [esp + 08ch], eax
        mov	eax, dword ptr [esp + 054h]
        mov	dword ptr [esp + 094h], edx
        mov	edx, dword ptr [esp + 068h]
        add	esp, 038h
        rep movsd
        fstp	dword ptr [esp + 03ch]
        mov	ecx, 016h
        lea	esi, [esp + 0150h]
        lea	edi, [esp + 0f8h]
        dec	eax
        rep movsd
        mov	esi, dword ptr [esp + 04ch]
        mov	ecx, dword ptr [esp + 064h]
        dec	esi
        sub	edx, 01ch
        test	eax, eax
        mov	dword ptr [esp + 058h], ecx
        mov	dword ptr [esp + 01ch], eax
        mov	dword ptr [esp + 04ch], esi
        mov	dword ptr [esp + 030h], edx
        jg branch_0050b017
        jmp branch_0050b14b
    branch_0050b149:
        fstp	st(0)
    branch_0050b14b:
        mov	eax, dword ptr [ebx + 024h]
        mov	edx, dword ptr [ebx + 028h]
        mov	dword ptr [ebx + 08h], eax
        mov	eax, dword ptr [ebx + 02ch]
        lea	ecx, [ebx + 0ch]
        mov	dword ptr [ebx + 010h], eax
        mov	dword ptr [ecx], edx
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        lea	esi, [edx - 03h]
        lea	eax, [edx - 01h]
        cmp	esi, eax
        jge branch_0050b19e
        lea	edx, [8*esi]
        sub	edx, esi
        lea	eax, [ebx + 4*edx + 024h]
    branch_0050b17c:
        mov	edx, dword ptr [eax - 01ch]
        inc	esi
        mov	dword ptr [eax], edx
        mov	edx, dword ptr [eax - 018h]
        mov	dword ptr [eax + 04h], edx
        mov	edx, dword ptr [eax - 014h]
        mov	dword ptr [eax + 08h], edx
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        add	eax, 01ch
        lea	edi, [edx - 01h]
        cmp	esi, edi
        jl branch_0050b17c
    branch_0050b19e:
        xor	eax, eax
        jmp branch_0050b1a8
    branch_0050b1a2:
        mov	edx, dword ptr [track_frame_row_00b8faa0]
    branch_0050b1a8:
        add	edx, eax
        add	ecx, 01ch
        lea	esi, [8*edx]
        sub	esi, edx
        mov	edx, dword ptr [ecx - 020h]
        mov	dword ptr [ebx + 4*esi + 08h], edx
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        add	edx, eax
        lea	esi, [8*edx]
        sub	esi, edx
        mov	edx, dword ptr [ecx - 01ch]
        mov	dword ptr [ebx + 4*esi + 0ch], edx
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        add	edx, eax
        lea	esi, [8*edx]
        sub	esi, edx
        mov	edx, dword ptr [ecx - 018h]
        inc	eax
        cmp	eax, 02h
        mov	dword ptr [ebx + 4*esi + 010h], edx
        jl branch_0050b1a2
        pop	edi
        pop	esi
        pop	ebx
        mov	esp, ebp
        pop	ebp
        ret	04h
    }
}

}
#pragma runtime_checks("", restore)
