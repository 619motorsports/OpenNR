#include "game_server_session_transition.h"
#include "../physics/model_initialize.h"
#include "../physics/model_wear.h"
#include "../network/communication.h"
#include "../network/context_protocol.h"

namespace nr2003::core {
// NR2003.exe 0055AB00, six bytes; 00562F70, 29 bytes; 00592DB0, ten bytes; 00538AD0, six bytes.
std::int32_t __cdecl selected_server_model_0055ab00() {
    return *reinterpret_cast<volatile std::int32_t*>(server_selected_model_00c06926);
}
std::uint8_t* __cdecl server_model_interface_00562f70(std::uint32_t model) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(server_model_interfaces_00c12030) + model * 0x15B8u);
}
std::uint8_t* __cdecl server_model_packet_00592db0(std::uint8_t* model) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x1493u);
}
void* __cdecl server_simulation_interface_00538ad0() {
    return *reinterpret_cast<void* volatile*>(server_simulation_interface_00be0e30);
}

// NR2003.exe 00547EE0, 52 bytes. The packet-type setter precedes the two payload reads.
void __cdecl initialize_server_model_packet_00547ee0(std::uint8_t* packet, std::uint32_t model) {
    server_packet_field<std::uint32_t>(packet, 0) = 0;
    server_packet_field<std::uint32_t>(packet, 4) = 0;
    server_packet_field<std::uint32_t>(packet, 8) = 0;
    server_packet_field<std::uint32_t>(packet, 12) = 0;
    network::set_packet_count_005c3670(packet, 0x10);
    const auto previous = server_packet_field<std::uint32_t>(packet, 4);
    const auto current_model = *reinterpret_cast<volatile std::uint32_t*>(&model);
    server_packet_field<std::uint32_t>(packet, 4) = ((previous ^ current_model) & 0x7F) ^ previous;
}

// NR2003.exe 0054B3C0, 28 bytes.
void __thiscall ServerSessionPacket::construct_0054b3c0(std::uint32_t model) {
    initialize_server_model_packet_00547ee0(reinterpret_cast<std::uint8_t*>(this), model);
    initialize_fields_0054b410();
}

// NR2003.exe 0053D5F0, 20 bytes. EAX retains the output pointer; only its first byte receives a store.
std::uint8_t* __thiscall ServerRaceFlags::read_flag_0053d5f0(std::uint8_t* output, std::int32_t model) {
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this)
        + 0xCBu + static_cast<std::uint32_t>(model));
    *static_cast<volatile std::uint8_t*>(output) = flag;
    return output;
}

// NR2003.exe 00509B60, 102 bytes.
std::int32_t __cdecl game_server_model_mode_00509b60(std::int32_t model) {
    game_server_phase_00544e60();
    if (model != -1 && nr::physics::race_mode_005099b0() == 5
        && server_packet_field<std::int32_t>(game_server_session_00bebd38, 0xB9) < 5) {
        auto flag = static_cast<std::uint32_t>(model);
        auto* race = static_cast<ServerRaceFlags*>(nr::physics::race_interface_00538ae0());
        race->read_flag_0053d5f0(reinterpret_cast<std::uint8_t*>(&flag), model);
        if ((flag & 2) == 0) {
            auto* status = nr::physics::model_interface_00538ab0();
            auto* table = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(status), 0);
            using Records = nr::physics::ModelLapRecords* (__fastcall*)(void*);
            const auto get_records = server_packet_field<Records>(table, 0x30);
            const auto count = get_records(status)->lap_count_005443c0(model);
            if (count != server_session_laps_00509a00())
                return server_packet_field<std::int32_t>(game_server_session_00bebd38, 0xB9);
        }
        return 5;
    }
    return server_packet_field<std::int32_t>(game_server_session_00bebd38, 0xB9);
}

// NR2003.exe 005A0B20, 56 bytes. Reload the second field before the first result store.
void __thiscall ServerSessionAuxiliary::shift_ticks_005a0b20(std::uint32_t delta) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(this);
    const auto first = network::count10_005cebb0(server_packet_field<std::uint32_t>(bytes, 0x314) + delta);
    const auto second = server_packet_field<std::uint32_t>(bytes, 0x318);
    server_packet_field<std::uint32_t>(bytes, 0x314) = first;
    const auto shifted = network::count10_005cebb0(second + delta);
    server_packet_field<std::uint32_t>(bytes, 0x318) = shifted;
}

// NR2003.exe 005467E0, 60 bytes.
void __cdecl finish_server_phase_two_005467e0() {
    set_server_phase_count_00544ea0(1);
    const auto ticks = server_ticks_00509a60();
    const auto count = static_cast<std::uint32_t>(network::server_count_005f7cc0());
    const auto delta = count - ticks;
    for (std::uint32_t model = 0; model < 48; ++model) {
        auto* record = reinterpret_cast<ServerSessionAuxiliary*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20)
            + model * 0x32Cu);
        record->shift_ticks_005a0b20(delta);
    }
}
}
