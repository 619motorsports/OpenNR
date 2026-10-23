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

// Main 00526B90, 1884 bytes. Preserve native x87 rounding and published words.
__declspec(naked) std::uint32_t __fastcall build_track_path_spline_00526b90(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {
        sub	esp, 028h
        push	ebx
        mov	ebx, ecx
        push	esi
        mov	dword ptr [esp + 01ch], ebx
        mov	eax, dword ptr [ebx + 018h]
        lea	esi, [ebx + 018h]
        test	eax, eax
        je branch_00526baa
        call TrackPathSpline::release_00526b70
    branch_00526baa:
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        add	eax, 03h
        shl	eax, 06h
        push	eax
        push	esi
        call nr2003::menus::mem_allocate_005cfce4
        add	esp, 08h
        test	eax, eax
        jne branch_00526bcd
        pop	esi
        xor	al, al
        pop	ebx
        add	esp, 028h
        ret	0ch
    branch_00526bcd:
        mov	ecx, dword ptr [esp + 034h]
        mov	edx, dword ptr [esp + 03ch]
        push	ebp
        mov	ebp, dword ptr [esp + 03ch]
        push	edi
        mov	dword ptr [ebx + 0ch], ecx
        lea	edi, [ebp + 014h]
        mov	dword ptr [ebx + 010h], ebp
        mov	dword ptr [ebx + 014h], edx
        fld	dword ptr [edi]
        fsub	dword ptr [edx + 014h]
        fst	dword ptr [esp + 020h]
        fcomp	dword ptr [track_one_006e97d8]
        fnstsw	ax
        test	ah, 041h
        jp branch_00526c05
        mov	dword ptr [esp + 020h], 03f800000h
    branch_00526c05:
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        mov	dword ptr [esp + 010h], 00h
        lea	ecx, [eax + 02h]
        or	eax, -01h
        test	ecx, ecx
        jle branch_00526e4d
        mov	eax, dword ptr [esp + 044h]
        lea	ebx, [edx + 08h]
        mov	edx, dword ptr [esp + 03ch]
        sub	eax, ebp
        mov	dword ptr [esp + 034h], eax
        mov	eax, dword ptr [esp + 03ch]
        sub	eax, ebp
        mov	ebp, dword ptr [esp + 044h]
        mov	dword ptr [esp + 030h], eax
        mov	eax, dword ptr [esp + 03ch]
        xor	ecx, ecx
        add	edx, 0ch
        sub	ebp, eax
        mov	dword ptr [esp + 028h], ebp
        jmp branch_00526c54
    branch_00526c50:
        mov	ebp, dword ptr [esp + 028h]
    branch_00526c54:
        mov	eax, dword ptr [esp + 034h]
        fld	dword ptr [edi]
        fsub	dword ptr [eax + edi]
        fcom	dword ptr [track_one_006e97d8]
        fnstsw	ax
        test	ah, 041h
        jp branch_00526c72
        fstp	st(0)
        fld	dword ptr [track_one_006e97d8]
    branch_00526c72:
        mov	eax, dword ptr [esi]
        fst	dword ptr [ecx + eax]
        fld	dword ptr [track_one_006e97d8]
        fdiv	st(0), st(1)
        mov	eax, dword ptr [esp + 030h]
        fst	dword ptr [esp + 014h]
        fchs
        fstp	dword ptr [esp + 018h]
        fld	dword ptr [eax + edi]
        mov	eax, dword ptr [esp + 034h]
        fsub	dword ptr [eax + edi]
        mov	eax, dword ptr [esi]
        fmul	dword ptr [esp + 018h]
        fstp	dword ptr [ecx + eax + 04h]
        mov	eax, dword ptr [esi]
        fld	dword ptr [ecx + eax + 04h]
        fcomp	dword ptr [track_path_constant_006f50e4]
        lea	eax, [ecx + eax + 04h]
        mov	dword ptr [esp + 02ch], eax
        fnstsw	ax
        and	eax, 04100h
        jne branch_00526cc8
        mov	eax, dword ptr [esp + 02ch]
        mov	dword ptr [eax], 0bba3d70ah
    branch_00526cc8:
        mov	eax, dword ptr [esi]
        fld	dword ptr [track_one_006e97d8]
        fdiv	dword ptr [eax + ecx + 04h]
        add	eax, ecx
        fstp	dword ptr [eax + 08h]
        mov	eax, dword ptr [esp + 030h]
        fld	dword ptr [edi]
        fsub	dword ptr [eax + edi]
        mov	eax, dword ptr [esi]
        fmul	dword ptr [esp + 014h]
        fstp	dword ptr [ecx + eax + 0ch]
        mov	eax, dword ptr [esi]
        fld	dword ptr [ecx + eax + 0ch]
        fcomp	dword ptr [track_path_constant_006eebb8]
        lea	eax, [ecx + eax + 0ch]
        mov	dword ptr [esp + 02ch], eax
        fnstsw	ax
        test	ah, 05h
        jp branch_00526d11
        mov	eax, dword ptr [esp + 02ch]
        mov	dword ptr [eax], 03ba3d70ah
    branch_00526d11:
        mov	eax, dword ptr [esi]
        fld	dword ptr [track_one_006e97d8]
        fdiv	dword ptr [eax + ecx + 0ch]
        add	eax, ecx
        fstp	dword ptr [eax + 010h]
        fld	dword ptr [esp + 020h]
        fsubr	st(0), st(1)
        fdiv	dword ptr [track_path_constant_006f4a98]
        fcom	dword ptr [track_zero_006ea454]
        fnstsw	ax
        and	eax, 04100h
        jne branch_00526d45
        fstp	st(0)
        fld	dword ptr [track_zero_006ea454]
    branch_00526d45:
        fld	dword ptr [coefficient_records_0074aa70+0880h]
        fmul	st(0), st(1)
        mov	eax, dword ptr [esi]
        add	eax, ecx
        fstp	dword ptr [esp + 02ch]
        fstp	st(0)
        fstp	dword ptr [esp + 020h]
        fld	dword ptr [edx]
        fsub	dword ptr [edx + ebp]
        fld	dword ptr [eax + 04h]
        fmul	dword ptr [esp + 02ch]
        faddp	st(1), st(0)
        fmul	dword ptr [esp + 018h]
        fstp	dword ptr [eax + 014h]
        mov	eax, dword ptr [esi]
        fld	dword ptr [edi - 08h]
        fsub	dword ptr [edx]
        fld	dword ptr [eax + ecx + 0ch]
        add	eax, ecx
        fmul	dword ptr [esp + 02ch]
        fsubp	st(1), st(0)
        fmul	dword ptr [esp + 014h]
        fstp	dword ptr [eax + 018h]
        fld	dword ptr [edx + 04h]
        fsub	dword ptr [ebx + 08h]
        mov	eax, dword ptr [esi]
        fmul	dword ptr [esp + 018h]
        fstp	dword ptr [ecx + eax + 01ch]
        fld	dword ptr [edi - 04h]
        fsub	dword ptr [edx + 04h]
        mov	eax, dword ptr [esi]
        fmul	dword ptr [esp + 014h]
        fstp	dword ptr [ecx + eax + 020h]
        fld	dword ptr [edx - 04h]
        fld	dword ptr [ebx]
        fld	st(1)
        fmul	st(0), st(2)
        fld	st(1)
        fmul	st(0), st(2)
        mov	eax, dword ptr [esi]
        fsubp	st(1), st(0)
        fmul	dword ptr [esp + 018h]
        fstp	dword ptr [ecx + eax + 024h]
        mov	eax, dword ptr [esi]
        fstp	st(0)
        fstp	st(0)
        fld	dword ptr [edi - 0ch]
        fld	dword ptr [edx - 04h]
        fld	st(1)
        fmul	st(0), st(2)
        fld	st(1)
        fmul	st(0), st(2)
        fsubp	st(1), st(0)
        fmul	dword ptr [esp + 014h]
        fstp	dword ptr [ecx + eax + 028h]
        mov	eax, dword ptr [esi]
        fstp	st(0)
        mov	dword ptr [ecx + eax + 03ch], 00h
        mov	eax, dword ptr [esi]
        fstp	st(0)
        mov	ebp, dword ptr [ecx + eax + 034h]
        lea	eax, [ecx + eax + 034h]
        or	ebp, 0ffffh
        mov	dword ptr [eax], ebp
        mov	eax, dword ptr [esi]
        or	ebp, -01h
        mov	word ptr [ecx + eax + 036h], bp
        mov	eax, dword ptr [esi]
        or	dword ptr [ecx + eax + 038h], 0ffffh
        lea	eax, [ecx + eax + 038h]
        mov	eax, dword ptr [esi]
        mov	word ptr [ecx + eax + 03ah], bp
        mov	eax, dword ptr [esp + 010h]
        mov	ebp, dword ptr [track_frame_row_00b8faa0]
        inc	eax
        add	ebp, 02h
        add	ebx, 01ch
        add	edi, 01ch
        add	edx, 01ch
        add	ecx, 040h
        cmp	eax, ebp
        mov	dword ptr [esp + 010h], eax
        jl branch_00526c50
        mov	ebx, dword ptr [esp + 024h]
        or	eax, -01h
    branch_00526e4d:
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        xor	edi, edi
        add	ecx, 02h
        mov	dword ptr [esp + 010h], edi
        test	ecx, ecx
        jle branch_00526f7e
        mov	dword ptr [esp + 02ch], edi
    branch_00526e68:
        mov	edx, dword ptr [ebx + 0ch]
        push	ecx
        fld	dword ptr [edi + edx + 018h]
        fstp	dword ptr [esp + 034h]
        fld	dword ptr [track_path_constant_006f4aa8]
        fmul	dword ptr [esp + 034h]
        fstp	dword ptr [esp + 038h]
        fild	dword ptr [esp + 014h]
        fmul	dword ptr [track_path_constant_006f4a98]
        fadd	dword ptr [esp + 038h]
        fstp	dword ptr [esp]
        call nr2003::core::track_position_wrap_0051700a
        fld	dword ptr [track_path_field_00bd7914]
        mov	edx, dword ptr [ebx + 0ch]
        add	esp, 04h
        fmul	st(0), st(1)
        fstp	dword ptr [esp + 028h]
        fstp	st(0)
        fld	dword ptr [esp + 028h]
        fistp	dword ptr [esp + 024h]
        mov	eax, dword ptr [esp + 024h]
        mov	ecx, dword ptr [ebx + 0ch]
        inc	eax
        lea	ebp, [8*eax]
        sub	ebp, eax
        fld	dword ptr [edx + 4*ebp]
        fsub	dword ptr [edi + ecx + 01ch]
        fcom	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp branch_00526eea
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        lea	edx, [8*eax]
        sub	edx, eax
        fadd	dword ptr [ecx + 4*edx]
    branch_00526eea:
        fld	dword ptr [esp + 034h]
        fdiv	st(0), st(1)
        mov	eax, dword ptr [esi]
        mov	edx, dword ptr [esp + 02ch]
        fsub	dword ptr [esp + 030h]
        fdiv	dword ptr [track_path_constant_006f4aa8]
        fmul	dword ptr [discovery_minimum_interval_006e9804]
        fstp	dword ptr [edx + eax + 030h]
        mov	ecx, dword ptr [esi]
        fstp	st(0)
        fld	dword ptr [coefficient_records_0074aa70+0850h]
        fmul	dword ptr [model_prepare_numerator_006e9818]
        add	ecx, edx
        fld	st(0)
        fsub	dword ptr [ecx + 030h]
        fdivrp	st(1), st(0)
        fcom	dword ptr [track_one_006e97d8]
        fnstsw	ax
        test	ah, 05h
        jp branch_00526f38
        fstp	st(0)
        fld	dword ptr [track_one_006e97d8]
    branch_00526f38:
        fld	dword ptr [coefficient_records_0074aa70+0820h]
        fmul	dword ptr [track_pair_three_006ea448]
        mov	eax, dword ptr [esp + 010h]
        add	edx, 040h
        mov	dword ptr [esp + 02ch], edx
        inc	eax
        fsub	dword ptr [track_pair_three_006ea448]
        add	edi, 01ch
        mov	dword ptr [esp + 010h], eax
        fmul	st(0), st(1)
        fadd	dword ptr [track_pair_three_006ea448]
        fstp	dword ptr [ecx + 02ch]
        mov	edx, dword ptr [track_frame_row_00b8faa0]
        add	edx, 02h
        cmp	eax, edx
        fstp	st(0)
        jl branch_00526e68
        or	eax, -01h
    branch_00526f7e:
        mov	dword ptr [esp + 018h], eax
        mov	dword ptr [esp + 014h], eax
        mov	dword ptr [esp + 010h], eax
        mov	dword ptr [esp + 020h], eax
        mov	dword ptr [esp + 02ch], eax
        mov	dword ptr [esp + 030h], eax
        mov	dword ptr [esp + 034h], eax
        mov	ebp, eax
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        mov	dword ptr [esp + 01ch], 00h
        mov	dword ptr [esp + 028h], ebp
        lea	ebx, [eax + 02h]
        test	ebx, ebx
        jl branch_0052719d
        mov	edi, ebx
        lea	ecx, [ebx + 01h]
        shl	edi, 06h
        mov	dword ptr [esp + 024h], ecx
    branch_00526fc4:
        mov	eax, ebx
        cdq
        idiv	dword ptr [track_frame_row_00b8faa0]
        mov	eax, dword ptr [esp + 024h]
        mov	ebp, edx
        cdq
        idiv	dword ptr [track_frame_row_00b8faa0]
        lea	ecx, [8*ebp]
        sub	ecx, ebp
        shl	ecx, 02h
        mov	dword ptr [esp + 010h], edx
        mov	edx, dword ptr [esp + 03ch]
        fld	dword ptr [ecx + edx + 010h]
        fcomp	qword ptr [track_path_constant_006f4138]
        fnstsw	ax
        and	eax, 04100h
        jne branch_00527026
        fld	dword ptr [ecx + edx + 014h]
        fadd	dword ptr [track_path_constant_006f50e0]
        mov	eax, dword ptr [esp + 040h]
        fcomp	dword ptr [ecx + eax + 014h]
        fnstsw	ax
        and	eax, 04100h
        jne branch_00527026
        mov	dword ptr [esp + 018h], 01h
        jmp branch_00527058
    branch_00527026:
        fld	dword ptr [ecx + edx + 010h]
        fcomp	qword ptr [track_path_constant_006f50d8]
        fnstsw	ax
        test	ah, 05h
        jp branch_00527064
        fld	dword ptr [ecx + edx + 014h]
        fsub	dword ptr [track_path_constant_006f50e0]
        mov	edx, dword ptr [esp + 044h]
        fcomp	dword ptr [ecx + edx + 014h]
        fnstsw	ax
        test	ah, 05h
        jp branch_00527064
        mov	dword ptr [esp + 018h], 02h
    branch_00527058:
        mov	eax, dword ptr [esp + 014h]
        test	eax, eax
        jge branch_00527064
        mov	dword ptr [esp + 014h], ebx
    branch_00527064:
        mov	eax, dword ptr [esp + 010h]
        lea	edx, [8*eax]
        sub	edx, eax
        mov	eax, dword ptr [esp + 03ch]
        fld	dword ptr [eax + 4*edx + 018h]
        fsub	dword ptr [ecx + eax + 018h]
        fcomp	qword ptr [track_path_constant_006f50d0]
        fnstsw	ax
        test	ah, 05h
        jp branch_005270a5
        mov	edx, dword ptr [esp + 020h]
        mov	dword ptr [esp + 010h], 04h
        test	edx, edx
        mov	eax, 05h
        jge branch_005270b1
        mov	dword ptr [esp + 020h], ebx
        jmp branch_005270b1
    branch_005270a5:
        mov	eax, dword ptr [esp + 01ch]
        mov	dword ptr [esp + 010h], 00h
    branch_005270b1:
        mov	edx, eax
        dec	eax
        test	edx, edx
        mov	dword ptr [esp + 01ch], eax
        jle branch_005270cc
        mov	eax, dword ptr [esp + 010h]
        test	eax, eax
        jne branch_005270cc
        mov	dword ptr [esp + 010h], 04h
    branch_005270cc:
        mov	eax, dword ptr [esp + 03ch]
        fld	dword ptr [ecx + eax + 014h]
        fadd	dword ptr [track_path_constant_006f50e0]
        lea	edx, [ecx + eax + 014h]
        mov	eax, dword ptr [esp + 040h]
        fcomp	dword ptr [ecx + eax + 014h]
        fnstsw	ax
        and	eax, 04100h
        jne branch_005270f5
        mov	dword ptr [esp + 02ch], ebp
        jmp branch_005270f9
    branch_005270f5:
        mov	dword ptr [esp + 034h], ebp
    branch_005270f9:
        fld	dword ptr [edx]
        fsub	dword ptr [track_path_constant_006f50e0]
        mov	edx, dword ptr [esp + 044h]
        fcomp	dword ptr [ecx + edx + 014h]
        fnstsw	ax
        test	ah, 05h
        jp branch_00527116
        mov	dword ptr [esp + 030h], ebp
        jmp branch_0052711a
    branch_00527116:
        mov	dword ptr [esp + 028h], ebp
    branch_0052711a:
        mov	eax, dword ptr [esp + 014h]
        test	eax, eax
        jl branch_00527137
        mov	eax, dword ptr [esi]
        mov	edx, dword ptr [esp + 018h]
        mov	ecx, dword ptr [edi + eax + 03ch]
        lea	eax, [edi + eax + 03ch]
        and	ecx, -04h
        or	ecx, edx
        mov	dword ptr [eax], ecx
    branch_00527137:
        mov	eax, dword ptr [esp + 020h]
        test	eax, eax
        jl branch_00527154
        mov	edx, dword ptr [esi]
        mov	ecx, dword ptr [edi + edx + 03ch]
        lea	eax, [edi + edx + 03ch]
        mov	edx, dword ptr [esp + 010h]
        and	ecx, -05h
        or	ecx, edx
        mov	dword ptr [eax], ecx
    branch_00527154:
        mov	edx, dword ptr [esi]
        mov	ax, word ptr [esp + 02ch]
        dec	ebx
        mov	word ptr [edi + edx + 034h], ax
        mov	ecx, dword ptr [esi]
        mov	dx, word ptr [esp + 030h]
        mov	word ptr [edi + ecx + 036h], dx
        mov	eax, dword ptr [esi]
        mov	cx, word ptr [esp + 034h]
        mov	word ptr [edi + eax + 038h], cx
        mov	edx, dword ptr [esi]
        mov	ax, word ptr [esp + 028h]
        mov	word ptr [edi + edx + 03ah], ax
        mov	edx, dword ptr [esp + 024h]
        dec	edx
        sub	edi, 040h
        test	ebx, ebx
        mov	dword ptr [esp + 024h], edx
        jge branch_00526fc4
        mov	ebp, dword ptr [esp + 028h]
    branch_0052719d:
        mov	ecx, dword ptr [track_frame_row_00b8faa0]
        lea	edi, [ecx + 02h]
        test	edi, edi
        jl branch_005272e0
        mov	ecx, edi
        shl	ecx, 06h
    branch_005271b3:
        cmp	edi, dword ptr [esp + 014h]
        jle branch_005271ce
        mov	edx, dword ptr [esi]
        mov	ebx, dword ptr [esp + 018h]
        lea	eax, [ecx + edx + 03ch]
        mov	edx, dword ptr [ecx + edx + 03ch]
        and	edx, -04h
        or	edx, ebx
        mov	dword ptr [eax], edx
    branch_005271ce:
        mov	eax, dword ptr [esp + 01ch]
        mov	edx, eax
        dec	eax
        test	edx, edx
        mov	dword ptr [esp + 01ch], eax
        jle branch_005271ed
        mov	eax, dword ptr [esp + 010h]
        mov	dword ptr [esp + 010h], 04h
        test	eax, eax
        je branch_005271f5
    branch_005271ed:
        mov	dword ptr [esp + 010h], 00h
    branch_005271f5:
        cmp	edi, dword ptr [esp + 020h]
        jle branch_00527210
        mov	eax, dword ptr [esi]
        mov	ebx, dword ptr [esp + 010h]
        mov	edx, dword ptr [ecx + eax + 03ch]
        lea	eax, [ecx + eax + 03ch]
        and	edx, -05h
        or	edx, ebx
        mov	dword ptr [eax], edx
    branch_00527210:
        mov	edx, dword ptr [esp + 02ch]
        test	edx, edx
        jge branch_00527231
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        sar	eax, 1
        add	eax, edi
        cdq
        idiv	dword ptr [track_frame_row_00b8faa0]
        mov	eax, dword ptr [esi]
        mov	word ptr [ecx + eax + 034h], dx
        jmp branch_00527242
    branch_00527231:
        mov	eax, dword ptr [esi]
        cmp	word ptr [ecx + eax + 034h], 00h
        lea	eax, [ecx + eax + 034h]
        jge branch_00527242
        mov	word ptr [eax], dx
    branch_00527242:
        mov	edx, dword ptr [esp + 030h]
        test	edx, edx
        jge branch_00527263
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        sar	eax, 1
        add	eax, edi
        cdq
        idiv	dword ptr [track_frame_row_00b8faa0]
        mov	eax, dword ptr [esi]
        mov	word ptr [ecx + eax + 036h], dx
        jmp branch_00527274
    branch_00527263:
        mov	eax, dword ptr [esi]
        cmp	word ptr [ecx + eax + 036h], 00h
        lea	eax, [ecx + eax + 036h]
        jge branch_00527274
        mov	word ptr [eax], dx
    branch_00527274:
        mov	edx, dword ptr [esp + 034h]
        test	edx, edx
        jge branch_00527295
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        sar	eax, 1
        add	eax, edi
        cdq
        idiv	dword ptr [track_frame_row_00b8faa0]
        mov	eax, dword ptr [esi]
        mov	word ptr [ecx + eax + 038h], dx
        jmp branch_005272a6
    branch_00527295:
        mov	eax, dword ptr [esi]
        cmp	word ptr [ecx + eax + 038h], 00h
        lea	eax, [ecx + eax + 038h]
        jge branch_005272a6
        mov	word ptr [eax], dx
    branch_005272a6:
        test	ebp, ebp
        jge branch_005272c3
        mov	eax, dword ptr [track_frame_row_00b8faa0]
        sar	eax, 1
        add	eax, edi
        cdq
        idiv	dword ptr [track_frame_row_00b8faa0]
        mov	eax, dword ptr [esi]
        mov	word ptr [ecx + eax + 03ah], dx
        jmp branch_005272d4
    branch_005272c3:
        mov	edx, dword ptr [esi]
        cmp	word ptr [ecx + edx + 03ah], 00h
        lea	eax, [ecx + edx + 03ah]
        jge branch_005272d4
        mov	word ptr [eax], bp
    branch_005272d4:
        dec	edi
        sub	ecx, 040h
        test	edi, edi
        jge branch_005271b3
    branch_005272e0:
        pop	edi
        pop	ebp
        pop	esi
        mov	al, 01h
        pop	ebx
        add	esp, 028h
        ret	0ch
    }
}

}
#pragma runtime_checks("", restore)
