#include "game_server_track_frame.h"
#include "physics/model_drafting.h"

namespace nr2003::core {

// Main 0051F9B0, 64 bytes. Each callback can change the next link and current head.
void __cdecl finish_track_frame_0051f9b0() {
    if (nr::physics::race_mode_005099b0() == 5) return;
    std::uint8_t* model = nullptr;
    for (;;) {
        if (model) {
            const auto link = server_packet_field<std::uintptr_t>(model, 4);
            model = link ? reinterpret_cast<std::uint8_t*>(link - 4u) : nullptr;
            if (model == server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0)) return;
        } else {
            model = server_packet_field<std::uint8_t*>(server_active_model_head_00acca24, 0);
        }
        if (!model) return;
        nr::physics::update_model_drafting_005afd80(model);
    }
}

}
