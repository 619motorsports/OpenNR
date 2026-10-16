#include "game_server_receive.h"
#include "../network/communication.h"

namespace nr2003::core {
// NR2003.exe 005A1810, 99 bytes. The header reload follows all four forward copies.
__declspec(noinline) std::uint32_t __thiscall ServerModelReceiver::receive_short_005a1810(std::uint8_t* packet) {
    struct Capture {
        std::uint8_t* model;
        std::uint8_t* packet;
    } volatile saved;
    __asm {
        mov saved.model, ecx
        mov eax, packet
        mov saved.packet, eax
    }
    server_packet_field<std::uint32_t>(saved.model, 0x5B6) = 0;
    server_packet_field<std::uint32_t>(saved.model, 0x5BA) = 2;
    for (std::uint32_t offset = 0; offset != 16; offset += 4)
        server_packet_field<std::uint32_t>(saved.model, 0x603 + offset) =
            server_packet_field<std::uint32_t>(saved.packet, offset);
    const auto header = server_packet_field<std::uint16_t>(saved.packet, 0);
    const auto tick = network::count10_005cebb0((header >> 1) & 0x3FFu);
    server_packet_field<std::uint32_t>(saved.model, 0x5BF) = tick;
    server_packet_field<std::uint8_t>(saved.model, 0x5BE) = 0;
    return tick;
}
}
