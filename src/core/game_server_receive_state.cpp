#include "game_server_receive.h"
#include "game_main.h"
#include "../physics/model_wear.h"
#include "../network/communication.h"

namespace nr2003::core {
// NR2003.exe 00546500, 34 bytes.
void __cdecl set_server_pending_packet_00546500(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    server_record_field<std::uint8_t>(index, 4) = 1;
}

// NR2003.exe 00546170, 138 bytes.
bool __cdecl server_race_phase_complete_00546170() {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) == 0) return false;
    if (nr::physics::race_mode_005099b0() != 5 && nr::physics::race_mode_005099b0() != 6) return false;
    const auto session = game_server_session_index_00509990();
    auto* status = static_cast<ServerModelStatus*>(nr::physics::model_interface_00538ab0());
    if (status->session_flag_00539840(static_cast<std::int32_t>(session)) == 0) return false;
    std::uint8_t* context = nullptr;
    while (network::next_state_context_005c2db0(&context)) {
        if (network::context_mode_005c2d20(context) != 1 && network::context_state_005c2d40(context) == 2)
            return false;
    }
    return true;
}
}
