#include "game_server_model_updates.h"
#include "../physics/track_coordinates.h"

namespace nr2003::core {
// A fragment of 0054B0D0. Keep the clamped value live until all three component stores.
static void write_model_component(void* damage, void* object, std::uint32_t source_offset, std::uint32_t target_offset) {
    using nr::physics::track_one_006e97d8;
    __asm {
        mov edx, damage
        add edx, source_offset
        fld dword ptr [edx]
        fcom dword ptr [track_one_006e97d8]
        fnstsw ax
        test ax, 04100h
        jnz component_value
        fstp st(0)
        fld dword ptr [track_one_006e97d8]
    component_value:
        mov ecx, object
        add ecx, target_offset
        mov eax, [ecx]
        fst dword ptr [eax + 03Ch]
        fld dword ptr [eax + 038h]
        fmul dword ptr [eax + 020h]
        fmulp st(1), st(0)
        fsubr dword ptr [track_one_006e97d8]
        fld st(0)
        fmul dword ptr [eax + 014h]
        fstp dword ptr [eax + 024h]
        fld st(0)
        fmul dword ptr [eax + 018h]
        fstp dword ptr [eax + 028h]
        fmul dword ptr [eax + 01Ch]
        fstp dword ptr [eax + 02Ch]
    }
}

// NR2003.exe 0054B0D0, 432 bytes.
void __cdecl write_session_model_packet_0054b0d0(void* damage, void* object, std::uint32_t enabled) {
    auto* input = static_cast<std::uint8_t*>(damage);
    auto* output = static_cast<std::uint8_t*>(object);
    for (std::uint32_t index = 0; index < 4; ++index) {
        const auto value = server_packet_field<std::uint8_t>(input, 2);
        auto* component = server_packet_field<std::uint8_t*>(output, 0x18u + index * 4u);
        const auto mask = 3u << (index * 2u);
        server_packet_field<std::uint8_t>(component, 0x40) = (value & mask) == mask;
    }
    if (*reinterpret_cast<volatile std::uint8_t*>(&enabled) == 0) return;
    for (std::uint32_t index = 0; index < 5; ++index)
        write_model_component(input, output, 0x14u + index * 4u, index == 0 ? 0x38u : 0x24u + index * 4u);
    reinterpret_cast<ServerBankModel*>(output)->refresh_00577cb0();
}
}
