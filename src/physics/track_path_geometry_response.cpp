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

// Main 0052F2C0, 108 bytes. Preserve native x87 rounding and published words.
__declspec(naked) std::uint32_t __cdecl compare_track_path_range_0052f2c0(float,float,float) {
    __asm {
        fld	dword ptr [esp + 08h]
        fcomp	dword ptr [esp + 0ch]
        fnstsw	ax
        test	ah, 05h
        jp branch_0052f2f5
        fld	dword ptr [esp + 04h]
        fcomp	dword ptr [esp + 08h]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0052f326
        fld	dword ptr [esp + 04h]
        fcomp	dword ptr [esp + 0ch]
        fnstsw	ax
        test	ah, 05h
        jp branch_0052f326
    branch_0052f2ef:
        mov	eax, 01h
        ret
    branch_0052f2f5:
        fld	dword ptr [esp + 08h]
        fcomp	dword ptr [esp + 0ch]
        fnstsw	ax
        and	eax, 04100h
        jne branch_0052f329
        fld	dword ptr [esp + 04h]
        fcomp	dword ptr [esp + 08h]
        fnstsw	ax
        and	eax, 04100h
        je branch_0052f2ef
        fld	dword ptr [esp + 04h]
        fcomp	dword ptr [esp + 0ch]
        fnstsw	ax
        test	ah, 05h
        jnp branch_0052f2ef
    branch_0052f326:
        xor	eax, eax
        ret
    branch_0052f329:
        xor	al, al
        ret
    }
}

// Main 0050A170, 58 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl evaluate_track_path_drag_0050a170(float) {
    __asm {
        fld	dword ptr [coefficient_records_0074aa70+0628h]
        fmul	dword ptr [esp + 04h]
        fld	dword ptr [track_path_field_00749484]
        fmul	st(0), st(1)
        fsubr	dword ptr [track_one_006e97d8]
        fcom	dword ptr [audio_fade_step_006ea4cc]
        fnstsw	ax
        test	ah, 05h
        jp branch_0050a19d
        fstp	st(0)
        fld	dword ptr [audio_fade_step_006ea4cc]
    branch_0050a19d:
        fxch	st(1)
        fdiv	st(0), st(1)
        fmul	dword ptr [track_path_field_00749480]
        fstp	st(1)
        ret
    }
}

// Main 0050B4C0, 98 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl evaluate_track_path_lift_0050b4c0(float,float) {
    __asm {
        fld	dword ptr [esp + 04h]
        fdiv	dword ptr [track_path_divisor_006f40b0]
        push	esi
        fchs
        fstp	dword ptr [esp + 08h]
        mov	esi, dword ptr [esp + 08h]
        push	esi
        call evaluate_track_path_front_0050a1f0
        fstp	dword ptr [esp + 0ch]
        push	esi
        call evaluate_track_path_rear_0050a1b0
        fadd	dword ptr [esp + 010h]
        add	esp, 08h
        fmul	dword ptr [track_path_field_00749468]
        pop	esi
        fmul	dword ptr [track_half_006ea44c]
        fld	dword ptr [esp + 08h]
        fmul	dword ptr [track_path_constant_006f4114]
        fldl2e
        fmulp	st(1), st(0)
        fld	st(0)
        frndint
        fxch	st(1)
        fsub	st(0), st(1)
        f2xm1
        fld1
        faddp	st(1), st(0)
        fscale
        fstp	st(1)
        fmulp	st(1), st(0)
        fmul	dword ptr [track_path_constant_006f4110]
        ret
    }
}

// Main 0050A1B0, 49 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl evaluate_track_path_rear_0050a1b0(float) {
    __asm {
        fld	dword ptr [esp + 04h]
        fcomp	dword ptr [surface_three_quarters_006ed6c8]
        fnstsw	ax
        test	ah, 05h
        jp branch_0050a1d2
        fld	dword ptr [track_path_field_00b8fa8c]
        fmul	dword ptr [esp + 04h]
        fadd	dword ptr [track_path_field_00b8f204]
        ret
    branch_0050a1d2:
        fld	dword ptr [esp + 04h]
        fld	dword ptr [track_path_field_00b8f368]
        jmp nr2003::core::crt_x87_pow_006c5c40
    }
}

// Main 0050A1F0, 49 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl evaluate_track_path_front_0050a1f0(float) {
    __asm {
        fld	dword ptr [esp + 04h]
        fcomp	dword ptr [surface_three_quarters_006ed6c8]
        fnstsw	ax
        test	ah, 05h
        jp branch_0050a212
        fld	dword ptr [track_path_field_00b8f920]
        fmul	dword ptr [esp + 04h]
        fadd	dword ptr [track_path_field_00b8fa58]
        ret
    branch_0050a212:
        fld	dword ptr [esp + 04h]
        fld	dword ptr [track_path_field_00b8f254]
        jmp nr2003::core::crt_x87_pow_006c5c40
    }
}

}
#pragma runtime_checks("", restore)
