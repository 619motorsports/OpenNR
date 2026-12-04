#include "game_server.h"
#include "../network/communication.h"
#include "../network/session_contexts.h"
#include "../network/session_queues.h"

namespace nr2003::core {

// NR2003.exe 00547270, 221 bytes. Each native float store rounds before the next call.
void __cdecl update_game_server_socket_00547270(std::uint8_t* context) {
    const auto index = network::context_index_005c2e10(context);
    const auto record = reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)
        + static_cast<std::uint32_t>(index) * 1004u;
    auto* socket = *reinterpret_cast<network::SocketObject* volatile*>(record + 0xC8u);
    if (network::context_state_005c2d40(context) == 0 &&
        (game_server_accepts_model_00509ab0() || game_server_accepts_context_00509b00())) {
        volatile float second = network::context_start_second_005c34e0(socket, socket);
        volatile float first = network::context_start_first_005c34d0(socket, second);
        network::start_alternative_session_005c29e0(context, first, second, socket);
        set_game_server_record_state_00544c20(context, 0);
        *reinterpret_cast<volatile std::uint32_t*>(record + 0xD0u) = 0xFFFFFFFFu;
        *reinterpret_cast<volatile std::uint8_t*>(record + 0xD4u) = network::context_mode_005c2d20(context) == 1;
        if (game_server_view_active_0061f420() && *reinterpret_cast<volatile std::uint8_t*>(record + 0xD4u) == 0) {
            mark_game_server_view_00625f00(index);
        }
        return;
    }
    if (network::context_state_005c2d40(context) == 1 &&
        !game_server_accepts_model_00509ab0() && !game_server_accepts_context_00509b00()) {
        network::close_alternative_context_005c2a20(context);
        set_game_server_record_state_00544c20(context, 1);
    }
}

}
