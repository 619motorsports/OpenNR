#include "game_server_track_model_update.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::track_zero_006ea454;

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline float u32_to_f32(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline double call_forward_wrap(std::uint32_t first_pos, std::uint32_t second_pos) {
    using WrapFn = double (__cdecl*)(std::uint32_t, std::uint32_t);
    return reinterpret_cast<WrapFn>(&track_pair_forward_wrap_00516daa)(first_pos, second_pos);
}
}

// NR2003.exe 0052A360, 54 bytes.
std::uint32_t __cdecl track_pair_far_0052a360(void* first, void* second) {
    auto* first_bytes = static_cast<std::uint8_t*>(first);
    auto* second_bytes = static_cast<std::uint8_t*>(second);
    const double wrapped = call_forward_wrap(
        server_packet_field<std::uint32_t>(second_bytes, 0x186A),
        server_packet_field<std::uint32_t>(first_bytes, 0x186A));
    return wrapped > read_f32(track_neighbor_distance_006f514c);
}

// NR2003.exe 0052A3A0, 97 bytes. The second incoming word becomes the rounded distance threshold.
std::uint32_t __cdecl track_pair_speed_far_0052a3a0(void* first, void* second) {
    auto* first_bytes = static_cast<std::uint8_t*>(first);
    auto* second_bytes = static_cast<std::uint8_t*>(second);

    const double scaled = static_cast<double>(server_packet_field<float>(second_bytes, 0x1862)) *
        read_f32(track_neighbor_speed_scale_006f5150);
    const float threshold = (read_f32(controller_step_constant_006ed000) > scaled)
        ? u32_to_f32(0x42480000u)
        : static_cast<float>(scaled);

    const double wrapped = call_forward_wrap(
        server_packet_field<std::uint32_t>(second_bytes, 0x186A),
        server_packet_field<std::uint32_t>(first_bytes, 0x186A));
    return wrapped > threshold;
}

// NR2003.exe 0052BEE0, 155 bytes. Only AL has a defined result on every native path.
std::uint8_t __thiscall SessionTrackModel::accept_neighbor_0052bee0(void* other) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* fields = static_cast<std::uint8_t*>(other);
    auto* state = server_packet_field<std::uint8_t*>(fields, 0x5AE);
    if (!state) return 0;
    const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
    if ((server_packet_field<std::uint32_t>(model, 0x16BA) & (1u << (kind & 31u))) == 0) return 0;
    if (kind == 1) return 1;

    const float zero = read_f32(track_zero_006ea454);
    const float model_lat = server_packet_field<float>(model, 0x1886);
    const float other_lat = server_packet_field<float>(fields, 0x1886);
    if (model_lat >= zero && other_lat >= zero) return 1;
    if (!(model_lat <= zero)) return 0;
    return other_lat <= zero;
}

// NR2003.exe 0052ABC0, 139 bytes. The virtual query precedes late state reads and raw absolute value.
std::uint8_t __cdecl track_pair_notify_0052abc0(void* input_first, void* input_second) {
    auto* first = static_cast<std::uint8_t*>(input_first);
    auto* second = static_cast<std::uint8_t*>(input_second);
    if (server_packet_field<std::uint8_t>(first, 0x59B) == 0) return 0;
    if (server_packet_field<std::uint8_t>(second, 0x59B) != 0) {
        auto* receiver = server_packet_field<std::uint8_t*>(second, 0x13A7);
        using Query = std::uint8_t (__thiscall*)(void*, void*);
        auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
        if (server_packet_field<Query>(table, 0x2C)(receiver, second)) return 1;
    }
    auto* second_state = server_packet_field<std::uint8_t*>(second, 0x5AE);
    auto* first_state = server_packet_field<std::uint8_t*>(first, 0x5AE);
    const auto second_kind = server_packet_field<std::uint32_t>(second_state, 0x50);
    const auto first_kind = server_packet_field<std::uint32_t>(first_state, 0x50);
    if (second_kind != first_kind) return 0;

    const float abs_lat = std::fabs(server_packet_field<float>(second, 0x18A6));
    if (abs_lat > read_f32(track_neighbor_lateral_006f5184)) return 1;
    return track_pair_lateral_gate_0052a6e0(first, second) != 0;
}

// NR2003.exe 0052B420, 156 bytes. Walk the live backward links after each callback pair.
void __thiscall SessionTrackModel::notify_neighbors_0052b420() {
    auto* volatile captured = reinterpret_cast<std::uint8_t*>(this);
    if (!track_model_notify_enabled_0052ab90(captured) || nr::physics::race_mode_005099b0() == 5) return;
    auto* link = server_packet_field<std::uint8_t*>(captured, 8);
    auto* current = link ? link - 4 : nullptr;
    while (current != captured) {
        if (track_pair_far_0052a360(captured, current)) return;
        if (reinterpret_cast<SessionTrackModel*>(captured)->accept_neighbor_0052bee0(current) &&
            track_pair_notify_gate_0052a860(current, captured)) {
            using Notify = void (__thiscall*)(void*, void*, void*);
            if (server_packet_field<std::uint8_t>(current, 0x59B) != 0) {
                auto* receiver = server_packet_field<std::uint8_t*>(current, 0x13A7);
                auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                server_packet_field<Notify>(table, 0x18)(receiver, current, captured);
            }
            if (server_packet_field<std::uint8_t>(captured, 0x59B) != 0) {
                auto* receiver = server_packet_field<std::uint8_t*>(captured, 0x13A7);
                auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
                server_packet_field<Notify>(table, 0x24)(receiver, captured, current);
            }
        }
        link = server_packet_field<std::uint8_t*>(current, 8);
        current = link ? link - 4 : nullptr;
    }
}
}
