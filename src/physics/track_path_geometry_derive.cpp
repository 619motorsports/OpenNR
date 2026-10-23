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

// Main 0050BFE0, 1611 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __thiscall TrackPathGeometry::derive_0050bfe0(std::int32_t) {
    __asm {
        sub	esp, 0f4h
        xor	eax, eax
        push	ebx
        mov	ebx, ecx
        push	ebp
        push	esi
        push	edi
        lea	ecx, [ebx + 0ch]
    branch_0050bff1:
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ecx - 04h]
        add	edx, eax
        add	ecx, 01ch
        lea	esi, [8*edx]
        sub	esi, edx
        fstp	dword ptr [ebx + 4*esi + 08h]
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ecx - 01ch]
        add	edx, eax
        lea	esi, [8*edx]
        sub	esi, edx
        fstp	dword ptr [ebx + 4*esi + 0ch]
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ecx - 014h]
        add	edx, eax
        lea	esi, [8*edx]
        sub	esi, edx
        inc	eax
        cmp	eax, 02h
        fstp	dword ptr [ebx + 4*esi + 014h]
        jl branch_0050bff1
        mov	esi, dword ptr [esp + 0108h]
        mov	ecx, ebx
        push	esi
        call derive_track_path_controls_0050a230
        push	esi
        mov	ecx, ebx
        call derive_track_path_offsets_0050be30
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        xor	edi, edi
        test	ecx, ecx
        lea	edx, [ecx - 01h]
        jle branch_0050c0ed
        lea	eax, [8*edx]
        mov	ebp, 0fffffff0h
        sub	eax, edx
        lea	esi, [ebx + 010h]
        shl	eax, 02h
        sub	ebp, ebx
    branch_0050c082:
        fld	dword ptr [eax + ebx + 010h]
        fld	st(0)
        fsub	dword ptr [esi]
        fabs
        fcomp	qword ptr [track_path_constant_006f4150]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050c0be
        lea	eax, [edi + 01h]
        cdq
        idiv	ecx
        lea	eax, [8*edx]
        sub	eax, edx
        fld	dword ptr [ebx + 4*eax + 010h]
        fadd	st(0), st(1)
        fmul	dword ptr [track_half_006ea44c]
        fstp	dword ptr [esi]
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
    branch_0050c0be:
        cmp	dword ptr [esp + 0108h], 0bh
        fstp	st(0)
        jne branch_0050c0db
        mov	edx, dword ptr [track_path_field_00b8faa8]
        mov	ecx, dword ptr [esi]
        mov	dword ptr [edx + 4*edi], ecx
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
    branch_0050c0db:
        lea	eax, [esi + ebp]
        inc	edi
        add	esi, 01ch
        cmp	edi, ecx
        jl branch_0050c082
        mov	esi, dword ptr [esp + 0108h]
    branch_0050c0ed:
        cmp	esi, 0bh
        jne branch_0050c453
        fld	dword ptr [track_path_density_00b8f814]
        fmul	dword ptr [track_zero_006ea454]
        fstp	dword ptr [esp + 014h]
        fld	dword ptr [esp + 014h]
        fistp	dword ptr [esp + 018h]
        mov	eax, dword ptr [esp + 018h]
        push	00h
        lea	edx, [esp + 058h]
        lea	ecx, [8*eax]
        sub	ecx, eax
        push	ecx
        fld	dword ptr [ebx + 4*ecx + 014h]
        fstp	dword ptr [esp]
        push	00h
        push	edx
        call calculate_track_frame_005f5960
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        add	esp, 010h
        xor	esi, esi
        test	ecx, ecx
        jle branch_0050c339
        lea	eax, [ebx + 018h]
        mov	dword ptr [esp + 014h], eax
    branch_0050c14b:
        lea	ebp, [esi + 01h]
        mov	eax, ebp
        cdq
        idiv	ecx
        mov	edi, edx
        test	edi, edi
        mov	dword ptr [esp + 010h], edi
        jne branch_0050c166
        mov	edi, 01h
        mov	dword ptr [esp + 010h], edi
    branch_0050c166:
        fild	dword ptr [esp + 010h]
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp + 010h]
        fld	dword ptr [track_path_density_00b8f814]
        fmul	dword ptr [esp + 010h]
        fstp	dword ptr [esp + 028h]
        fld	dword ptr [esp + 028h]
        fistp	dword ptr [esp + 038h]
        mov	eax, dword ptr [esp + 038h]
        mov	edx, dword ptr [esp + 010h]
        push	00h
        lea	ecx, [8*eax]
        sub	ecx, eax
        lea	eax, [esp + 0b0h]
        push	ecx
        fld	dword ptr [ebx + 4*ecx + 014h]
        fstp	dword ptr [esp]
        push	edx
        push	eax
        call calculate_track_frame_005f5960
        mov	ecx, dword ptr [esp + 098h]
        mov	edx, dword ptr [esp + 09ch]
        mov	dword ptr [esp + 04ch], ecx
        lea	eax, [esp + 088h]
        mov	dword ptr [esp + 050h], edx
        lea	ecx, [esp + 058h]
        push	eax
        lea	edx, [esp + 050h]
        push	ecx
        push	edx
        call nr2003::core::build_track_reset_axes_005f5ce0
        fld	dword ptr [esp + 0c8h]
        fsub	dword ptr [esp + 070h]
        mov	eax, dword ptr [esp + 060h]
        mov	ecx, dword ptr [esp + 030h]
        mov	dword ptr [esp + 038h], eax
        lea	eax, [8*edi]
        mov	edx, dword ptr [ecx]
        sub	eax, edi
        fstp	dword ptr [esp + 048h]
        fld	dword ptr [esp + 0cch]
        fsub	dword ptr [esp + 074h]
        mov	ecx, dword ptr [track_path_field_00b8fabc]
        mov	dword ptr [esp + 034h], edx
        mov	edx, dword ptr [esp + 0bch]
        push	edx
        fstp	dword ptr [esp + 050h]
        fld	dword ptr [esp + 0d4h]
        fsub	dword ptr [esp + 07ch]
        fstp	dword ptr [esp + 054h]
        fld	dword ptr [ebx + 4*eax + 018h]
        fstp	dword ptr [esp + 040h]
        fld	dword ptr [esp + 038h]
        fmul	dword ptr [track_child_forward_scale_006f410c]
        fstp	dword ptr [esp + 030h]
        fld	dword ptr [ecx + 4*esi]
        fmul	dword ptr [esp + 030h]
        fmul	dword ptr [esp + 030h]
        fld	dword ptr [esp + 0a0h]
        fmul	dword ptr [track_path_divisor_006f40b0]
        fsubp	st(1), st(0)
        fld	dword ptr [esp + 030h]
        fmul	dword ptr [esp + 030h]
        fmul	dword ptr [track_path_field_00749478]
        fsubp	st(1), st(0)
        fmul	dword ptr [track_path_constant_006f4108]
        fstp	dword ptr [esp + 044h]
        call nr2003::core::model_frame_scale_00579ef0
        fmul	dword ptr [esp + 030h]
        mov	eax, dword ptr [esp + 0c0h]
        push	eax
        fmul	dword ptr [esp + 034h]
        fstp	dword ptr [esp + 04ch]
        call nr2003::core::model_frame_offset_00579ee0
        fadd	dword ptr [esp + 04ch]
        add	esp, 024h
        fdiv	dword ptr [track_path_field_00749488]
        mov	ecx, dword ptr [track_path_field_00b8faac]
        lea	edi, [esp + 054h]
        fmul	dword ptr [esp + 024h]
        fld	dword ptr [esp + 034h]
        fmul	dword ptr [esp + 034h]
        fld	dword ptr [esp + 030h]
        fmul	dword ptr [esp + 030h]
        faddp	st(1), st(0)
        fld	dword ptr [esp + 02ch]
        fmul	dword ptr [esp + 02ch]
        faddp	st(1), st(0)
        fsqrt
        fst	dword ptr [esp + 024h]
        fdivr	dword ptr [esp + 018h]
        fld	dword ptr [esp + 020h]
        fsub	dword ptr [esp + 018h]
        fmulp	st(1), st(0)
        fld	dword ptr [track_path_field_0074947c]
        fmul	dword ptr [esp + 018h]
        fmul	dword ptr [esp + 018h]
        fsubp	st(1), st(0)
        fld	dword ptr [esp + 01ch]
        fmul	dword ptr [track_pair_small_006e9814]
        fsubp	st(1), st(0)
        fsub	dword ptr [track_path_constant_006f4148]
        faddp	st(1), st(0)
        fstp	dword ptr [ecx + 4*esi]
        mov	ecx, 016h
        lea	esi, [esp + 0ach]
        rep movsd
        mov	ecx, dword ptr [esp + 014h]
        mov	esi, ebp
        add	ecx, 01ch
        mov	dword ptr [esp + 014h], ecx
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        cmp	esi, ecx
        jl branch_0050c14b
    branch_0050c339:
        xor	edi, edi
        test	ecx, ecx
        jle branch_0050c453
        mov	esi, dword ptr [track_path_field_00b8faac]
    branch_0050c349:
        lea	ebp, [edi + 02h]
        lea	eax, [ebp - 01h]
        cdq
        idiv	ecx
        mov	eax, ebp
        fld	dword ptr [esi + 4*edx]
        cdq
        fsub	dword ptr [esi + 4*edi]
        idiv	ecx
        fld	dword ptr [esi + 4*edx]
        fsub	dword ptr [esi + 4*edi]
        fstp	dword ptr [esp + 014h]
        fld	st(0)
        fabs
        fcom	qword ptr [track_path_constant_006f4140]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050c393
        fld	dword ptr [esp + 014h]
        fabs
        fcompp
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050c395
        fstp	st(0)
        fld	dword ptr [esp + 014h]
        jmp branch_0050c395
    branch_0050c393:
        fstp	st(0)
    branch_0050c395:
        fabs
        fcomp	qword ptr [track_path_constant_006f4138]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050c44a
        fld	dword ptr [track_path_constant_006f4134]
        or	eax, -01h
        mov	ebp, 02h
        mov	dword ptr [esp + 018h], eax
        mov	dword ptr [esp + 010h], eax
    branch_0050c3c0:
        lea	eax, [edi + ebp]
        cdq
        idiv	ecx
        fld	dword ptr [esi + 4*edx]
        fsub	dword ptr [esi + 4*edi]
        fabs
        fst	dword ptr [esp + 014h]
        fcomp	dword ptr [track_path_constant_006f4130]
        fnstsw	ax
        test	ah, 05h
        jp branch_0050c3f8
        fld	dword ptr [esp + 014h]
        fcompp
        fnstsw	ax
        test	ah, 05h
        jp branch_0050c400
        fld	dword ptr [esp + 014h]
        mov	dword ptr [esp + 018h], ebp
        mov	dword ptr [esp + 010h], edx
    branch_0050c3f8:
        inc	ebp
        cmp	ebp, 08h
        jl branch_0050c3c0
        fstp	st(0)
    branch_0050c400:
        mov	eax, dword ptr [esp + 010h]
        test	eax, eax
        jl branch_0050c44a
        fld	dword ptr [esi + 4*eax]
        fsub	dword ptr [esi + 4*edi]
        fidiv	dword ptr [esp + 018h]
        mov	eax, dword ptr [esp + 018h]
        mov	ebp, 01h
        cmp	eax, ebp
        fstp	dword ptr [esp + 01ch]
        fld	dword ptr [esi + 4*edi]
        jle branch_0050c448
    branch_0050c426:
        lea	eax, [edi + ebp]
        cdq
        fadd	dword ptr [esp + 01ch]
        idiv	ecx
        mov	eax, dword ptr [esp + 018h]
        inc	ebp
        cmp	ebp, eax
        fst	dword ptr [esi + 4*edx]
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        mov	esi, dword ptr [track_path_field_00b8faac]
        jl branch_0050c426
    branch_0050c448:
        fstp	st(0)
    branch_0050c44a:
        inc	edi
        cmp	edi, ecx
        jl branch_0050c349
    branch_0050c453:
        fld	dword ptr [ebx + 08h]
        lea	edx, [8*ecx]
        lea	edi, [ebx + 010h]
        sub	edx, ecx
        xor	ebp, ebp
        fstp	dword ptr [ebx + 4*edx + 08h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        mov	dword ptr [esp + 014h], ebp
        fld	dword ptr [ebx + 0ch]
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx + 0ch]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [edi]
        lea	edx, [8*eax]
        sub	edx, eax
        fstp	dword ptr [ebx + 4*edx + 010h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 018h]
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx + 018h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 024h]
        lea	edx, [8*eax]
        sub	edx, eax
        fstp	dword ptr [ebx + 4*edx + 024h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 028h]
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx + 028h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 02ch]
        lea	edx, [8*eax]
        sub	edx, eax
        fstp	dword ptr [ebx + 4*edx + 02ch]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 034h]
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx + 034h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        test	eax, eax
        jle branch_0050c5d0
        mov	esi, edi
    branch_0050c50d:
        fld	dword ptr [esi - 04h]
        fdiv	dword ptr [esi - 08h]
        push	ecx
        fstp	dword ptr [esi - 04h]
        fld	dword ptr [esi - 08h]
        fld	st(0)
        fmul	st(0), st(1)
        fdivr	dword ptr [esi]
        fstp	dword ptr [esi]
        fstp	st(0)
        fld	dword ptr [esi + 08h]
        fmul	dword ptr [track_five_006ea514]
        fild	dword ptr [esp + 018h]
        fmul	dword ptr [track_path_constant_006f4098]
        fsub	st(0), st(1)
        fstp	dword ptr [esp]
        fstp	st(0)
        call nr2003::core::track_position_wrap_0051700a
        fmul	dword ptr [track_path_density_00b8f814]
        add	esp, 04h
        fstp	dword ptr [esp + 01ch]
        fld	dword ptr [esp + 01ch]
        fistp	dword ptr [esp + 020h]
        mov	eax, dword ptr [esp + 020h]
        lea	edx, [8*eax]
        sub	edx, eax
        fld	dword ptr [ebx + 4*edx + 018h]
        fld	dword ptr [esi + 08h]
        fld	st(0)
        fmul	st(0), st(1)
        fld	st(2)
        fmul	st(0), st(3)
        fdivp	st(1), st(0)
        fmul	dword ptr [esi]
        fstp	dword ptr [esi]
        fstp	st(0)
        fstp	st(0)
        fld	dword ptr [esi]
        fcomp	dword ptr [track_zero_006ea454]
        fld	dword ptr [esi]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050c5a6
        fcomp	dword ptr [particle_merge_minimum_006f412c]
        fnstsw	ax
        test	ah, 05h
        jp branch_0050c5bb
        mov	dword ptr [esi], 03089705fh
        jmp branch_0050c5bb
    branch_0050c5a6:
        fcomp	dword ptr [track_path_constant_006f4128]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050c5bb
        mov	dword ptr [esi], 0b089705fh
    branch_0050c5bb:
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        inc	ebp
        add	esi, 01ch
        cmp	ebp, eax
        mov	dword ptr [esp + 014h], ebp
        jl branch_0050c50d
    branch_0050c5d0:
        fld	dword ptr [ebx + 0ch]
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx + 0ch]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [edi]
        lea	edx, [8*eax]
        pop	edi
        sub	edx, eax
        pop	esi
        fstp	dword ptr [ebx + 4*edx + 010h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        pop	ebp
        fld	dword ptr [ebx + 028h]
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx + 028h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 02ch]
        lea	edx, [8*eax]
        sub	edx, eax
        fstp	dword ptr [ebx + 4*edx + 02ch]
        pop	ebx
        add	esp, 0f4h
        ret	04h
    }
}

