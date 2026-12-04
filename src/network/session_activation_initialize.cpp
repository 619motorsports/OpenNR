#include "session_activation.h"
#include "socket_service.h"
#include "physics/model_initialize.h"
#include "physics/track_coordinates.h"

namespace nr2003::network {

// NR2003.exe 005AE3C0..005AE3CA.
void __cdecl initialize_scene_free_cell_005ae3c0() {
    *reinterpret_cast<volatile std::uintptr_t*>(scene_free_cell_00e7d0b0) =
        reinterpret_cast<std::uintptr_t>(scene_free_head_00e7b688);
}

template<class T> static volatile T& activation_field(void* base, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(base) + offset);
}

// NR2003.exe 0055AAD0, 23 bytes. The public cdecl copy requires DF clear.
void __cdecl copy_client_config_0055aad0(const void* input) {
    auto* source = static_cast<const std::uint8_t*>(input);
    for (std::uint32_t offset = 0; offset != 0xE4; offset += 4) {
        activation_field<std::uint32_t>(client_config_00c06840, offset) =
            *reinterpret_cast<const volatile std::uint32_t*>(source + offset);
    }
    activation_field<std::uint16_t>(client_config_00c06840, 0xE4) =
        *reinterpret_cast<const volatile std::uint16_t*>(source + 0xE4);
}

// NR2003.exe 00574000, 29 bytes.
void __cdecl reset_client_view_00574000() {
    for (std::uint32_t offset = 0; offset != 0x26A0; offset += 4) {
        activation_field<std::uint32_t>(client_model_records_00c72730, offset) = 0;
    }
    activation_field<std::uint8_t>(client_view_first_flag_00c74dd0, 0) = 1;
    activation_field<std::uint8_t>(client_view_second_flag_00c74e00, 0) = 1;
}

// NR2003.exe 005AA340, 31 bytes.
void __cdecl initialize_remote_client_models_005aa340() {
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* record = client_remote_model_view_00e0c7d2 + index * 0x15B8;
        activation_field<std::uint8_t>(record, 0) = 0;
        activation_field<std::uint32_t>(record, 0x14) = 0;
        activation_field<std::uint32_t>(record, 0x18) = index;
    }
}

// NR2003.exe 0055AC30, 17 bytes.
void __cdecl reset_client_transitions_0055ac30() {
    for (std::uint32_t offset = 0; offset != 0x1B4; offset += 4) {
        activation_field<std::uint32_t>(client_transition_view_00c06d3e, offset) = 0;
    }
}

// NR2003.exe 00563100, 188 bytes.
void __cdecl initialize_client_models_00563100() {
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* record = client_model_view_00c125ca + index * 0x15B8;
        activation_field<std::uint8_t>(record, 0) = 0;
        activation_field<std::uint32_t>(record, 0x14) = 0;
        activation_field<std::uint32_t>(record, 0x18) = index;
        for (std::uint32_t word = 0; word != 4; ++word) {
            activation_field<std::uint32_t>(record, 0xC71 + word * 4) = 0;
        }
        for (std::uint32_t word = 0; word != 4; ++word) {
            activation_field<std::uint32_t>(record, 0xC61 + word * 4) = 0;
        }
        for (std::uint32_t word = 0; word != 4; ++word) {
            activation_field<std::uint32_t>(record, 0xC81 + word * 4) = 0x3F800000;
            activation_field<std::uint32_t>(record, 0xC91 + word * 4) = 0;
        }
    }
    reset_client_model_clock();
}

// 00563165 / 0055D06F. Store the rate before dividing.
void reset_client_model_clock() {
    const auto rate = task_rate_005f7c50();
    using nr::physics::track_one_006e97d8;
    auto& storedRate = static_cast<volatile float&>(client_task_rate_00c087a4);
    storedRate = static_cast<float>(rate);
    static_cast<volatile float&>(client_task_step_00c087a0) = track_one_006e97d8 / storedRate;
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* record = client_auxiliary_view_00c087a8 + index * 0x32C;
        nr::physics::initialize_model_aux_0059fa90(record);
        activation_field<std::uint32_t>(record, 0x270) = index;
        activation_field<std::uint32_t>(record, 0x328) = 5000;
    }
}

}
