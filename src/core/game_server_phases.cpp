#include "game_server_phases.h"
#include "../network/session_contexts.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"

namespace nr2003::core {

// NR2003.exe 00545760, 217 bytes. Keep all model-provider calls and the iterator's final pointer.
void __cdecl game_server_phase_one_00545760() {
    visit_server_state_contexts_00544de0(visit_server_phase_one_00545710);
    for (std::uint32_t model = 0; model < 48; ++model) {
        if (*reinterpret_cast<volatile std::uint8_t*>(nr::physics::get_model_record_004f5970(model) + 0x59A) != 0) continue;
        if (*reinterpret_cast<volatile std::uint8_t*>(nr::physics::get_model_record_004f5970(model) + 0x1182) == 0) continue;
        std::uint8_t* context = nullptr;
        while (network::next_state_context_005c2db0(&context)) {
            if (network::context_state_005c2d40(context) != 2) continue;
            const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
            const auto address = reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)
                + index * 1004u + 0x14u + (model >> 5) * 4u;
            if ((*reinterpret_cast<volatile std::uint32_t*>(address) & (1u << (model & 31u))) == 0) break;
        }
        if (context == nullptr)
            *reinterpret_cast<volatile std::uint8_t*>(nr::physics::get_model_record_004f5970(model) + 0x1182) = 0;
    }
    update_server_phase_service_005a85c0();
}

// NR2003.exe 00546200, 161 bytes. Both phase/counter gates occur after their original callbacks.
void __cdecl game_server_phase_two_00546200() {
    prepare_server_phase_messages_005463b0();
    visit_server_state_contexts_00544de0(visit_server_phase_two_00545cd0);
    if (game_server_phase_00544e60() == 2 && game_server_phase_count_00544e90() >= 1)
        update_server_race_phase_00509a70();
    if (game_server_phase_00544e60() == 2) {
        if (game_server_phase_count_00544e90() >= 1) {
            auto* race = static_cast<std::uint8_t*>(nr::physics::race_interface_00538ae0());
            if (*reinterpret_cast<volatile std::uint8_t*>(race + 0x24) != 0) {
                const auto last = game_server_session_count_005099d0() - 1u;
                if (game_server_session_index_00509990() != last && !server_race_phase_complete_00546170()) {
                    advance_server_session_00509890();
                    select_server_session_00509630(game_server_session_index_00509990() + 1u);
                } else {
                    close_game_server_models_004f9cd0();
                }
                update_server_phase_service_005a85c0();
                return;
            }
            update_server_phase_two_005462b0();
        }
        visit_server_state_contexts_00544de0(visit_server_phase_two_tail_00545e60);
    }
    update_server_phase_service_005a85c0();
}

// NR2003.exe 00546720, 41 bytes.
void __cdecl game_server_phase_three_00546720() {
    visit_server_state_contexts_00544de0(visit_server_phase_three_00546650);
    if (game_server_phase_00544e60() == 3)
        visit_server_state_contexts_00544de0(visit_server_phase_three_tail_00546690);
    update_server_phase_service_005a85c0();
}

}
