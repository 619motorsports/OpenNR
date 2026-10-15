#include "game_server_session_transition.h"

namespace nr2003::core {
// NR2003.exe 00544C50, 32 bytes.
void __cdecl reset_server_context_phase_00544c50(std::uint8_t* context) {
    if (game_server_record_state_00544d20(context) == 3) set_game_server_record_state_00544c20(context, 2);
}

// NR2003.exe 00544C70, 114 bytes. Both context-index queries repeat for every model.
void __cdecl reset_server_context_models_00544c70(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    server_record_field<std::uint32_t>(index, -0x18F) = 0;
    server_record_field<std::uint32_t>(index, -0x18B) = 0;
    for (std::int32_t model = 0; model < 48; ++model) {
        const auto first = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(first, -0x186 + model * 4) = 0xFFFFFFFF;
        const auto second = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(second, -0xC6 + model * 4) = 0xFFFFFFFF;
    }
}

// NR2003.exe 00544CF0, 48 bytes. Preserve the two DWORD stores for the native negative-five timestamp.
void __cdecl reset_server_context_time_00544cf0(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    server_record_field<std::uint32_t>(index, -0x18F) = 0;
    server_record_field<std::uint32_t>(index, -0x18B) = 0xC0140000;
}

// NR2003.exe 00509BD0, 27 bytes.
void __cdecl set_server_model_mode_00509bd0(std::uint32_t mode) {
    game_server_phase_00544e60();
    server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xB9) = mode;
    visit_server_state_contexts_00544de0(reset_server_context_time_00544cf0);
}

// NR2003.exe 00509A00, 19 bytes.
std::int32_t __cdecl server_session_laps_00509a00() {
    game_server_phase_00544e60();
    const auto index = *reinterpret_cast<volatile std::uint32_t*>(game_server_session_index_00bebde9);
    return *reinterpret_cast<volatile std::int16_t*>(reinterpret_cast<std::uintptr_t>(game_server_session_00bebd38)
        + 0x6Du + index * 8u);
}

// NR2003.exe 00509A50, 12 bytes; 00509A60, 11 bytes.
void __cdecl increment_server_ticks_00509a50() {
    game_server_phase_00544e60();
    auto& ticks = server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xBD);
    ticks = ticks + 1u;
}
std::uint32_t __cdecl server_ticks_00509a60() {
    game_server_phase_00544e60();
    return server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xBD);
}
}
