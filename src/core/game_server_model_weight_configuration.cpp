#include "game_server_model_prepare.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;

// NR2003.exe 004FEBE0, 32 bytes.
float __thiscall ModelWeightConfiguration::mean_004febe0(std::int32_t index) {
    if (index < 0 || index >= 15) {
        return track_one_006e97d8;
    }
    float value = 0.0f;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x11d + index * 4, sizeof(value));
    return value;
}

// NR2003.exe 004FEC30, 32 bytes. The native field is unaligned.
float __thiscall ModelWeightConfiguration::spread_004fec30(std::int32_t index) {
    if (index < 0 || index >= 15) {
        return track_zero_006ea454;
    }
    float value = 0.0f;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 0x159 + index * 4, sizeof(value));
    return value;
}

// NR2003.exe 004F7820, 500 bytes.
void __thiscall ModelPreparationWeights::configure_004f7820(void* source) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* configuration = static_cast<ModelWeightConfiguration*>(source);
    for (std::int32_t index = 0; index < 15; ++index) {
        auto* output = model + 0x30 + index * 12;
        const float mean = configuration->mean_004febe0(index);
        server_packet_field<float>(output, 0) = mean;
        server_packet_field<float>(output, 8) = mean;
        server_packet_field<float>(output, 4) = configuration->spread_004fec30(index);
    }
    finalize_004f6e90();
}

// NR2003.exe 004F7A20, 43 bytes.
void __thiscall ModelPreparationWeights::set_component_004f7a20(std::uint32_t index, std::uint32_t mean, std::uint32_t spread) {
    auto* output = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this) + index * 12u);
    float mean_value = 0.0f;
    std::memcpy(&mean_value, &mean, sizeof(mean_value));
    server_packet_field<float>(output, 0x30) = mean_value;
    server_packet_field<std::uint32_t>(output, 0x38) = mean;
    server_packet_field<std::uint32_t>(output, 0x34) = spread;
    finalize_004f6e90();
}
}
