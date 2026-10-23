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

// Main 0050B200, 689 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl solve_track_path_primary_0050b200(std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {
        sub	esp, 028h
        mov	eax, dword ptr [esp + 030h]
        push	ebx
        mov	ebx, dword ptr [esp + 03ch]
        push	esi
        mov	esi, dword ptr [esp + 050h]
        push	edi
        fld	dword ptr [ebx]
        fsub	dword ptr [eax]
        push	esi
        fstp	dword ptr [esi]
        fld	dword ptr [ebx + 04h]
        fsub	dword ptr [eax + 04h]
        fstp	dword ptr [esi + 04h]
        fld	dword ptr [ebx + 08h]
        fsub	dword ptr [eax + 08h]
        fstp	dword ptr [esi + 08h]
        call normalize_track_vector_005f6a70
        mov	edi, dword ptr [esp + 044h]
        add	esp, 04h
        fld	dword ptr [edi + 024h]
        fmul	dword ptr [esi + 04h]
        fld	dword ptr [edi + 028h]
        lea	eax, [edi + 024h]
        mov	ecx, dword ptr [edi + 02ch]
        fmul	dword ptr [esi]
        mov	dword ptr [esp + 0ch], ecx
        mov	ecx, dword ptr [esp + 048h]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp + 018h]
        fld	dword ptr [esi + 08h]
        fmul	dword ptr [eax + 04h]
        fld	dword ptr [eax + 08h]
        fmul	dword ptr [esi + 04h]
        fsubp	st(1), st(0)
        fld	dword ptr [eax + 08h]
        fmul	dword ptr [esi]
        fld	dword ptr [esi + 08h]
        fmul	dword ptr [eax]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp + 014h]
        fld	dword ptr [ecx]
        fsub	dword ptr [esi]
        fld	dword ptr [ecx + 04h]
        fsub	dword ptr [esi + 04h]
        fld	dword ptr [ecx + 08h]
        fsub	dword ptr [esi + 08h]
        fstp	dword ptr [esp + 024h]
        fld	dword ptr [ebx]
        fsub	dword ptr [edi]
        fld	dword ptr [ebx + 04h]
        fsub	dword ptr [edi + 04h]
        fld	dword ptr [ebx + 08h]
        fsub	dword ptr [edi + 08h]
        fld	st(0)
        fmul	st(0), st(1)
        fld	st(2)
        fmul	st(0), st(3)
        faddp	st(1), st(0)
        fld	st(3)
        fmul	st(0), st(4)
        faddp	st(1), st(0)
        fsqrt
        fstp	st(3)
        fstp	st(0)
        fstp	st(0)
        fdivr	dword ptr [track_one_006e97d8]
        fstp	dword ptr [esp + 044h]
        fxch	st(1)
        fmul	dword ptr [esp + 044h]
        fstp	dword ptr [esp + 01ch]
        fmul	dword ptr [esp + 044h]
        fld	dword ptr [esp + 024h]
        fmul	dword ptr [esp + 044h]
        fld	st(1)
        fmul	dword ptr [esp + 014h]
        fld	dword ptr [esp + 01ch]
        fmul	st(0), st(4)
        faddp	st(1), st(0)
        mov	ecx, dword ptr [esp + 050h]
        mov	edx, dword ptr [track_path_field_00b8fac0]
        fld	st(1)
        fmul	dword ptr [esp + 018h]
        faddp	st(1), st(0)
        fstp	dword ptr [esp + 054h]
        fld	dword ptr [esp + 054h]
        fstp	dword ptr [edx + 4*ecx]
        mov	edx, dword ptr [track_path_field_00b8fabc]
        fmul	dword ptr [eax + 08h]
        fxch	st(1)
        fmul	dword ptr [eax + 04h]
        faddp	st(1), st(0)
        fld	dword ptr [esp + 01ch]
        fmul	dword ptr [eax]
        faddp	st(1), st(0)
        fst	dword ptr [esp + 040h]
        fstp	dword ptr [edx + 4*ecx]
        fld	dword ptr [track_path_constant_006f40a8]
        fmul	dword ptr [track_half_006ea44c]
        cmp	dword ptr [esp + 038h], 0bh
        fstp	dword ptr [esp + 044h]
        fld	dword ptr [track_path_constant_006f40a8]
        fmul	dword ptr [surface_quarter_006ea50c]
        fstp	dword ptr [esp + 03ch]
        je branch_0050b42c
        fstp	st(0)
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 0ch]
    branch_0050b351:
        fld	dword ptr [esp + 044h]
        fmul	dword ptr [esp + 044h]
        mov	eax, dword ptr [esp + 044h]
        push	eax
        push	ecx
        fst	dword ptr [esp + 050h]
        fmul	dword ptr [esp + 048h]
        fstp	dword ptr [esp + 058h]
        fld	dword ptr [esp + 058h]
        fsub	st(0), st(1)
        fld	dword ptr [track_path_field_00749478]
        fmul	dword ptr [esp + 04ch]
        fmul	dword ptr [esp + 04ch]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp]
        fstp	st(0)
        call evaluate_track_path_lift_0050b4c0
        mov	ecx, dword ptr [edi + 04ch]
        fstp	dword ptr [esp + 040h]
        push	ecx
        call track_material_grip_005100c0
        fmul	dword ptr [esp + 044h]
        add	esp, 0ch
        fstp	dword ptr [esp + 038h]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 0ch]
        fld	dword ptr [esp + 048h]
        fmul	dword ptr [esp + 054h]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 018h]
        fsubp	st(1), st(0)
        fabs
        fld	dword ptr [esp + 050h]
        fsub	st(0), st(2)
        fld	dword ptr [track_path_field_00749478]
        fmul	dword ptr [esp + 044h]
        fmul	dword ptr [esp + 044h]
        fsubp	st(1), st(0)
        fmul	dword ptr [esp + 038h]
        fcompp
        fnstsw	ax
        and	eax, 0100h
        jne branch_0050b3f2
        fld	dword ptr [esp + 03ch]
        fadd	dword ptr [esp + 044h]
        jmp branch_0050b3fa
    branch_0050b3f2:
        fld	dword ptr [esp + 044h]
        fsub	dword ptr [esp + 03ch]
    branch_0050b3fa:
        fstp	dword ptr [esp + 044h]
        fld	dword ptr [esp + 03ch]
        fmul	dword ptr [track_half_006ea44c]
        fst	dword ptr [esp + 03ch]
        fcomp	dword ptr [track_path_constant_006f40ac]
        fnstsw	ax
        and	eax, 04100h
        je branch_0050b351
        fstp	st(0)
        fld	dword ptr [esp + 044h]
        pop	edi
        pop	esi
        pop	ebx
        add	esp, 028h
        ret
    branch_0050b42c:
        mov	esi, dword ptr [esp + 04ch]
        mov	edx, dword ptr [edi + 034h]
        mov	ecx, dword ptr [edi + 038h]
        mov	dword ptr [esp + 028h], edx
        fld	dword ptr [esi]
        fmul	dword ptr [track_child_forward_scale_006f410c]
        push	eax
        lea	edx, [esp + 014h]
        lea	eax, [esp + 02ch]
        push	edx
        push	eax
        mov	dword ptr [esp + 038h], ecx
        fst	dword ptr [esp + 050h]
        fmul	dword ptr [esp + 050h]
        fmul	dword ptr [esp + 060h]
        fmul	dword ptr [track_path_constant_006f4108]
        fld	st(0)
        fmul	st(0), st(2)
        fstp	dword ptr [esp + 028h]
        fld	dword ptr [esp + 020h]
        fmul	st(0), st(1)
        fstp	dword ptr [esp + 02ch]
        fmul	dword ptr [esp + 024h]
        fstp	dword ptr [esp + 030h]
        fstp	st(0)
        call nr2003::core::build_track_reset_axes_005f5ce0
        fld	dword ptr [esp + 024h]
        fmul	dword ptr [esp + 030h]
        fld	dword ptr [esp + 020h]
        fmul	dword ptr [esp + 02ch]
        add	esp, 0ch
        faddp	st(1), st(0)
        fld	dword ptr [esp + 010h]
        fmul	dword ptr [esp + 01ch]
        pop	edi
        faddp	st(1), st(0)
        fstp	dword ptr [esi + 08h]
        fld	dword ptr [esp + 040h]
        pop	esi
        pop	ebx
        add	esp, 028h
        ret
    }
}

