#include "game_server_model_prepare.h"
#include "random.h"
#include "../network/discovery_configuration.h"
#include "../physics/track_edges.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_edge_constant_006f3e2c;
using network::discovery_minimum_interval_006e9804;

// Main 004F7396 multiplies by the FLOAT at 006F3E28.
static const float model_weight_speed_scale_006f3e28 = 3.6f;

namespace {
double call_random_normal() {
    return reinterpret_cast<double (__cdecl*)(std::uint32_t)>(random_normal_005f56e0)(0);
}
double call_random_uniform() {
    return reinterpret_cast<double (__cdecl*)(std::uint32_t)>(random_uniform_005f56b0)(0);
}
} // namespace

// NR2003.exe 004F7200, 676 bytes.
void __thiscall ModelPreparationWeights::update_004f7200() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    const auto rate = network::task_rate_005f7c50();
    const float step = static_cast<float>(static_cast<double>(track_one_006e97d8) / static_cast<double>(rate));
    const float edge_const = *reinterpret_cast<const float*>(track_edge_constant_006f3e2c);

    auto& timer0 = server_packet_field<float>(model, 0x158);
    timer0 = timer0 - step;
    if (timer0 <= track_zero_006ea454) {
        server_packet_field<float>(model, 0x150) =
            static_cast<float>(call_random_normal() * server_packet_field<float>(model, 0x148)
                               + server_packet_field<float>(model, 0x14c));
        timer0 = static_cast<float>(call_random_uniform() * discovery_minimum_interval_006e9804 + track_one_006e97d8);
    }
    auto& state0 = server_packet_field<float>(model, 0x154);
    state0 = static_cast<float>((server_packet_field<float>(model, 0x150) - state0) * step * edge_const + state0);
    server_packet_field<float>(model, 0x13c) = state0 * server_packet_field<float>(model, 0x19c);

    auto& timer1 = server_packet_field<float>(model, 0x15c);
    timer1 = timer1 - step;
    if (timer1 <= track_zero_006ea454) {
        server_packet_field<float>(model, 0x178) =
            static_cast<float>(call_random_normal() * server_packet_field<float>(model, 0x16c));
        timer1 = static_cast<float>(call_random_uniform() * discovery_minimum_interval_006e9804 + track_one_006e97d8);
    }
    auto& state1 = server_packet_field<float>(model, 0x188);
    state1 = static_cast<float>((server_packet_field<float>(model, 0x178) - state1) * step * edge_const + state1);

    auto& timer2 = server_packet_field<float>(model, 0x160);
    timer2 = timer2 - step;
    if (timer2 <= track_zero_006ea454) {
        server_packet_field<float>(model, 0x17c) =
            static_cast<float>(call_random_normal() * server_packet_field<float>(model, 0x170));
        timer2 = static_cast<float>(call_random_uniform() * discovery_minimum_interval_006e9804 + track_one_006e97d8);
    }
    auto& state2 = server_packet_field<float>(model, 0x18c);
    state2 = static_cast<float>((server_packet_field<float>(model, 0x17c) - state2) * step * edge_const + state2);

    auto* const owner = server_packet_field<std::uint8_t*>(model, 0);
    float speed = std::fabs(server_packet_field<float>(owner, 0x1872)) * model_weight_speed_scale_006f3e28;
    if (speed > track_one_006e97d8) {
        speed = track_one_006e97d8;
    }

    auto& timer3 = server_packet_field<float>(model, 0x164);
    timer3 = timer3 - step;
    if (timer3 <= track_zero_006ea454) {
        server_packet_field<float>(model, 0x180) =
            static_cast<float>(std::fabs(call_random_normal()) * server_packet_field<float>(model, 0x174));
        timer3 = static_cast<float>(call_random_uniform() * discovery_minimum_interval_006e9804 + track_one_006e97d8);
    }
    auto& state3 = server_packet_field<float>(model, 0x190);
    state3 = static_cast<float>((speed * server_packet_field<float>(model, 0x180) - state3) * step * edge_const + state3);

    auto& timer4 = server_packet_field<float>(model, 0x168);
    timer4 = timer4 - step;
    if (timer4 <= track_zero_006ea454) {
        server_packet_field<float>(model, 0x184) =
            static_cast<float>(std::fabs(call_random_normal()) * server_packet_field<float>(model, 0x174));
        timer4 = static_cast<float>(call_random_uniform() * discovery_minimum_interval_006e9804 + track_one_006e97d8);
    }
    auto& state4 = server_packet_field<float>(model, 0x194);
    state4 = static_cast<float>((speed * server_packet_field<float>(model, 0x184) - state4) * step * edge_const + state4);
}
}
