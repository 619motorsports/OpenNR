#pragma runtime_checks("", off)
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reset_providers.h"
#include "game_server_session_step.h"
#include "task_scheduler.h"
#include "physics/model_damage_input.h"
#include "physics/model_initialize.h"
#include "physics/pit_lane_query.h"
#include "network/session_protected_double.h"
#include "physics/track_coordinates.h"

namespace nr2003::core {
// Main 004F6190, 108 bytes. Keep the native call packets and public words.
__declspec(naked) std::uint32_t __fastcall prepare_embedded_car_004f6190(void*) {
    __asm {
        push	esi
        mov	esi, ecx
        push	edi
        lea	edi, [esi + 058eh]
        call car_context_004233a0
        mov	ecx, dword ptr [esi + 0121ah]
        mov	dword ptr [edi], eax
        mov	eax, dword ptr [esi + 01216h]
        push	edi
        mov	dword ptr [esi + 0592h], eax
        mov	dword ptr [esi + 0596h], ecx
        call map_car_configuration_00432cf0
        mov	dword ptr [esi + 058ah], eax
        mov	edx, dword ptr [eax + 01bch]
        mov	dword ptr [esi + 0582h], edx
        mov	eax, dword ptr [eax + 01c0h]
        mov	dword ptr [esi + 0586h], eax
        mov	eax, dword ptr [esi + 058ah]
        add	esp, 04h
        mov	ecx, dword ptr [eax + 098h]
        mov	edx, dword ptr [eax]
        push	ecx
        push	edx
        push	esi
        lea	ecx, [esi + 0ch]
        call configure_embedded_car_0051a730
        pop	edi
        pop	esi
        ret
    }
}
// Main 004F6200, 142 bytes. Keep the native call packets and public words.
__declspec(naked) std::uint32_t __fastcall update_embedded_car_004f6200(void*) {
    __asm {
        sub	esp, 040h
        push	esi
        mov	esi, ecx
        mov	al, byte ptr [esi + 059bh]
        test	al, al
        je loc_004f6258
        mov	eax, dword ptr [esi + 05b2h]
        lea	ecx, [eax + 4*eax]
        lea	ecx, [ecx + 4*ecx]
        lea	edx, [eax + 4*ecx]
        mov	ecx, dword ptr [esi + 013a7h]
        lea	eax, [eax + 2*edx]
        mov	edx, dword ptr [ecx + 08h]
        cmp	edx, 01h
        lea	eax, [4*eax + nr::physics::model_aux_records_00b32e20 + 0cch]
        jne loc_004f624a
        mov	ecx, dword ptr [eax + 019ch]
        test	ecx, ecx
        jne loc_004f624a
        push	eax
        call restore_car_samples_005f6020
        add	esp, 04h
    loc_004f624a:
        push	00h
        mov	ecx, esi
        call TrackInitialModel::reset_0052d910
        pop	esi
        add	esp, 040h
        ret
    loc_004f6258:
        push	edi
        mov	edi, dword ptr [esi + 05b2h]
        call selected_server_model_0055ab00
        cmp	edi, eax
        pop	edi
        jne loc_004f6289
        mov	eax, dword ptr [esi + 04h]
        test	eax, eax
        je loc_004f6289
        lea	edx, [esp + 04h]
        push	edx
        call build_embedded_car_packet_005a2040
        add	esp, 04h
        _emit 08dh
        _emit 044h
        _emit 024h
        _emit 004h
        mov	ecx, esi
        push	eax
        call ServerModelReceiver::receive_extended_005a1740
    loc_004f6289:
        pop	esi
        add	esp, 040h
        ret
    }
}
// Main 004F6290, 3 bytes. Keep the native call packets and public words.
__declspec(naked) std::uint32_t __fastcall embedded_car_false_004f6290(void*) {
    __asm {
        xor	al, al
        ret
    }
}
// Main 004F62A0, 7 bytes. Keep the native call packets and public words.
__declspec(naked) float __fastcall embedded_car_zero_004f62a0(void*) {
    __asm {
        fld	dword ptr [offset nr::physics::track_zero_006ea454]
        ret
    }
}
// Main 004F62B0, 16 bytes. Keep the native call packets and public words.
__declspec(naked) void* __fastcall embedded_car_damage_004f62b0(void*) {
    __asm {
        mov	ecx, dword ptr [ecx + 05b2h]
        push	ecx
        call nr::physics::get_model_damage_00567610
        add	esp, 04h
        ret
    }
}
// Main 004F62C0, 16 bytes. Keep the native call packets and public words.
__declspec(naked) void* __fastcall snapshot_embedded_car_damage_004f62c0(void*) {
    __asm {
        mov	ecx, dword ptr [ecx + 05b2h]
        push	ecx
        call nr::physics::snapshot_model_damage_00567630
        add	esp, 04h
        ret
    }
}
// Main 004F62D0, 14 bytes. Keep the native call packets and public words.
__declspec(naked) std::uint32_t __fastcall restore_embedded_car_damage_004f62d0(void*) {
    __asm {
        mov	eax, dword ptr [ecx + 05b2h]
        push	eax
        call nr::physics::restore_model_damage_00567660
        pop	ecx
        ret
    }
}
// Main 004F62E0, 30 bytes. Keep the native call packets and public words.
__declspec(naked) void* __fastcall embedded_car_position_004f62e0(void*) {
    __asm {
        mov	eax, dword ptr [ecx + 05b2h]
        lea	ecx, [eax + 4*eax]
        lea	ecx, [ecx + 4*ecx]
        lea	edx, [eax + 4*ecx]
        lea	eax, [eax + 2*edx]
        lea	ecx, [4*eax + nr::physics::model_aux_records_00b32e20]
        jmp car_aux_position_005a1430
    }
}
// Main 004F6300, 30 bytes. Keep the native call packets and public words.
__declspec(naked) void* __fastcall embedded_car_motion_004f6300(void*) {
    __asm {
        mov	eax, dword ptr [ecx + 05b2h]
        lea	ecx, [eax + 4*eax]
        lea	ecx, [ecx + 4*ecx]
        lea	edx, [eax + 4*ecx]
        lea	eax, [eax + 2*edx]
        lea	ecx, [4*eax + nr::physics::model_aux_records_00b32e20]
        jmp car_aux_motion_005a1440
    }
}
// Main 0052E820, 127 bytes. Keep the native call packets and public words.
__declspec(naked) std::uint32_t __fastcall select_embedded_car_lane_0052e820(void*) {
    __asm {
        mov	eax, dword ptr [offset nr::physics::selected_model_00760b38]
        push	esi
        mov	esi, ecx
        push	edi
        cmp	esi, eax
        mov	edi, dword ptr [esi + 01397h]
        jne loc_0052e849
        push	07fffffffh
        call nr::physics::pit_lane_record_004fff50
        add	esp, 04h
        mov	dword ptr [esi + 021e8h], eax
        pop	edi
        pop	esi
        ret
    loc_0052e849:
        call nr::physics::race_mode_005099b0
        cmp	eax, 05h
        jne loc_0052e866
        push	00h
        call nr::physics::pit_lane_record_004fff50
        add	esp, 04h
        mov	dword ptr [esi + 021e8h], eax
        pop	edi
        pop	esi
        ret
    loc_0052e866:
        call nr::physics::race_mode_005099b0
        cmp	eax, 07h
        jne loc_0052e88d
        mov	eax, dword ptr [esi + 0139bh]
        test	eax, eax
        jge loc_0052e88d
        push	00h
        call nr::physics::pit_lane_record_004fff50
        add	esp, 04h
        mov	dword ptr [esi + 021e8h], eax
        pop	edi
        pop	esi
        ret
    loc_0052e88d:
        push	edi
        call nr::physics::pit_lane_record_004fff50
        add	esp, 04h
        mov	dword ptr [esi + 021e8h], eax
        pop	edi
        pop	esi
        ret
    }
}
// Main 0051A730, 155 bytes. Keep the native call packets and public words.
__declspec(naked) std::uint32_t __fastcall configure_embedded_car_0051a730(void*,void*,void*,std::uint32_t,std::uint32_t) {
    __asm {
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 004h
        push	ebx
        mov	ebx, ecx
        push	ebp
        push	esi
        push	edi
        mov	dword ptr [ebx + 056eh], eax
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 018h
        mov	dword ptr [ebx + 0566h], eax
        mov	ecx, dword ptr [offset car_template_head_00727280]
        lea	ebp, [ebx + 0444h]
        mov	edx, dword ptr [ecx + 4*eax]
        mov	edi, ebp
        mov	dword ptr [ebx + 056ah], edx
        mov	ecx, dword ptr [offset car_template_head_00727280]
        mov	esi, dword ptr [ecx + 4*eax]
        mov	ecx, 0ah
        add	esi, 044h
        rep movsd
        mov	edx, dword ptr [ebp]
        xor	esi, esi
        add	edx, 02h
        test	edx, edx
        jle loc_0051a7a6
        lea	edi, [ebx + 0448h]
    loc_0051a786:
        lea	eax, [esi + 066h]
        mov	ecx, offset car_configuration_fields_00c03350
        push	eax
        call network::ProtectedDoubleConfiguration::field_00557d60
        mov	ecx, dword ptr [eax]
        inc	esi
        mov	dword ptr [edi], ecx
        mov	edx, dword ptr [ebp]
        add	edx, 02h
        add	edi, 04h
        cmp	esi, edx
        jl loc_0051a786
    loc_0051a7a6:
        push	06eh
        mov	ecx, offset car_configuration_fields_00c03350
        call network::ProtectedDoubleConfiguration::field_00557d60
        mov	eax, dword ptr [eax]
        _emit 08bh
        _emit 04ch
        _emit 024h
        _emit 01ch
        pop	edi
        pop	esi
        mov	dword ptr [ebx + 0468h], eax
        mov	dword ptr [ebx + 046ch], ecx
        pop	ebp
        pop	ebx
        ret	0ch
    }
}
// Main 005A2040, 523 bytes. Keep the native call packets and public words.
__declspec(naked) std::uint32_t __cdecl build_embedded_car_packet_005a2040(void*) {
    __asm {
        push	ebx
        push	esi
        push	edi
        call selected_server_model_0055ab00
        mov	esi, dword ptr [esp + 010h]
        push	020h
        push	esi
        mov	ebx, eax
        call network::set_packet_count_005c3670
        mov	al, byte ptr [esi]
        add	esp, 08h
        and	eax, 03fh
        or	al, -040h
        mov	word ptr [esi], ax
        call in_server_005f8890
        test	al, al
        je loc_005a2093
        call server_simulation_tick_00546840
        push	eax
        call network::count10_005cebb0
        mov	cx, word ptr [esi + 02h]
        push	ebx
        mov	edx, ecx
        xor	edx, eax
        and	edx, 03ffh
        xor	edx, ecx
        mov	word ptr [esi + 02h], dx
        call nr::physics::get_model_record_004f5970
        jmp loc_005a20b8
    loc_005a2093:
        call network::background_count_005f7cb0
        push	eax
        call network::count10_005cebb0
        mov	cx, word ptr [esi + 02h]
        push	ebx
        mov	edx, ecx
        xor	edx, eax
        and	edx, 03ffh
        xor	edx, ecx
        mov	word ptr [esi + 02h], dx
        call server_model_interface_00562f70
    loc_005a20b8:
        mov	edi, dword ptr [eax + 05aeh]
        mov	ecx, dword ptr [esi + 03ch]
        mov	eax, dword ptr [eax + 05b2h]
        add	esp, 08h
        xor	eax, ecx
        and	eax, 07fh
        push	ebx
        xor	eax, ecx
        mov	dword ptr [esi + 03ch], eax
        call server_model_interface_00562f70
        mov	ecx, dword ptr [eax + 01510h]
        mov	edx, ecx
        mov	dword ptr [esp + 014h], ecx
        push	edx
        push	offset track_reset_descriptor_00e0b704
        call pack_track_reset_value_005beac0
        mov	cx, word ptr [esi + 02h]
        shl	eax, 0ah
        xor	eax, ecx
        and	eax, 07c00h
        xor	eax, ecx
        mov	word ptr [esi + 02h], ax
        call car_packet_flag_00555120
        mov	cx, word ptr [esi + 02h]
        and	ecx, 07fffh
        shl	eax, 0fh
        xor	ecx, eax
        mov	word ptr [esi + 02h], cx
        call car_packet_x87_00554fa0
        fstp	dword ptr [esp + 08h]
        add	esp, 08h
        push	offset track_reset_descriptor_00e0b6dc
        call pack_track_reset_value_005beac0
        mov	ecx, dword ptr [esi + 03ch]
        add	esp, 08h
        shl	eax, 07h
        xor	eax, ecx
        and	eax, 03f80h
        xor	eax, ecx
        mov	dword ptr [esi + 03ch], eax
        mov	ecx, dword ptr [offset car_packet_flag_00c0819c]
        shl	ecx, 01fh
        mov	edx, ecx
        xor	edx, eax
        and	edx, 07fffffffh
        xor	edx, ecx
        mov	dword ptr [esi + 03ch], edx
        call car_packet_mode_00555060
        mov	ecx, dword ptr [esi + 03ch]
        shl	eax, 0eh
        xor	eax, ecx
        and	eax, 01c000h
        xor	eax, ecx
        mov	dword ptr [esi + 03ch], eax
        call car_packet_value_005550c0
        push	eax
        call car_packet_convert_005550a0
        push	eax
        call car_packet_convert_00555080
        push	eax
        call car_packet_convert_005a2250
        mov	ecx, dword ptr [esi + 03ch]
        shl	eax, 011h
        xor	eax, ecx
        and	eax, 060000h
        xor	eax, ecx
        mov	dword ptr [esi + 03ch], eax
        call car_packet_x87_00554f10
        fstp	dword ptr [esp + 08h]
        add	esp, 08h
        push	offset track_reset_descriptor_00e0b6c0
        call pack_track_reset_value_005beac0
        mov	ecx, dword ptr [esi + 03ch]
        add	esp, 08h
        shl	eax, 013h
        xor	eax, ecx
        and	eax, 01ff80000h
        xor	eax, ecx
        mov	dword ptr [esi + 03ch], eax
        call car_packet_mode_005a1de0
        mov	ecx, dword ptr [esi + 03ch]
        shl	eax, 01dh
        xor	eax, ecx
        and	eax, 060000000h
        xor	eax, ecx
        mov	dword ptr [esi + 03ch], eax
        mov	eax, dword ptr [edi + 054h]
        mov	dword ptr [esi + 038h], eax
        mov	ecx, dword ptr [edi]
        mov	dword ptr [esi + 04h], ecx
        mov	edx, dword ptr [edi + 04h]
        mov	dword ptr [esi + 08h], edx
        mov	eax, dword ptr [edi + 08h]
        mov	dword ptr [esi + 0ch], eax
        mov	ecx, dword ptr [edi + 07ch]
        mov	dword ptr [esi + 010h], ecx
        mov	edx, dword ptr [edi + 080h]
        mov	dword ptr [esi + 014h], edx
        mov	eax, dword ptr [edi + 084h]
        mov	dword ptr [esi + 018h], eax
        mov	ecx, dword ptr [edi + 088h]
        mov	dword ptr [esi + 01ch], ecx
        mov	edx, dword ptr [edi + 0ch]
        mov	dword ptr [esi + 020h], edx
        mov	eax, dword ptr [edi + 010h]
        mov	dword ptr [esi + 024h], eax
        mov	ecx, dword ptr [edi + 014h]
        mov	dword ptr [esi + 028h], ecx
        mov	edx, dword ptr [edi + 08ch]
        mov	dword ptr [esi + 02ch], edx
        mov	eax, dword ptr [edi + 090h]
        mov	dword ptr [esi + 030h], eax
        mov	ecx, dword ptr [edi + 094h]
        mov	dword ptr [esi + 034h], ecx
        pop	edi
        pop	esi
        pop	ebx
        ret
    }
}
}
