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

// Main 00410A90, 73 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl interpolate_track_path_front_00410a90(const void*,float) {
    __asm {
        fld	dword ptr [esp + 08h]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp branch_00410aa9
        mov	dword ptr [esp + 08h], 00h
    branch_00410aa9:
        fld	dword ptr [track_path_constant_006ec748]
        fsub	dword ptr [esp + 08h]
        fst	dword ptr [esp + 08h]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp branch_00410acc
        mov	dword ptr [esp + 08h], 00h
    branch_00410acc:
        mov	eax, dword ptr [esp + 08h]
        mov	dword ptr [esp + 08h], eax
        jmp interpolate_track_path_front_raw_004108b0
    }
}

// Main 00410AE0, 73 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl interpolate_track_path_rear_00410ae0(const void*,float) {
    __asm {
        fld	dword ptr [esp + 08h]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp branch_00410af9
        mov	dword ptr [esp + 08h], 00h
    branch_00410af9:
        fld	dword ptr [track_path_constant_006ec748]
        fsub	dword ptr [esp + 08h]
        fst	dword ptr [esp + 08h]
        fcomp	dword ptr [track_zero_006ea454]
        fnstsw	ax
        test	ah, 05h
        jp branch_00410b1c
        mov	dword ptr [esp + 08h], 00h
    branch_00410b1c:
        mov	eax, dword ptr [esp + 08h]
        mov	dword ptr [esp + 08h], eax
        jmp interpolate_track_path_rear_raw_004108d0
    }
}

// Main 004108B0, 27 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl interpolate_track_path_front_raw_004108b0(const void*,float) {
    __asm {
        mov	ecx, dword ptr [esp + 04h]
        mov	eax, dword ptr [esp + 08h]
        mov	dword ptr [esp + 08h], eax
        mov	edx, dword ptr [ecx + 012ch]
        mov	dword ptr [esp + 04h], edx
        jmp nr2003::core::interpolate_track_controller_005677d1
    }
}

// Main 004108D0, 27 bytes. Preserve native x87 rounding and published words.
__declspec(naked) void __cdecl interpolate_track_path_rear_raw_004108d0(const void*,float) {
    __asm {
        mov	ecx, dword ptr [esp + 04h]
        mov	eax, dword ptr [esp + 08h]
        mov	dword ptr [esp + 08h], eax
        mov	edx, dword ptr [ecx + 0130h]
        mov	dword ptr [esp + 04h], edx
        jmp nr2003::core::interpolate_track_controller_005677d1
    }
}

}
#pragma runtime_checks("", restore)
