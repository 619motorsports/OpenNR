#include "game_server_track_state.h"

namespace nr2003::core {

static const double controller_random_span_006ea4e8 = -90.0;

// Main 0051A9C0, 246 bytes. Service calls can change the countdown and flags.
void TrackControllerState::advance_flags_0051a9c0() {
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    auto flags = server_packet_field<std::uint32_t>(object, 0x548);
    if (flags & 0x20) return;
    if (flags & 2) {
        std::int32_t stage;
        if (in_background_005f8870()) stage = network::controller_stage_thunk_005672e0();
        else {
            if (!in_server_005f8890()) return;
            stage = game_server_model_mode_00509b60(-1);
        }
        if (stage < 2) return;
        const auto count = server_packet_field<std::uint32_t>(object, 0x54c);
        if (static_cast<std::int32_t>(count) < 0) {
            std::uint32_t converted;
            __asm {
                push 0
                call random_uniform_005f56b0
                fmul qword ptr [controller_random_span_006ea4e8]
                add esp, 4
                call _ftol
                mov converted, eax
            }
            server_packet_field<std::uint32_t>(object, 0x54c) = 90u - converted;
            return;
        }
        const auto next = count - 1u;
        server_packet_field<std::uint32_t>(object, 0x54c) = next;
        if (static_cast<std::int32_t>(next) < 0) {
            flags = server_packet_field<std::uint32_t>(object, 0x548);
            server_packet_field<std::uint32_t>(object, 0x548) = flags | 0x20u;
            server_packet_field<std::uint32_t>(object, 0x550) = 0x3e800000u;
        }
        return;
    }
    flags = server_packet_field<std::uint32_t>(object, 0x548);
    if (((1u << ((flags >> 4) & 1u)) & (flags >> 2) & 3u) == 0) return;
    flags = server_packet_field<std::uint32_t>(object, 0x548);
    if ((flags & 0x10u) >= 0x20u) return;
    const auto selected = ((((flags & 0xfffffff0u) - 1u) ^ flags) & 0x10u) ^ flags;
    server_packet_field<std::uint32_t>(object, 0x548) = selected;
    server_packet_field<std::uint32_t>(object, 0x548) = (selected & 0xfffffffdu) ^ 2u;
}
}
