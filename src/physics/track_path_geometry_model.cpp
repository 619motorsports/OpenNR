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

// Main 0050CD80, 708 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl configure_track_path_model_0050cd80() {
    __asm {
        sub	esp, 08h
        push	ebp
        push	esi
        push	edi
        call nr2003::core::first_nonzero_class_004233c0
        push	eax
        call selected_track_path_model_00432d10
        add	esp, 04h
        mov	esi, eax
        mov	ecx, esi
        push	00h
        call nr2003::core::TrackInitialGeometry::bank_0056ed60
        mov	ecx, dword ptr [track_initial_banks_00734368]
        push	01h
        mov	ebp, dword ptr [ecx + 4*eax]
        mov	ecx, esi
        call nr2003::core::TrackInitialGeometry::bank_0056ed60
        fld	dword ptr [esi + 024h]
        fadd	dword ptr [esi + 08h]
        mov	edx, dword ptr [track_initial_banks_00734368]
        fadd	dword ptr [track_path_constant_006f4094]
        mov	edi, dword ptr [edx + 4*eax]
        fstp	dword ptr [esp + 010h]
        fld	dword ptr [ebp + 03ch]
        fmul	dword ptr [surface_quarter_006ea50c]
        fld	dword ptr [ebp + 040h]
        fmul	dword ptr [track_pair_grip_006f4164]
        fdivp	st(1), st(0)
        fld	dword ptr [edi + 03ch]
        fmul	dword ptr [surface_three_quarters_006ed6c8]
        fld	dword ptr [edi + 040h]
        fmul	dword ptr [track_pair_grip_006f4164]
        fdivp	st(1), st(0)
        faddp	st(1), st(0)
        fstp	dword ptr [track_path_field_0074946c]
        fld	dword ptr [ebp + 040h]
        fmul	dword ptr [track_path_constant_006f4160]
        fld	dword ptr [edi + 040h]
        fmul	dword ptr [track_path_constant_006f415c]
        faddp	st(1), st(0)
        fstp	dword ptr [track_path_field_00749468]
        call race_configuration_00544bf0
        test	byte ptr [eax + 050h], 04h
        je branch_0050ce38
        call race_configuration_00544bf0
        mov	al, byte ptr [eax + 064h]
        shr	al, 1
        and	eax, 0ffh
        mov	dword ptr [esp + 0ch], eax
        fild	dword ptr [esp + 0ch]
        jmp branch_0050ce4a
    branch_0050ce38:
        call race_configuration_00544bf0
        xor	ecx, ecx
        mov	cl, byte ptr [eax + 05fh]
        mov	dword ptr [esp + 0ch], ecx
        fild	dword ptr [esp + 0ch]
    branch_0050ce4a:
        fcom	dword ptr [controller_step_constant_006ed000]
        fnstsw	ax
        test	ah, 05h
        jp branch_0050ce5f
        fstp	st(0)
        fld	dword ptr [track_constant_006ed00c]
    branch_0050ce5f:
        fmul	dword ptr [audio_percent_scale_006ea4a4]
        cmp	dword ptr [model_weight_selection_00bdbd00], 04h
        fsub	dword ptr [track_one_006e97d8]
        jne branch_0050ce7c
        fmul	dword ptr [surface_quarter_006ea50c]
        jmp branch_0050ce82
    branch_0050ce7c:
        fmul	dword ptr [coefficient_records_0074aa70+08c8h]
    branch_0050ce82:
        fadd	dword ptr [track_one_006e97d8]
        fmul	dword ptr [track_path_field_00749468]
        fld	dword ptr [coefficient_records_0074aa70+06a0h]
        fmul	st(0), st(1)
        fstp	dword ptr [track_path_field_00749468]
        fstp	st(0)
        fld	dword ptr [edi + 054h]
        fst	dword ptr [track_path_field_00749474]
        fstp	dword ptr [track_path_field_00b8f368]
        fld	qword ptr [controller_step_constant_006ecfe8]
        fld	dword ptr [track_path_field_00749474]
        fsub	qword ptr [track_constant_006e9808]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	dword ptr [track_path_field_00749474]
        fstp	dword ptr [track_path_field_00b8fa8c]
        fld	qword ptr [controller_step_constant_006ecfe8]
        fld	dword ptr [track_path_field_00749474]
        call nr2003::core::crt_x87_pow_006c5c40
        fld	dword ptr [track_path_field_00b8fa8c]
        fmul	qword ptr [controller_step_constant_006ecfe8]
        fsubp	st(1), st(0)
        fstp	dword ptr [track_path_field_00b8f204]
        fld	dword ptr [ebp + 054h]
        fst	dword ptr [track_path_field_00749470]
        fstp	dword ptr [track_path_field_00b8f254]
        fld	qword ptr [controller_step_constant_006ecfe8]
        fld	dword ptr [track_path_field_00749470]
        fsub	qword ptr [track_constant_006e9808]
        call nr2003::core::crt_x87_pow_006c5c40
        fmul	dword ptr [track_path_field_00749470]
        fstp	dword ptr [track_path_field_00b8f920]
        fld	qword ptr [controller_step_constant_006ecfe8]
        fld	dword ptr [track_path_field_00749470]
        call nr2003::core::crt_x87_pow_006c5c40
        fld	dword ptr [track_path_field_00b8f920]
        fmul	qword ptr [controller_step_constant_006ecfe8]
        fsubp	st(1), st(0)
        fstp	dword ptr [track_path_field_00b8fa58]
        fld	dword ptr [track_one_006e97d8]
        fdiv	dword ptr [esp + 010h]
        mov	edx, dword ptr [esi + 0e8h]
        push	edx
        push	esi
        fstp	dword ptr [esp + 014h]
        call interpolate_track_path_rear_00410ae0
        fld	dword ptr [esi + 0c8h]
        fmul	dword ptr [track_path_constant_006ee5b0]
        faddp	st(1), st(0)
        fld	dword ptr [esi + 0bch]
        fmul	dword ptr [damage_selection_threshold_006ea470]
        faddp	st(1), st(0)
        fadd	dword ptr [esi + 0ach]
        fmul	dword ptr [esi + 0a0h]
        fmul	dword ptr [esp + 014h]
        fmul	dword ptr [controller_step_constant_006ea504]
        fstp	dword ptr [track_path_field_00749478]
        mov	eax, dword ptr [esi + 0e4h]
        push	eax
        push	esi
        call interpolate_track_path_front_00410a90
        fld	dword ptr [esi + 0c4h]
        fmul	dword ptr [track_path_constant_006ee5b0]
        fld	dword ptr [esi + 0b8h]
        fmul	dword ptr [damage_selection_threshold_006ea470]
        add	esp, 010h
        faddp	st(1), st(0)
        fsub	dword ptr [esi + 0a8h]
        faddp	st(1), st(0)
        fmul	dword ptr [esi + 0a0h]
        fmul	dword ptr [esp + 0ch]
        fmul	dword ptr [controller_step_constant_006ea504]
        fstp	dword ptr [track_path_field_0074947c]
        mov	dword ptr [track_path_field_00749480], 03f000000h
        mov	edx, dword ptr [car_template_head_00727280]
        fld	dword ptr [esi + 05ch]
        fdiv	dword ptr [esi + 038h]
        fstp	dword ptr [track_path_field_00749484]
        mov	ecx, dword ptr [esi]
        mov	eax, dword ptr [edx + 4*ecx]
        fld	dword ptr [eax + 030h]
        fmul	dword ptr [track_path_constant_006f4158]
        fld	dword ptr [track_path_divisor_006f40b0]
        fmul	dword ptr [esp + 010h]
        fchs
        fdivp	st(1), st(0)
        fstp	dword ptr [track_path_field_00b8f808]
        fld	dword ptr [edi + 02ch]
        fdiv	dword ptr [edi + 028h]
        pop	edi
        pop	esi
        pop	ebp
        fmul	dword ptr [track_finish_floor_006ed020]
        fadd	dword ptr [audio_fade_step_006ea4cc]
        fstp	dword ptr [track_path_field_00749488]
        add	esp, 08h
        ret
    }
}

// Main 00432D10, 23 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void* __cdecl selected_track_path_model_00432d10(std::int32_t) {
    __asm {
        call nr2003::core::car_context_004233a0
        mov	ecx, dword ptr [esp + 04h]
        lea	ecx, [ecx + 2*ecx]
        lea	edx, [eax + 2*ecx]
        mov	eax, dword ptr [4*edx + car_configuration_map_00725ab8]
        ret
    }
}

}
#pragma runtime_checks("", restore)