// Main 0050B530, 942 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl solve_track_path_secondary_0050b530(std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {
        sub	esp, 040h
        mov	eax, dword ptr [esp + 048h]
        push	ebx
        push	ebp
        mov	ebp, dword ptr [esp + 058h]
        push	esi
        mov	esi, dword ptr [esp + 06ch]
        fld	dword ptr [ebp]
        fsub	dword ptr [eax]
        push	edi
        push	esi
        fstp	dword ptr [esi]
        fld	dword ptr [ebp + 04h]
        fsub	dword ptr [eax + 04h]
        fstp	dword ptr [esi + 04h]
        fld	dword ptr [ebp + 08h]
        fsub	dword ptr [eax + 08h]
        fstp	dword ptr [esi + 08h]
        call normalize_track_vector_005f6a70
        mov	ebx, dword ptr [esp + 060h]
        mov	eax, dword ptr [esi + 08h]
        mov	dword ptr [esp + 014h], eax
        mov	eax, dword ptr [esp + 068h]
        fld	dword ptr [ebx + 024h]
        fmul	dword ptr [esi + 04h]
        fld	dword ptr [esi]
        lea	edi, [ebx + 024h]
        mov	ecx, dword ptr [ebx + 02ch]
        add	esp, 04h
        mov	dword ptr [esp + 070h], ecx
        fmul	dword ptr [edi + 04h]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp + 01ch]
        fld	dword ptr [esi + 08h]
        fmul	dword ptr [edi + 04h]
        fld	dword ptr [edi + 08h]
        fmul	dword ptr [esi + 04h]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp + 014h]
        fld	dword ptr [esi]
        fmul	dword ptr [edi + 08h]
        fld	dword ptr [esi + 08h]
        fmul	dword ptr [edi]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp + 018h]
        fld	dword ptr [eax]
        fsub	dword ptr [esi]
        fld	dword ptr [eax + 04h]
        fsub	dword ptr [esi + 04h]
        fld	dword ptr [eax + 08h]
        fsub	dword ptr [esi + 08h]
        fstp	dword ptr [esp + 04ch]
        fld	dword ptr [ebp]
        fsub	dword ptr [ebx]
        fld	dword ptr [ebp + 04h]
        fsub	dword ptr [ebx + 04h]
        fld	dword ptr [ebp + 08h]
        fsub	dword ptr [ebx + 08h]
        fld	st(0)
        fmul	st(0), st(1)
        fld	st(2)
        fmul	st(0), st(3)
        faddp	st(1), st(0)
        fld	st(3)
        fmul	st(0), st(4)
        faddp	st(1), st(0)
        fsqrt
        fstp	dword ptr [esp + 05ch]
        fstp	st(0)
        fstp	st(0)
        fstp	st(0)
        fld	dword ptr [track_one_006e97d8]
        fdiv	dword ptr [esp + 05ch]
        fstp	dword ptr [esp + 060h]
        fxch	st(1)
        fmul	dword ptr [esp + 060h]
        fstp	dword ptr [esp + 044h]
        fmul	dword ptr [esp + 060h]
        fld	dword ptr [esp + 04ch]
        fmul	dword ptr [esp + 060h]
        mov	eax, dword ptr [esp + 06ch]
        mov	edx, dword ptr [track_path_field_00b8fac0]
        fld	st(1)
        fmul	dword ptr [esp + 018h]
        fld	dword ptr [esp + 044h]
        fmul	dword ptr [esp + 014h]
        faddp	st(1), st(0)
        fld	st(1)
        fmul	dword ptr [esp + 01ch]
        faddp	st(1), st(0)
        fstp	dword ptr [esp + 058h]
        fld	dword ptr [esp + 058h]
        fstp	dword ptr [edx + 4*eax]
        mov	ecx, dword ptr [track_path_field_00b8fabc]
        fmul	dword ptr [edi + 08h]
        fxch	st(1)
        fmul	dword ptr [edi + 04h]
        faddp	st(1), st(0)
        fld	dword ptr [esp + 044h]
        fmul	dword ptr [edi]
        faddp	st(1), st(0)
        fst	dword ptr [esp + 060h]
        fstp	dword ptr [ecx + 4*eax]
        cmp	dword ptr [esp + 054h], 0bh
        je branch_0050b8ca
        fld	dword ptr [esp + 078h]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050b7e7
        fld	dword ptr [esp + 060h]
        fmul	dword ptr [esp + 078h]
        mov	edx, dword ptr [esp + 078h]
        push	edx
        push	ecx
        fmul	dword ptr [esp + 080h]
        fstp	dword ptr [esp + 068h]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 078h]
        fsubr	dword ptr [esp + 068h]
        fld	dword ptr [track_path_field_00749478]
        fmul	dword ptr [esp + 080h]
        fmul	dword ptr [esp + 080h]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp]
        call evaluate_track_path_lift_0050b4c0
        mov	eax, dword ptr [ebx + 04ch]
        fstp	dword ptr [esp + 06ch]
        push	eax
        call track_material_grip_005100c0
        fmul	dword ptr [esp + 070h]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 07ch]
        add	esp, 0ch
        fsubr	dword ptr [esp + 060h]
        fld	dword ptr [track_path_field_00749478]
        fmul	dword ptr [esp + 078h]
        fmul	dword ptr [esp + 078h]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp + 070h]
        fld	dword ptr [coefficient_records_0074aa70+0640h]
        fmul	dword ptr [esp + 070h]
        fmulp	st(1), st(0)
        fld	dword ptr [esp + 058h]
        fmul	dword ptr [esp + 078h]
        fmul	dword ptr [esp + 078h]
        fld	dword ptr [esp + 01ch]
        fmul	dword ptr [track_path_divisor_006f40b0]
        fsubp	st(1), st(0)
        fabs
        fld	dword ptr [track_path_constant_006f411c]
        fmul	st(0), st(1)
        fstp	dword ptr [esp + 060h]
        fld	st(1)
        fcomp	st(1)
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050b75a
        fdiv	st(0), st(1)
        fld	st(0)
        fmul	st(0), st(1)
        fsubr	dword ptr [track_one_006e97d8]
        fmul	dword ptr [track_path_field_0074946c]
        fmul	st(0), st(2)
        fsubr	dword ptr [esp + 060h]
        fstp	dword ptr [esp + 060h]
    branch_0050b75a:
        fstp	st(0)
        fstp	st(0)
        fld	dword ptr [track_path_field_0074947c]
        fmul	dword ptr [esp + 078h]
        mov	ecx, dword ptr [ebx + 04ch]
        push	ecx
        fmul	dword ptr [esp + 07ch]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 014h]
        faddp	st(1), st(0)
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [track_path_constant_006f4118]
        faddp	st(1), st(0)
        fstp	dword ptr [esp + 070h]
        call nr2003::core::model_frame_scale_00579ef0
        fmul	dword ptr [esp + 07ch]
        mov	edx, dword ptr [ebx + 04ch]
        push	edx
        fmul	dword ptr [esp + 080h]
        fstp	dword ptr [esp + 06ch]
        call nr2003::core::model_frame_offset_00579ee0
        fadd	dword ptr [esp + 06ch]
        add	esp, 08h
        fdiv	dword ptr [track_path_field_00749488]
        fmul	dword ptr [esp + 070h]
        fsubr	dword ptr [esp + 06ch]
        fadd	dword ptr [esp + 060h]
        fld	dword ptr [esp + 05ch]
        fdiv	dword ptr [esp + 078h]
        fmulp	st(1), st(0)
        fsubr	dword ptr [esp + 078h]
        fld	dword ptr [esp + 074h]
        fcomp	st(1)
        fnstsw	ax
        test	ah, 05h
        jnp branch_0050b7e5
        fstp	dword ptr [esp + 074h]
        jmp branch_0050b7e7
    branch_0050b7e5:
        fstp	st(0)
    branch_0050b7e7:
        fld	dword ptr [esp + 074h]
        fmul	dword ptr [track_child_update_speed_bias_006efe48]
        mov	eax, dword ptr [ebx + 034h]
        mov	ecx, dword ptr [ebx + 038h]
        mov	dword ptr [esp + 038h], eax
        lea	edx, [esp + 02ch]
        fld	st(0)
        fmul	dword ptr [esi]
        push	edi
        lea	eax, [esp + 03ch]
        push	edx
        push	eax
        mov	dword ptr [esp + 048h], ecx
        fstp	dword ptr [esp + 02ch]
        fld	st(0)
        fmul	dword ptr [esi + 04h]
        fstp	dword ptr [esp + 030h]
        fmul	dword ptr [esi + 08h]
        fstp	dword ptr [esp + 034h]
        fld	dword ptr [esp + 064h]
        fmul	dword ptr [esp + 080h]
        fmul	dword ptr [esp + 080h]
        fmul	dword ptr [track_path_constant_006f4108]
        fld	dword ptr [esp + 020h]
        fmul	st(0), st(1)
        fstp	dword ptr [esp + 050h]
        fld	dword ptr [esp + 024h]
        fmul	st(0), st(1)
        fstp	dword ptr [esp + 054h]
        fmul	dword ptr [esp + 028h]
        fstp	dword ptr [esp + 058h]
        call nr2003::core::build_track_reset_axes_005f5ce0
        fld	dword ptr [esp + 04ch]
        fmul	dword ptr [esp + 034h]
        fld	dword ptr [esp + 030h]
        fmul	dword ptr [esp + 048h]
        mov	eax, dword ptr [esp + 074h]
        add	esp, 0ch
        faddp	st(1), st(0)
        fld	dword ptr [esp + 020h]
        fmul	dword ptr [esp + 038h]
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        faddp	st(1), st(0)
        fstp	dword ptr [eax]
        fld	dword ptr [esp + 024h]
        fmul	dword ptr [esp + 018h]
        fld	dword ptr [esp + 020h]
        fmul	dword ptr [esp + 014h]
        faddp	st(1), st(0)
        fld	dword ptr [esp + 01ch]
        fmul	dword ptr [esp + 010h]
        faddp	st(1), st(0)
        fstp	dword ptr [eax + 04h]
        fld	dword ptr [esp + 024h]
        fmul	dword ptr [esp + 03ch]
        fld	dword ptr [esp + 020h]
        fmul	dword ptr [esp + 038h]
        faddp	st(1), st(0)
        fld	dword ptr [esp + 01ch]
        fmul	dword ptr [esp + 034h]
        faddp	st(1), st(0)
        fstp	dword ptr [eax + 08h]
        fld	dword ptr [esp + 064h]
        add	esp, 040h
        ret
    branch_0050b8ca:
        mov	ecx, dword ptr [esp + 068h]
        pop	edi
        pop	esi
        pop	ebp
        fld	dword ptr [ecx]
        fmul	dword ptr [track_child_forward_scale_006f410c]
        pop	ebx
        add	esp, 040h
        ret
    }
}

