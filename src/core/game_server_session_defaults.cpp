#include "game_server_session_transition.h"
#include "../physics/track_coordinates.h"

namespace nr2003::core {
// NR2003.exe 0054B410, 125 bytes. Each result rounds to a stored native float.
void __thiscall ServerSessionPacket::initialize_fields_0054b410() {
    auto* packet = reinterpret_cast<std::uint8_t*>(this);
    for (std::uint32_t index = 0; index < 11; ++index)
        server_packet_field<float>(packet, 0x10 + index * 4) = session_packet_value_005486a0(packet, index);
    for (std::uint32_t index = 0; index < 4; ++index)
        server_packet_field<float>(packet, 0x3C + index * 4) = session_packet_value_00548c50(packet, index);
    server_packet_field<float>(packet, 0x4C) = session_packet_value_00548910(packet);
    server_packet_field<float>(packet, 0x50) = session_packet_value_00548960(packet);
    server_packet_field<float>(packet, 0x54) = session_packet_value_005487f0(packet);
    server_packet_field<float>(packet, 0x58) = session_packet_value_00548360(packet);
    server_packet_field<float>(packet, 0x5C) = session_packet_value_005488b0(packet);
    server_packet_field<float>(packet, 0x60) = session_packet_value_00548850(packet);
    server_packet_field<std::uint32_t>(packet, 0x64) = 0;
}

static bool session_time_is_zero(std::uint8_t* value) {
    using nr::physics::track_zero_006ea454;
    std::uint16_t status;
    __asm {
        mov eax, value
        fld dword ptr [eax]
        fcomp track_zero_006ea454
        fnstsw status
    }
    return (status & 0x4400) == 0x4000;
}

// NR2003.exe 0056E7B0, 91 bytes. The second x87 comparison reloads the time field.
std::uint8_t __cdecl skip_server_session_0056e7b0(void* configuration, std::uint32_t session) {
    auto* bytes = static_cast<std::uint8_t*>(configuration);
    const auto last = server_packet_field<std::uint32_t>(bytes, 0x67) - 1u;
    if (static_cast<std::int32_t>(session) >= static_cast<std::int32_t>(last)) return 0;
    auto* record = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(bytes) + session * 8u);
    if (session_time_is_zero(record + 0x6F) && server_packet_field<std::uint16_t>(record, 0x6D) == 0x7FFF) return 1;
    if (server_packet_field<std::uint32_t>(record, 0x6F) == 0x4913A800
        && server_packet_field<std::uint16_t>(record, 0x6D) == 0) return 1;
    return session_time_is_zero(record + 0x6F) && server_packet_field<std::uint16_t>(record, 0x6D) == 0;
}
}
