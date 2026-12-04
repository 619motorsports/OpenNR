#include "game_server_track_response.h"
#include "task_clock_math.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::track_half_006ea44c;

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
}

// NR2003.exe 005337E0, 46 bytes.
std::int32_t __cdecl track_response_index_005337e0(std::uint32_t value) {
    const double scaled =
        static_cast<double>(read_f32(track_response_index_scale_006f5258)) * u32_to_f32(value) +
        read_f32(track_half_006ea44c);
    auto result = static_cast<std::int32_t>(scaled);
    const auto lower = *reinterpret_cast<volatile std::int32_t*>(track_response_lower_00bdaf64);
    if (result < lower) result = lower;
    const auto upper = *reinterpret_cast<volatile std::int32_t*>(track_response_upper_00bdb214);
    if (result > upper) result = upper;
    return result;
}

// NR2003.exe 00533810, 11 bytes. The numerical result remains in ST0.
void __cdecl track_response_position_00533810(std::int32_t index) {
    const double result = static_cast<double>(index) / read_f32(track_response_index_scale_006f5258);
    // ABI: void-declared helper returns live floating-point value in x87 ST(0).
    __asm fld qword ptr [result]
}

// NR2003.exe 00535410, 33 bytes. Only AL has a defined result on every path.
std::uint8_t __cdecl track_model_alternate_00535410(void* model) {
    auto* state = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(model), 0x5AE);
    if (!state) return 0;
    const auto kind = server_packet_field<std::uint32_t>(state, 0x50);
    return kind == 2 || kind == 4;
}
}
