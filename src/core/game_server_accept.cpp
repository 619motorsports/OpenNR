#include "game_server.h"
#include "../physics/model_wear.h"

namespace nr2003::core {

// NR2003.exe 00509AB0, 64 bytes; 00509B00, 48 bytes.
bool __cdecl game_server_accepts_model_00509ab0() {
    switch (static_cast<std::uint32_t>(game_server_phase_00544e60())) {
    case 0: case 1: return true;
    case 2:
        if (game_server_phase_count_00544e90() < 1) return true;
        if (game_server_phase_count_00544e90() <= 1) {
            auto* model = static_cast<ServerModelStatus*>(nr::physics::model_interface_00538ab0());
            return model->flag_00539850() == 0;
        }
    }
    return false;
}

bool __cdecl game_server_accepts_context_00509b00() {
    switch (static_cast<std::uint32_t>(game_server_phase_00544e60())) {
    case 0: case 1: return true;
    case 2:
        if (game_server_phase_count_00544e90() < 1) return true;
        return game_server_phase_count_00544e90() <= 1;
    }
    return false;
}

// NR2003.exe 00539850, seven bytes. This type claims no object extent.
std::uint8_t __thiscall ServerModelStatus::flag_00539850() {
    return *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x127Cu);
}

}
