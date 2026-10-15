#include "game_server_phases.h"
#include "../network/session_contexts.h"
#include <intrin.h>

namespace nr2003::core {

// NR2003.exe 00544D80, 86 bytes. Reload the model after the real close-reason provider.
void __cdecl disconnect_game_server_model_00544d80(std::uint8_t* context) {
    network::close_alternative_context_005c2a20(context);
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto address = reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) + index * 1004u;
    auto* model = reinterpret_cast<volatile std::uintptr_t*>(address);
    if (*model != 0) {
        const auto reason = network::context_close_reason_005c3150(context);
        release_server_model_004f8c80(*model, reason);
        *model = 0;
    }
}

// NR2003.exe 00544D20, 33 bytes.
std::int32_t __cdecl game_server_record_state_00544d20(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto address = reinterpret_cast<std::uintptr_t>(game_server_record_state_00be11a3) + index * 1004u;
    return *reinterpret_cast<volatile std::int32_t*>(address);
}

// NR2003.exe 00509990, eleven bytes; 005099D0, six bytes. Keep the discarded phase query.
std::uint32_t __cdecl game_server_session_index_00509990() {
    game_server_phase_00544e60();
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_session_index_00bebde9);
}
std::uint32_t __cdecl game_server_session_count_005099d0() {
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_session_count_00bebd9f);
}

// NR2003.exe 0056E680, 37 bytes. The native initializer leaves all other session bytes untouched.
void __cdecl initialize_game_server_session_0056e680(void* session) {
    if (session == nullptr) return;
    const auto base = reinterpret_cast<std::uintptr_t>(session);
    *reinterpret_cast<volatile std::uint8_t*>(base) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(base + 0x20) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x40) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x67) = 0;
    __stosd(reinterpret_cast<unsigned long*>(base + 0x44), 0, 8);
    *reinterpret_cast<volatile std::uint16_t*>(base + 0x64) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(base + 0x66) = 0;
}

}
