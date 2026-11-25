#include "recording_playback_reset.h"
#include "socket_service.h"
#include "core/game_server_session_transition.h"
#include "physics/model_initialize.h"
#include "physics/track_coordinates.h"
#include <cstring>

namespace nr2003::network {
void __cdecl reset_recorded_state_005020e0(std::int32_t volatile mode) {
    // 005020E6..00502111 reloads the rounded rate before taking its reciprocal.
    const float rate = static_cast<float>(task_rate_005f7c50());
    std::uint32_t bits;
    std::memcpy(&bits, &rate, sizeof(bits));
    recording_word(recording_rate_00e4d4c4) = bits;
    bits = recording_word(recording_rate_00e4d4c4);
    float stored_rate;
    std::memcpy(&stored_rate, &bits, sizeof(stored_rate));
    const float step = nr::physics::track_one_006e97d8 / stored_rate;
    std::memcpy(&bits, &step, sizeof(bits));
    recording_word(recording_step_00e4d4c0) = bits;
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* auxiliary = recording_auxiliary_00e4d4c8 + index * 0x32cu;
        nr::physics::initialize_model_aux_0059fa90(auxiliary);
        recording_word(auxiliary + 0x270u) = index;
        recording_word(auxiliary + 0x328u) = 5000;
    }
    void* volatile model = nullptr;
    while (next_active_recorded_model_005aa650(const_cast<void**>(&model))) {
        auto* current = static_cast<std::uint8_t*>(model);
        if (recording_word(current + 4u) != 0) unlink_recorded_model_005aa570(current);
    }
    reset_recorded_lists_005aa6b0();
    const auto selected_mode = mode;
    if (selected_mode == 1 || selected_mode == 2) release_recorded_handlers_005ab4b0();
    if (selected_mode == 0 || selected_mode == 1) reset_recorded_handlers_005ab420();
    if (selected_mode == 0 || selected_mode == 2) {
        recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921)) = 0;
        recording_word(recording_configuration_00b8e921 + 1u) = 0x3f800000;
        recording_word(recording_configuration_00b8e921 + 5u) = 0x3f800000;
        recording_word(recording_configuration_00b8e921 + 9u) = 19;
        const auto model_index = core::selected_server_model_0055ab00();
        recording_word(recording_configuration_00b8e921 + 13u) = static_cast<std::uint32_t>(model_index);
        recording_half(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 22u)) = 0;
        recording_word(recording_configuration_00b8e921 + 17u) = 1;
        recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 21u)) = 0;
        recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 24u)) = 0;
        recording_byte(reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921 + 23u)) = 1;
    }
}
}