// Main 0050BAF0, 821 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl evaluate_track_path_response_0050baf0(std::uint32_t,std::uint32_t,float) {
    __asm {
        sub	esp, 0f0h
        fld	dword ptr [track_path_field_0074947c]
        fmul	dword ptr [esp + 0fch]
        push	esi
        mov	esi, dword ptr [esp + 0fch]
        push	edi
        mov	edi, dword ptr [esp + 0fch]
        fmul	dword ptr [esp + 0104h]
        lea	eax, [8*esi]
        push	00h
        sub	eax, esi
        sub	esp, 08h
        lea	ecx, [esp + 054h]
        fstp	dword ptr [esp + 038h]
        fld	dword ptr [edi + 4*eax + 014h]
        fstp	dword ptr [esp + 04h]
        fild	dword ptr [esp + 010ch]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        push	ecx
        call calculate_track_frame_005f5960
        mov	edx, dword ptr [esp + 08ch]
        mov	eax, dword ptr [esp + 090h]
        mov	dword ptr [esp + 040h], edx
        lea	ecx, [esp + 07ch]
        mov	dword ptr [esp + 044h], eax
        lea	edx, [esp + 04ch]
        push	ecx
        lea	eax, [esp + 044h]
        push	edx
        push	eax
        call nr2003::core::build_track_reset_axes_005f5ce0
        mov	ecx, dword ptr [esp + 060h]
        mov	edx, dword ptr [esp + 054h]
        mov	dword ptr [esp + 030h], ecx
        mov	ecx, dword ptr [track_path_field_00b8fac0]
        mov	dword ptr [esp + 034h], edx
        mov	edx, dword ptr [track_path_field_00b8fabc]
        fld	dword ptr [ecx + 4*esi]
        mov	eax, dword ptr [esp + 090h]
        add	esp, 01ch
        fstp	dword ptr [esp + 08h]
        fld	dword ptr [edx + 4*esi]
        fmul	dword ptr [esp + 0104h]
        mov	dword ptr [esp + 010h], eax
        mov	eax, dword ptr [esp + 0104h]
        push	eax
        push	ecx
        fmul	dword ptr [esp + 010ch]
        fstp	dword ptr [esp + 014h]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 07ch]
        fsubr	dword ptr [esp + 014h]
        fld	dword ptr [track_path_field_00749478]
        fmul	dword ptr [esp + 010ch]
        fmul	dword ptr [esp + 010ch]
        fsubp	st(1), st(0)
        fstp	dword ptr [esp]
        call evaluate_track_path_lift_0050b4c0
        mov	ecx, dword ptr [esp + 09ch]
        fstp	dword ptr [esp + 024h]
        push	ecx
        call track_material_grip_005100c0
        fmul	dword ptr [esp + 028h]
        add	esp, 0ch
        fstp	dword ptr [esp + 01ch]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 010h]
        fsubr	dword ptr [esp + 0ch]
        fld	dword ptr [track_path_field_00749478]
        fmul	dword ptr [esp + 0104h]
        fmul	dword ptr [esp + 0104h]
        fsubp	st(1), st(0)
        fst	dword ptr [esp + 0ch]
        fcomp	dword ptr [model_prepare_scalar_00b8f258]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050bc50
        mov	edx, dword ptr [esp + 0ch]
        mov	dword ptr [model_prepare_scalar_00b8f258], edx
    branch_0050bc50:
        fld	dword ptr [esp + 0ch]
        fmul	dword ptr [esp + 01ch]
        fstp	dword ptr [esp + 010h]
        fld	dword ptr [esp + 08h]
        fmul	dword ptr [esp + 0104h]
        fmul	dword ptr [esp + 0104h]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 014h]
        fsubp	st(1), st(0)
        fabs
        fld	dword ptr [track_path_constant_006f411c]
        fmul	st(0), st(1)
        fstp	dword ptr [esp + 08h]
        fld	dword ptr [esp + 010h]
        fcomp	st(1)
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050bd21
        fdiv	dword ptr [esp + 010h]
        mov	eax, dword ptr [esp + 01ch]
        push	eax
        fld	st(0)
        fmulp	st(1), st(0)
        fsubr	dword ptr [track_one_006e97d8]
        fsqrt
        fmul	dword ptr [track_path_field_0074946c]
        fmul	dword ptr [esp + 014h]
        fadd	dword ptr [esp + 0ch]
        fld	dword ptr [esp + 030h]
        fadd	st(0), st(1)
        fmul	dword ptr [coefficient_records_0074aa70+0100h]
        fsubr	st(0), st(1)
        fstp	dword ptr [esp + 0ch]
        fstp	st(0)
        call evaluate_track_path_drag_0050a170
        fmul	dword ptr [esp + 014h]
        fld	dword ptr [esp + 0ch]
        add	esp, 04h
        fcomp	st(1)
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050bcf3
        fstp	dword ptr [esp + 08h]
        jmp branch_0050bcf5
    branch_0050bcf3:
        fstp	st(0)
    branch_0050bcf5:
        fld	dword ptr [track_path_field_00b8f808]
        fdiv	dword ptr [esp + 0104h]
        fld	dword ptr [track_path_divisor_006f40b0]
        fchs
        fmulp	st(1), st(0)
        fld	dword ptr [esp + 08h]
        fcomp	st(1)
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050bd21
        fstp	dword ptr [esp + 08h]
        jmp branch_0050bd23
    branch_0050bd21:
        fstp	st(0)
    branch_0050bd23:
        lea	eax, [esi + 01h]
        push	00h
        cdq
        idiv	dword ptr [track_frame_row_00b8faa0]
        sub	esp, 08h
        mov	dword ptr [esp + 020h], edx
        lea	ecx, [8*edx]
        sub	ecx, edx
        lea	edx, [esp + 0ach]
        fld	dword ptr [edi + 4*ecx + 014h]
        fstp	dword ptr [esp + 04h]
        fild	dword ptr [esp + 020h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        push	edx
        call calculate_track_frame_005f5960
        fld	dword ptr [esp + 0b0h]
        fsub	dword ptr [esp + 058h]
        mov	eax, dword ptr [esp + 0a4h]
        push	eax
        fstp	dword ptr [esp + 034h]
        fld	dword ptr [esp + 0b8h]
        fsub	dword ptr [esp + 060h]
        fstp	dword ptr [esp + 038h]
        fld	dword ptr [esp + 0bch]
        fsub	dword ptr [esp + 064h]
        fstp	dword ptr [esp + 03ch]
        fld	dword ptr [esp + 02ch]
        fadd	dword ptr [track_path_constant_006f4118]
        fmul	dword ptr [track_path_divisor_006f40b0]
        fadd	dword ptr [esp + 040h]
        fstp	dword ptr [esp + 028h]
        call nr2003::core::model_frame_scale_00579ef0
        fmul	dword ptr [esp + 0118h]
        mov	ecx, dword ptr [esp + 0a8h]
        push	ecx
        fmul	dword ptr [esp + 011ch]
        fstp	dword ptr [esp + 030h]
        call nr2003::core::model_frame_offset_00579ee0
        fadd	dword ptr [esp + 030h]
        add	esp, 018h
        fdiv	dword ptr [track_path_field_00749488]
        pop	edi
        pop	esi
        fmul	dword ptr [esp + 04h]
        fsubr	dword ptr [esp + 0ch]
        // fadd	dword ptr [esp]
        _emit 0d8h
        _emit 044h
        _emit 024h
        _emit 000h
        fld	dword ptr [esp + 020h]
        fmul	dword ptr [esp + 020h]
        fld	dword ptr [esp + 01ch]
        fmul	dword ptr [esp + 01ch]
        faddp	st(1), st(0)
        fld	dword ptr [esp + 018h]
        fmul	dword ptr [esp + 018h]
        faddp	st(1), st(0)
        fsqrt
        fst	dword ptr [esp + 010h]
        fdiv	dword ptr [esp + 0fch]
        fmulp	st(1), st(0)
        fmul	dword ptr [track_child_update_speed_bias_006efe48]
        add	esp, 0f0h
        ret
    }
}

}
#pragma runtime_checks("", restore)