// Main 0050B8E0, 524 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __fastcall derive_track_path_distance_0050b8e0(void*,void*,std::uint32_t) {
    __asm {
        sub	esp, 011ch
        push	ebx
        push	esi
        mov	ebx, ecx
        xor	eax, eax
        push	edi
        push	eax
        fld	dword ptr [ebx + 014h]
        push	ecx
        mov	dword ptr [ebx + 01ch], eax
        fstp	dword ptr [esp]
        mov	dword ptr [ebx + 020h], eax
        push	eax
        lea	eax, [esp + 02ch]
        mov	dword ptr [esp + 018h], 00h
        push	eax
        mov	dword ptr [esp + 020h], 00h
        call calculate_track_frame_005f5960
        mov	ecx, 016h
        lea	esi, [esp + 030h]
        lea	edi, [esp + 0e0h]
        mov	eax, 01h
        rep movsd
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        add	esp, 010h
        cmp	ecx, eax
        mov	dword ptr [esp + 014h], eax
        jle branch_0050ba35
        mov	esi, dword ptr [esp + 012ch]
        push	ebp
        sub	esi, ebx
        lea	ebp, [ebx + 034h]
        mov	dword ptr [esp + 01ch], esi
        jmp branch_0050b959
    branch_0050b955:
        mov	esi, dword ptr [esp + 01ch]
    branch_0050b959:
        fild	dword ptr [esp + 018h]
        push	ecx
        fmul	dword ptr [track_path_constant_006f4098]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        fstp	dword ptr [esp + 024h]
        fld	dword ptr [ebp - 04h]
        add	esp, 04h
        lea	edx, [esp + 07ch]
        push	00h
        push	ecx
        mov	ecx, dword ptr [esp + 028h]
        fstp	dword ptr [esp]
        push	ecx
        push	edx
        call calculate_track_frame_005f5960
        fld	dword ptr [esp + 08ch]
        fsub	dword ptr [esp + 034h]
        fld	dword ptr [esp + 090h]
        fsub	dword ptr [esp + 038h]
        fld	dword ptr [esp + 094h]
        fsub	dword ptr [esp + 03ch]
        mov	eax, dword ptr [esp + 0140h]
        add	esp, 010h
        test	eax, eax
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
        je branch_0050b9e6
        fld	dword ptr [ebp - 010h]
        fcomp	dword ptr [esi + ebp]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050b9e6
        fld	dword ptr [esi + ebp]
        jmp branch_0050b9e9
    branch_0050b9e6:
        fld	dword ptr [ebp]
    branch_0050b9e9:
        fld	st(1)
        fdiv	st(0), st(1)
        lea	esi, [esp + 07ch]
        lea	edi, [esp + 024h]
        add	ebp, 01ch
        fadd	dword ptr [esp + 010h]
        fstp	dword ptr [esp + 010h]
        mov	eax, dword ptr [esp + 010h]
        fstp	st(0)
        fadd	dword ptr [esp + 014h]
        mov	dword ptr [ebp - 018h], eax
        mov	eax, dword ptr [esp + 018h]
        inc	eax
        mov	dword ptr [esp + 018h], eax
        fstp	dword ptr [esp + 014h]
        mov	ecx, dword ptr [esp + 014h]
        mov	dword ptr [ebp - 014h], ecx
        mov	ecx, 016h
        rep movsd
        cmp	eax, dword ptr [track_frame_row_00b8faa0]
        jl branch_0050b955
        pop	ebp
    branch_0050ba35:
        fld	dword ptr [esp + 0d0h]
        fsub	dword ptr [esp + 020h]
        fld	dword ptr [esp + 0d4h]
        fsub	dword ptr [esp + 024h]
        fld	dword ptr [esp + 0d8h]
        fsub	dword ptr [esp + 028h]
        pop	edi
        pop	esi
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
        fld	dword ptr [esp + 08h]
        fadd	st(0), st(1)
        fstp	dword ptr [ebx + 04h]
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 01ch]
        lea	eax, [edx + 01h]
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx]
        fld	dword ptr [ebx + 03ch]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fsub	st(0), st(1)
        lea	edx, [8*eax]
        sub	edx, eax
        fadd	dword ptr [ebx + 04h]
        fstp	dword ptr [ebx + 4*edx + 020h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fld	dword ptr [ebx + 038h]
        add	eax, 02h
        lea	ecx, [8*eax]
        sub	ecx, eax
        fstp	dword ptr [ebx + 4*ecx]
        fld	dword ptr [ebx + 058h]
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        fsub	st(0), st(1)
        lea	edx, [8*eax]
        sub	edx, eax
        fadd	dword ptr [ebx + 04h]
        fstp	dword ptr [ebx + 4*edx + 03ch]
        pop	ebx
        fstp	st(0)
        // fld	dword ptr [esp]
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 000h
        add	esp, 011ch
        ret	04h
    }
}

