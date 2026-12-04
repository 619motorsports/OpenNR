#include "game_server_receive.h"
#include "../network/communication.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
}
#endif

namespace {
using nr2003::core::server_packet_field;

template<auto Count>
std::uint32_t receive_short(std::uint8_t* model, std::uint8_t* packet) {
    server_packet_field<std::uint32_t>(model, 0x5B6) = 0;
    server_packet_field<std::uint32_t>(model, 0x5BA) = 2;
    for (std::uint32_t offset = 0; offset != 16; offset += 4)
        server_packet_field<std::uint32_t>(model, 0x603 + offset) =
            server_packet_field<std::uint32_t>(packet, offset);
    const auto header = server_packet_field<std::uint16_t>(packet, 0);
    const auto tick = Count((header >> 1) & 0x3FFu);
    server_packet_field<std::uint32_t>(model, 0x5BF) = tick;
    server_packet_field<std::uint8_t>(model, 0x5BE) = 0;
    return tick;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 005A1320.
std::uint32_t __fastcall receive_track_reset_short_005a1320(void* model, void*, std::uint8_t* packet) {
    return receive_short<count10_005ce6c0>(static_cast<std::uint8_t*>(model), packet);
}
}
#else
namespace nr2003::core {
// Main 005A1810 reloads the header after the four copies.
std::uint32_t __thiscall ServerModelReceiver::receive_short_005a1810(std::uint8_t* packet) {
    return receive_short<network::count10_005cebb0>(reinterpret_cast<std::uint8_t*>(this), packet);
}
}
#endif
