#include "game_server.h"
#include "../network/socket_startup.h"

namespace nr2003::core {

// NR2003.exe 00544E90, six bytes.
std::int32_t __cdecl game_server_phase_count_00544e90() {
    return *reinterpret_cast<volatile std::int32_t*>(game_server_phase_count_00bebd34);
}

// NR2003.exe 00544C20, 37 bytes. The state field precedes the existing record view by four bytes.
void __cdecl set_game_server_record_state_00544c20(std::uint8_t* context, std::uint32_t state) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto output = reinterpret_cast<std::uintptr_t>(game_server_record_state_00be11a3) + index * 1004u;
    *reinterpret_cast<volatile std::uint32_t*>(output) = state;
}

// NR2003.exe 00625F00, 38 bytes. Keep the sequence read, wrapped increment, and both stores ordered.
void __cdecl mark_game_server_view_00625f00(std::int32_t index) {
    const auto next = *reinterpret_cast<volatile std::uint32_t*>(game_server_view_sequence_00f99a6c) + 1u;
    *reinterpret_cast<volatile std::uint32_t*>(game_server_view_sequence_00f99a6c) = next;
    const auto output = reinterpret_cast<std::uintptr_t>(game_server_view_records_00f78b84)
        + static_cast<std::uint32_t>(index) * 796u;
    *reinterpret_cast<volatile std::uint32_t*>(output) = next;
}

}
