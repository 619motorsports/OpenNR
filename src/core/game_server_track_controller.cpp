#include "game_server_track_controller.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {

// Main 0051A830, 53 bytes. Capture the next word before publishing the previous one.
__declspec(noinline) void TrackFrameController::configure_0051a830(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* home = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    const auto first = home[0];
    const auto second = home[1];
    server_packet_field<std::uint32_t>(object, 0x470) = first;
    const auto third = home[2];
    server_packet_field<std::uint32_t>(object, 0x474) = second;
    const auto fourth = home[3];
    server_packet_field<std::uint32_t>(object, 0x478) = third;
    const auto fifth = home[4];
    server_packet_field<std::uint32_t>(object, 0x47c) = fourth;
    server_packet_field<std::uint32_t>(object, 0x480) = fifth;
}

// Main 00413E20, 6 bytes. This view does not establish the complete rules-object extent.
__declspec(noinline) std::uint8_t* __cdecl get_track_model_rules_00413e20() {
    return track_model_rules_0076acf8;
}

// Main 00401AB0, 94 bytes. The first output can overwrite the second input in the rules table.
void TrackFrameModel::read_rules_00401ab0() {
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    const auto index = server_packet_field<std::uint32_t>(object, 0x5b2);
    auto* rules = get_track_model_rules_00413e20();
    const auto first = index < 48 ? server_packet_field<std::uint32_t>(rules, 0x188 + index * 13) : ~0u;
    server_packet_field<std::uint32_t>(object, 0x1afe) = first;
    rules = get_track_model_rules_00413e20();
    const auto second = index < 48 ? server_packet_field<std::uint32_t>(rules, 0x18c + index * 13) : ~0u;
    server_packet_field<std::uint32_t>(object, 0x1b02) = second;
}

}
