#include "game_server_model_prepare.h"

namespace nr2003::core {
// NR2003.exe 0052E4E0, 241 bytes. The first packed-word write retains its native undefined upper bits.
void __thiscall ModelPreparation::send_damage_0052e4e0(std::uint32_t mode) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto event = server_packet_field<std::uint32_t>(model, 0x1CA6);
    volatile std::uint32_t packet[6];
    packet[0] = game_server_sequence_00544be0();
    const auto session = game_server_session_index_00509990();
    __asm {
        mov eax, session
        lea edx, packet
        mov ecx, dword ptr [edx + 4]
        xor eax, ecx
        and eax, 0FFFFFFFh
        xor ecx, eax
        mov dword ptr [edx + 4], ecx
    }
    const auto phase = game_server_session_mode_005099a0();
    packet[1] = (packet[1] & 0x0FFFFFFFu) ^ (phase << 28);
    const auto index = server_packet_field<std::int32_t>(model, 0x5B2);
    auto* damage = nr::physics::get_model_damage_00567610(index);
    packet[2] = server_packet_field<std::uint32_t>(damage, 0);
    packet[3] = server_packet_field<std::uint32_t>(damage, 4);
    packet[4] = server_packet_field<std::uint32_t>(damage, 8);
    packet[5] = server_packet_field<std::uint32_t>(damage, 12);
    const auto request = *reinterpret_cast<volatile std::uint32_t*>(&mode);
    auto* data = const_cast<std::uint32_t*>(packet + 2);
    if (request == 1) {
        if (event == 0 || damage_packet_state_00547f90(data) != 0) return;
    } else if (request == 2) {
        if (damage_packet_state_00547f90(data) != 0) return;
        if (event == 0) event = 0x22;
    } else {
        if (request != 3) return;
        server_packet_field<std::uint32_t>(model, 0x1CA6) = 0;
        event = 0;
    }
    adjust_model_damage_packet_00547fa0(data, event);
    auto* input = const_cast<std::uint32_t*>(packet);
    auto* receiver = static_cast<ModelDamageReceiver*>(server_simulation_interface_00538ad0());
    receiver->receive_0053eed0(input);
}
}
