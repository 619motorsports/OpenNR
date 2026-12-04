#include "game_server_track_controller.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using network::preparation_literal_006f0e78;

// Main 0051A870, 336 bytes.
void TrackFrameController::query_0051a870(void* output, std::uint32_t blend_bits, std::uint32_t input_bits) {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    float blend = 0.0f;
    float input = 0.0f;
    std::memcpy(&blend, &blend_bits, sizeof(blend));
    std::memcpy(&input, &input_bits, sizeof(input));

    const float clamped_input = (input < track_zero_006ea454) ? 0.0f : input;
    server_packet_field<float>(self, 0x484) = clamped_input;
    const float weight = (server_packet_field<float>(self, 0x550) > track_zero_006ea454) ? track_zero_006ea454 : blend;
    server_packet_field<float>(self, 0x488) = weight;

    using InterpolateFn = double (__cdecl*)(void*, float);
    auto* const interpolate = reinterpret_cast<InterpolateFn>(&interpolate_track_controller_005677d1);

    const float scale_554 = server_packet_field<float>(self, 0x554);
    const float first_curve = static_cast<float>(interpolate(self + 0x10, clamped_input) * static_cast<double>(scale_554));
    server_packet_field<float>(self, 0x48C) = first_curve;

    const float prep_limit = *reinterpret_cast<const float*>(preparation_literal_006f0e78);
    const float query_scale = *reinterpret_cast<const float*>(controller_query_scale_006f4738);
    const float denom = (input < prep_limit) ? prep_limit : input;
    const double penalty = (static_cast<double>(prep_limit) / static_cast<double>(denom)) *
                           static_cast<double>(scale_554) * static_cast<double>(query_scale);

    const double adjusted = static_cast<double>(first_curve) - penalty;
    float clamped_adjusted = static_cast<float>(adjusted);
    if (adjusted < static_cast<double>(track_zero_006ea454))
        clamped_adjusted = 0.0f;
    server_packet_field<float>(self, 0x48C) =
        static_cast<float>(static_cast<double>(clamped_adjusted) * static_cast<double>(weight) + penalty);

    const double second_curve = interpolate(self + 0x224, server_packet_field<float>(self, 0x484));
    float second_value = static_cast<float>(second_curve);
    const float bias_560 = server_packet_field<float>(self, 0x560);
    if (bias_560 > track_zero_006ea454)
        second_value = static_cast<float>(second_curve + static_cast<double>(bias_560));
    if (input < track_zero_006ea454)
        second_value = -second_value;
    server_packet_field<float>(self, 0x490) = second_value;

    *static_cast<float*>(output) = server_packet_field<float>(self, 0x48C) - second_value;
}
}
