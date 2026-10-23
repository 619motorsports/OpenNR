#pragma runtime_checks("", off)
#include "car_packet_queries.h"
#include "game_server_track_reset_providers.h"
#include "game_server_session_transition.h"
#include "task_scheduler.h"
#include "random.h"
#include "network/session_protected_double.h"
#include "physics/model_damage_totals.h"
#include "physics/track_initialization.h"
#include "graphics/main_model_render_update.h"

namespace nr2003::core {
// Main 00554FA0, 7 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) void __cdecl car_packet_x87_00554fa0() {
    __asm {
        fld	dword ptr [offset car_query_float_00bf6360]
        ret
    }
}
// Main 005550C0, 83 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) std::uint32_t __cdecl car_packet_value_005550c0() {
    __asm {
        fld	dword ptr [offset car_query_motion_x_00bf6d88]
        fabs
        fcom	qword ptr [offset nr::physics::track_constant_006e9808]
        fnstsw	ax
        and	eax, 0100h
        jne loc_005550f1
        fld	dword ptr [offset car_query_motion_x_00bf6d88]
        fsub	dword ptr [offset car_query_motion_z_00bf6db8]
        fabs
        fxch	st(1)
        fpatan
        fcomp	qword ptr [offset car_query_angle_006ef7f8]
        jmp loc_00555101
    loc_005550f1:
        fstp	st(0)
        fld	dword ptr [offset car_query_motion_z_00bf6db8]
        fabs
        fcomp	qword ptr [offset random_five_006ed050]
    loc_00555101:
        fnstsw	ax
        and	eax, 04100h
        jne loc_00555110
        mov	eax, 01h
        ret
    loc_00555110:
        xor	eax, eax
        ret
    }
}
// Main 005550A0, 30 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) std::uint32_t __cdecl car_packet_convert_005550a0() {
    __asm {
        fld	dword ptr [offset car_query_motion_z_00bf6db8]
        fabs
        fcomp	qword ptr [offset car_query_tenth_006ef6c8]
        fnstsw	ax
        test	ah, 05h
        jp loc_005550bb
        mov	eax, 01h
        ret
    loc_005550bb:
        xor	eax, eax
        ret
    }
}
// Main 00555080, 30 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) std::uint32_t __cdecl car_packet_convert_00555080() {
    __asm {
        fld	dword ptr [offset car_query_motion_x_00bf6d88]
        fabs
        fcomp	qword ptr [offset car_query_tenth_006ef6c8]
        fnstsw	ax
        test	ah, 05h
        jp loc_0055509b
        mov	eax, 01h
        ret
    loc_0055509b:
        xor	eax, eax
        ret
    }
}
// Main 00554F10, 58 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) void __cdecl car_packet_x87_00554f10() {
    __asm {
        fld	dword ptr [offset car_query_motion_rate_00bf6dc8]
        fmul	dword ptr [offset car_query_rate_scale_006f5a54]
        fcom	dword ptr [offset network::model_render_constant_006ecff8]
        fnstsw	ax
        test	ah, 05h
        jp loc_00554f32
        fstp	st(0)
        fld	dword ptr [offset network::model_render_constant_006ecff8]
        ret
    loc_00554f32:
        fcom	dword ptr [offset network::model_render_constant_006f51f4]
        fnstsw	ax
        and	eax, 04100h
        jne loc_00554f49
        fstp	st(0)
        fld	dword ptr [offset network::model_render_constant_006f51f4]
    loc_00554f49:
        ret
    }
}
// Main 005A1DE0, 79 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) std::uint32_t __cdecl car_packet_mode_005a1de0() {
    __asm {
        push	esi
        call in_server_005f8890
        test	al, al
        je loc_005a1df7
        call selected_server_model_0055ab00
        push	eax
        call nr::physics::get_model_record_004f5970
        jmp loc_005a1e02
    loc_005a1df7:
        call selected_server_model_0055ab00
        push	eax
        call server_model_interface_00562f70
    loc_005a1e02:
        mov	esi, dword ptr [eax + 05aeh]
        add	esp, 04h
        call car_packet_enabled_005a1e30
        test	al, al
        je loc_005a1e28
        call car_packet_ratio_005a1e40
        test	al, al
        je loc_005a1e28
        push	esi
        call track_reset_frame_mode_005a1f00
        add	esp, 04h
        pop	esi
        ret
    loc_005a1e28:
        mov	eax, 02h
        pop	esi
        ret
    }
}
// Main 005A1E30, 3 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) std::uint32_t __cdecl car_packet_enabled_005a1e30() {
    __asm {
        mov	al, 01h
        ret
    }
}
// Main 005A1E40, 189 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) std::uint32_t __cdecl car_packet_ratio_005a1e40() {
    __asm {
        sub	esp, 0ch
        call car_packet_mode_00555060
        cmp	eax, 02h
        jl loc_005a1ef7
        push	esi
        add	eax, 066h
        push	edi
        push	eax
        mov	ecx, offset network::protected_double_configuration_00c055c0
        call network::ProtectedDoubleConfiguration::field_00557d60
        push	06eh
        mov	ecx, offset network::protected_double_configuration_00c055c0
        mov	esi, eax
        call network::ProtectedDoubleConfiguration::field_00557d60
        mov	edi, eax
        call car_packet_x87_00554f10
        fld	dword ptr [esi]
        fmul	dword ptr [edi]
        push	01h
        fdivp	st(1), st
        fmul	dword ptr [offset car_query_ratio_scale_006f6f10]
        fstp	dword ptr [esp + 014h]
        call car_packet_motion_00551950
        fstp	dword ptr [esp + 0ch]
        push	00h
        call car_packet_motion_00551950
        fadd	dword ptr [esp + 010h]
        add	esp, 08h
        fmul	dword ptr [offset nr::physics::track_half_006ea44c]
        fstp	dword ptr [esp + 0ch]
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 00ch
        and	eax, 07fffffffh
        mov	dword ptr [esp + 08h], eax
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 008h
        fcomp	dword ptr [offset menus::audio_percent_scale_006ea4a4]
        pop	edi
        pop	esi
        fnstsw	ax
        and	eax, 04100h
        jne loc_005a1ef7
        _emit 0d9h
        _emit 044h
        _emit 024h
        _emit 008h
        _emit 0d8h
        _emit 074h
        _emit 024h
        _emit 000h
        fcom	dword ptr [offset track_reset_literal_006f49dc]
        fnstsw	ax
        and	eax, 04100h
        jne loc_005a1ef5
        fcomp	dword ptr [offset track_reset_literal_006f6f0c]
        fnstsw	ax
        test	ah, 05h
        jp loc_005a1ef7
        mov	al, 01h
        add	esp, 0ch
        ret
    loc_005a1ef5:
        fstp	st(0)
    loc_005a1ef7:
        xor	al, al
        add	esp, 0ch
        ret
    }
}
// Main 00551950, 43 bytes. Retain x87 width, raw return bits, and native call words.
__declspec(naked) void __cdecl car_packet_motion_00551950(std::uint32_t) {
    __asm {
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 004h
        sub	eax, 00h
        je loc_00551974
        dec	eax
        je loc_0055196d
        dec	eax
        je loc_00551966
        fld	dword ptr [offset car_query_motion_other_00bf6dc0]
        ret
    loc_00551966:
        fld	dword ptr [offset car_query_motion_z_00bf6db8]
        ret
    loc_0055196d:
        fld	dword ptr [offset car_query_motion_y_00bf6da0]
        ret
    loc_00551974:
        fld	dword ptr [offset car_query_motion_x_00bf6d88]
        ret
    }
}
}
