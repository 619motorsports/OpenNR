#include "game_server_model_prepare.h"
#include "../physics/track_coordinates.h"

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;

// NR2003.exe 004F6E00, 14 bytes.
void __thiscall ModelPreparationWeights::bind_004f6e00(void* owner) {
    server_packet_field<std::uint32_t>(reinterpret_cast<std::uint8_t*>(this), 0) = reinterpret_cast<std::uintptr_t>(owner);
    finalize_004f6e90();
}

// NR2003.exe 004F71B0, 76 bytes.
void __thiscall ModelPreparationWeights::set_blend_004f71b0(float value) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    server_packet_field<float>(model, 0x198) = value;
    if (value < track_zero_006ea454) {
        server_packet_field<std::uint32_t>(model, 0x198) = 0;
    }
    if (server_packet_field<float>(model, 0x198) > track_one_006e97d8) {
        server_packet_field<std::uint32_t>(model, 0x198) = 0x3F800000u;
    }
    finalize_004f6e90();
}

// NR2003.exe 004F7650, 43 bytes.
void __thiscall ModelPreparationWeights::sample_secondary_004f7650() {
    for (std::int32_t row = 11; row >= 9; --row) {
        (void)sample_004f6e10(model_sample_indices_00748524[row], 1);
    }
    finalize_004f6e90();
}
}