// Main 0050BE30, 424 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __fastcall derive_track_path_offsets_0050be30(void*,void*,std::uint32_t) {
    __asm {
        push	ecx
        push	ebx
        push	ebp
        mov	ebp, dword ptr [esp + 010h]
        push	esi
        mov	esi, ecx
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        cmp	ebp, 0bh
        push	edi
        mov	eax, dword ptr [esi + 08h]
        lea	ebx, [esi + 08h]
        mov	dword ptr [esp + 010h], eax
        je branch_0050bf88
        xor	edi, edi
        test	edx, edx
        jle branch_0050bea4
    branch_0050be5a:
        fld	dword ptr [esp + 010h]
        fcomp	dword ptr [ebx]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0050be6f
        mov	ecx, dword ptr [ebx]
        mov	dword ptr [esp + 010h], ecx
    branch_0050be6f:
        fld	dword ptr [esp + 010h]
        fmul	dword ptr [track_child_forward_scale_006f410c]
        push	ecx
        fstp	dword ptr [esp]
        push	edi
        push	esi
        call evaluate_track_path_response_0050baf0
        mov	edx, dword ptr [esp + 01ch]
        add	esp, 0ch
        fadd	dword ptr [esp + 010h]
        mov	dword ptr [ebx + 010h], edx
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        inc	edi
        add	ebx, 01ch
        cmp	edi, edx
        fstp	dword ptr [esp + 010h]
        jl branch_0050be5a
    branch_0050bea4:
        xor	edi, edi
        test	edx, edx
        jle branch_0050beee
        lea	ebx, [esi + 018h]
    branch_0050bead:
        fld	dword ptr [esp + 010h]
        fcomp	dword ptr [ebx]
        fnstsw	ax
        test	ah, 05h
        jp branch_0050beee
        fld	dword ptr [esp + 010h]
        fmul	dword ptr [track_child_forward_scale_006f410c]
        push	ecx
        fstp	dword ptr [esp]
        push	edi
        push	esi
        call evaluate_track_path_response_0050baf0
        mov	eax, dword ptr [esp + 01ch]
        add	esp, 0ch
        fadd	dword ptr [esp + 010h]
        mov	dword ptr [ebx], eax
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        inc	edi
        add	ebx, 01ch
        cmp	edi, edx
        fstp	dword ptr [esp + 010h]
        jl branch_0050bead
    branch_0050beee:
        fld	qword ptr [track_constant_006ea4b0]
        lea	edi, [esi + 018h]
        mov	ebx, 06h
        mov	eax, edi
        mov	ecx, ebx
    branch_0050bf00:
        fadd	dword ptr [eax]
        add	eax, 01ch
        dec	ebx
        jne branch_0050bf00
        cmp	edx, 06h
        jle branch_0050bf2f
        lea	eax, [esi + 06ch]
    branch_0050bf10:
        fadd	dword ptr [eax + 054h]
        fld	qword ptr [track_path_constant_006f4120]
        fmul	st(0), st(1)
        inc	ecx
        add	eax, 01ch
        fstp	dword ptr [eax - 01ch]
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        fsub	dword ptr [eax - 070h]
        cmp	ecx, edx
        jl branch_0050bf10
    branch_0050bf2f:
        mov	eax, 0fffffffah
    branch_0050bf34:
        lea	ecx, [eax + 03h]
        test	ecx, ecx
        jge branch_0050bf3d
        add	ecx, edx
    branch_0050bf3d:
        fadd	dword ptr [edi]
        fld	qword ptr [track_path_constant_006f4120]
        fmul	st(0), st(1)
        lea	edx, [8*ecx]
        sub	edx, ecx
        mov	ecx, eax
        test	eax, eax
        fstp	dword ptr [esi + 4*edx + 018h]
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        jge branch_0050bf63
        lea	ecx, [eax + edx]
    branch_0050bf63:
        lea	ebx, [8*ecx]
        add	edi, 01ch
        sub	ebx, ecx
        inc	eax
        fsub	dword ptr [esi + 4*ebx + 018h]
        lea	ecx, [eax + 06h]
        cmp	ecx, 06h
        jl branch_0050bf34
        cmp	ebp, 01h
        fstp	st(0)
        je branch_0050bf88
        cmp	ebp, 02h
        jne branch_0050bfd0
    branch_0050bf88:
        cmp	ebp, 0bh
        mov	edi, ebp
        jne branch_0050bfad
        xor	edi, edi
        xor	ecx, ecx
        test	edx, edx
        jle branch_0050bfad
        lea	eax, [esi + 018h]
    branch_0050bf9a:
        mov	edx, dword ptr [eax - 010h]
        inc	ecx
        mov	dword ptr [eax], edx
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        add	eax, 01ch
        cmp	ecx, edx
        jl branch_0050bf9a
    branch_0050bfad:
        xor	eax, eax
        test	edx, edx
        jle branch_0050bfd0
        lea	ecx, [esi + 018h]
    branch_0050bfb6:
        mov	edx, dword ptr [4*edi + track_path_field_00b8fab0]
        mov	esi, dword ptr [ecx]
        add	ecx, 01ch
        mov	dword ptr [edx + 4*eax], esi
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        inc	eax
        cmp	eax, edx
        jl branch_0050bfb6
    branch_0050bfd0:
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        pop	ecx
        ret	04h
    }
}

}
#pragma runtime_checks("", restore)
