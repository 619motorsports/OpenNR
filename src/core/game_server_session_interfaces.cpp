#include "game_server_session_transition.h"
#include "../physics/model_wear.h"

namespace nr2003::core {
// NR2003.exe .data word 0074C6F4, initialized to 0xffffffff.
volatile std::uint32_t server_interface_session_0074c6f4 = 0xffffffffu;

// NR2003.exe 00538AC0, six bytes; 00538AF0, fourteen bytes.
void* __cdecl server_session_interface_00538ac0() {
    return *reinterpret_cast<void* volatile*>(server_session_interface_00be0e2c);
}
void* __cdecl server_named_interface_00538af0(std::uint32_t index) {
    auto* table = *reinterpret_cast<std::uint8_t* volatile*>(server_named_interfaces_00be0e58);
    return server_packet_field<void*>(table, index * 4u);
}

static void session_interface_callback(void* object, std::uint32_t offset) {
    auto* table = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(object), 0);
    using Callback = void (__fastcall*)(void*);
    server_packet_field<Callback>(table, offset)(object);
}

// NR2003.exe 00538CC0, 95 bytes. Preserve callback order before the final mode and session queries.
void __cdecl begin_session_interfaces_00538cc0() {
    session_interface_callback(nr::physics::model_interface_00538ab0(), 8);
    session_interface_callback(server_session_interface_00538ac0(), 8);
    session_interface_callback(nr::physics::race_interface_00538ae0(), 8);
    session_interface_callback(server_simulation_interface_00538ad0(), 8);
    for (std::uint32_t index = 0; index < 26; ++index)
        session_interface_callback(server_named_interface_00538af0(index), 8);
    const auto mode = game_server_session_mode_005099a0();
    *reinterpret_cast<volatile std::uint32_t*>(server_interface_mode_00be0e64) = mode;
    const auto session = game_server_session_index_00509990();
    server_interface_session_0074c6f4 = session;
}

// NR2003.exe 00538D20, 74 bytes.
void __cdecl end_session_interfaces_00538d20() {
    for (std::uint32_t index = 0; index < 26; ++index)
        session_interface_callback(server_named_interface_00538af0(index), 12);
    session_interface_callback(server_simulation_interface_00538ad0(), 12);
    session_interface_callback(nr::physics::race_interface_00538ae0(), 12);
    session_interface_callback(server_session_interface_00538ac0(), 12);
    session_interface_callback(nr::physics::model_interface_00538ab0(), 12);
}
}
