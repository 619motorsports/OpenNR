#include "game_server_model_receive.h"
#include "game_server_view_transfer.h"
#include "task_feedback.h"
#include "../network/socket_service.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include <cstdint>
#include "game_server_lobby.h"
#include <intrin.h>
#include "game_server_model_release.h"
#include "game_server_session_transition.h"
#include "network/communication.h"
#include "physics/model_wear.h"
#include "game_server_model_updates.h"
#include "game_server_session_step.h"
#include "game_server_track_step.h"
#include "model_frame_lookups.h"
#include "model_row_condition.h"
#include "random.h"
#include "vehicle_state_startup.h"
#include "../graphics/main_model_render_update.h"
#include "../menus/audio_tick.h"
#include "../network/record_controller_finish.h"
#include "../physics/damage_classification.h"
#include "../physics/damage_update.h"
#include "../physics/session_collision_contacts.h"
#include <cstring>
#include "game_server_model_prepare.h"
#include "../physics/coefficient_table.h"
#include "game_server_model_damage_adjust.h"
#include "../physics/track_coordinates.h"
#include "task_clock_math.h"
#include "task_thread.h"

namespace nr2003::core {
// Main .rdata 006F3E7C: 42400000, read by FCOMP at 004FAD1A.
extern const float server_model_prepare_limit_006f3e7c = 48.0f;

// NR2003.exe 004FACC0, 266 bytes.
void __cdecl prepare_session_models_004facc0() {
    auto& delay = *reinterpret_cast<volatile std::uint32_t*>(server_model_prepare_delay_00b6e94c);
    const auto remaining = delay - 1u;
    delay = remaining;
    if (static_cast<std::int32_t>(remaining) >= 0) return;
    auto** cursor = reinterpret_cast<void**>(server_model_prepare_cursor_00b6e948);
    while (nr::physics::next_enabled_model_004f5f70(cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        auto* fields = model + 0x131B;
        const auto now = static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
        const std::int32_t elapsed = now - server_packet_field<std::uint32_t>(fields, 8);
        const float rounded = static_cast<float>(elapsed);
        const auto rate = network::task_rate_005f7c50();
        if (!(static_cast<double>(rounded) / static_cast<double>(rate) > static_cast<double>(server_model_prepare_limit_006f3e7c))) continue;
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        fields = model + 0x131B;
        const auto timestamp = network::interrupt_count_005f7cd0();
        server_packet_field<std::uint32_t>(fields, 8) = timestamp;
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        fields = model + 0x131B;
        server_packet_field<std::uint32_t>(fields, 0) = 0;
        server_packet_field<std::uint32_t>(fields, 4) = 0;
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        auto* context = server_packet_field<std::uint8_t*>(model, 0x138F);
        if (network::valid_context_005c2cf0(context)) {
            model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
            context = server_packet_field<std::uint8_t*>(model, 0x138F);
            const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
            model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
            auto& mask = server_packet_field<std::uint32_t>(model, 0x131Bu + (index >> 5) * 4u);
            mask = mask | (1u << (index & 31u));
        }
        break;
    }
    delay = network::task_rate_005f7c50();
}
}

