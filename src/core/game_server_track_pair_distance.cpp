#include "game_server_track_geometry.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using nr::physics::track_length_00516e1a;
using nr::physics::track_edge_constant_006ecfc8;

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline double call_track_length() {
    using LengthFn = double (__cdecl*)();
    return reinterpret_cast<LengthFn>(&track_length_00516e1a)();
}
}

// NR2003.exe 0052B070, 173 bytes. Both original FLOAT stores precede the raw absolute value.
void __cdecl track_pair_distance_0052b070(void* model, void* other) {
    const double length = call_track_length();
    auto* first = static_cast<std::uint8_t*>(model);
    auto* second = static_cast<std::uint8_t*>(other);

    const auto lap_diff = static_cast<std::int32_t>(
        server_packet_field<std::uint32_t>(second, 0x1A8A) -
        server_packet_field<std::uint32_t>(first, 0x1A8A));
    const float distance = static_cast<float>(
        length * static_cast<double>(lap_diff) +
        server_packet_field<float>(second, 0x186A) -
        server_packet_field<float>(first, 0x186A));
    const float abs_distance = std::fabs(distance);

    double blend;
    if (abs_distance < read_f32(track_edge_constant_006ecfc8)) {
        blend = read_f32(track_zero_006ea454);
    } else if (abs_distance < read_f32(track_pair_blend_upper_006f51a4)) {
        blend = (static_cast<double>(abs_distance) - read_f32(track_edge_constant_006ecfc8)) *
            read_f32(track_pair_blend_scale_006f51a0);
    } else {
        blend = read_f32(track_one_006e97d8);
    }

    const double sum = static_cast<double>(server_packet_field<float>(first, 0x1AC2)) +
        server_packet_field<float>(second, 0x1AC2);
    const double one = read_f32(track_one_006e97d8);
    const double result = (blend + sum * (one - blend) * read_f32(track_half_006ea44c)) * distance;

    // ABI: void-declared helper returns live floating-point value in x87 ST(0).
    __asm fld qword ptr [result]
}
}
