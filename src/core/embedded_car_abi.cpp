#pragma runtime_checks("", off)
#include "embedded_car_interface.h"
#include "game_server_receive.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reset_providers.h"
#include "game_server_session_step.h"
#include "task_scheduler.h"
#include "physics/model_damage_input.h"
#include "physics/model_initialize.h"
#include "network/session_protected_double.h"

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
template<class T> struct Packed { T value; };
#pragma pack(pop)
template<class T = std::uint32_t>
T read_car_word(const void* model, unsigned offset) {
    return reinterpret_cast<const volatile Packed<T>*>(
        static_cast<const std::uint8_t*>(model) + offset)->value;
}
}

// Main 004F6200. Restore samples before resetting an active car.
std::uint32_t __fastcall update_embedded_car_004f6200(void* car) {
    if (read_car_word<std::uint8_t>(car, 0x59b)) {
        const auto row = read_car_word(car, 0x5b2);
        auto* const samples = reinterpret_cast<std::uint8_t*>(nr::physics::model_aux_records_00b32e20) +
            row * 0x32cu + 0x0cc;
        if (read_car_word(read_car_word<const void*>(car, 0x13a7), 8) == 1 &&
            read_car_word(samples, 0x19c) == 0)
            restore_car_samples_005f6020(samples);
        return static_cast<TrackInitialModel*>(car)->reset_0052d910(0);
    }
    const auto row = read_car_word(car, 0x5b2);
    const auto selected = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    if (row != selected) return selected;
    if (!read_car_word(car, 4)) return 0;
    std::uint8_t packet[0x40];
    build_embedded_car_packet_005a2040(packet);
    return static_cast<ServerModelReceiver*>(car)->receive_extended_005a1740(packet);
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
