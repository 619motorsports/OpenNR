#include "game_server_track_reactions.h"
#include <cmath>
#include <cstring>

namespace nr2003::core {
using nr::physics::coefficient_records_0074aa70;

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline std::uint32_t f32_to_u32(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline double call_position_wrap(float position) {
    using WrapFn = double (__cdecl*)(std::uint32_t);
    return reinterpret_cast<WrapFn>(&track_position_wrap_0051700a)(f32_to_u32(position));
}
}

// NR2003.exe 0052BF80 and 0052C010, 138 bytes each. FISTP retains the current rounding mode.
void __thiscall SessionTrackModel::refresh_primary_0052bf80(void* input_owner) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* parent = static_cast<std::uint8_t*>(input_owner);
    auto* receiver = server_packet_field<std::uint8_t*>(parent, 0x13B3);
    using Query = std::uint32_t (__thiscall*)(void*, void*);
    auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
    server_packet_field<std::uint32_t>(model, 0x1BCE) = server_packet_field<Query>(table, 0x4C)(receiver, parent);

    const auto* const coeff_bytes = reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70);
    const float lookahead_long = static_cast<float>(
        static_cast<double>(read_f32(coeff_bytes + ai_offset_long_lookahead_offset)) *
            server_packet_field<float>(model, 0x1872) +
        server_packet_field<float>(model, 0x186A));
    const double wrapped = call_position_wrap(lookahead_long);
    const float sample = static_cast<float>(static_cast<double>(read_f32(track_cache_wrap_00bd79d0)) * wrapped);
    const std::int32_t position = static_cast<std::int32_t>(std::lrint(sample));

    const float lookahead_lat = static_cast<float>(
        static_cast<double>(read_f32(coeff_bytes + ai_offset_lat_lookahead_offset)) *
            server_packet_field<float>(model, 0x188A) +
        server_packet_field<float>(model, 0x1886));

    auto* target = server_packet_field<std::uint8_t*>(model, 0x1BCE);
    auto* target_vtable = server_packet_field<std::uint8_t*>(target, 0);
    using RefreshFn = void (__thiscall*)(void*, void*, void*, void*, std::int32_t, float);
    server_packet_field<RefreshFn>(target_vtable, 0x10)(
        target, parent, model + 0x1BD2, model + 0x1BD6, position, lookahead_lat);
}

void __thiscall SessionTrackModel::refresh_secondary_0052c010(void* input_owner) {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto* parent = static_cast<std::uint8_t*>(input_owner);
    auto* receiver = server_packet_field<std::uint8_t*>(parent, 0x13B3);
    using Query = std::uint32_t (__thiscall*)(void*, void*);
    auto* table = server_packet_field<std::uint8_t*>(receiver, 0);
    server_packet_field<std::uint32_t>(model, 0x1BDA) = server_packet_field<Query>(table, 0x4C)(receiver, parent);

    const auto* const coeff_bytes = reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70);
    const float lookahead_long = static_cast<float>(
        static_cast<double>(read_f32(coeff_bytes + ai_offset_long_lookahead_offset)) *
            server_packet_field<float>(model, 0x1872) +
        server_packet_field<float>(model, 0x186A));
    const double wrapped = call_position_wrap(lookahead_long);
    const float sample = static_cast<float>(static_cast<double>(read_f32(track_cache_wrap_00bd79d0)) * wrapped);
    const std::int32_t position = static_cast<std::int32_t>(std::lrint(sample));

    const float lookahead_lat = static_cast<float>(
        static_cast<double>(read_f32(coeff_bytes + ai_offset_lat_lookahead_offset)) *
            server_packet_field<float>(model, 0x188A) +
        server_packet_field<float>(model, 0x1886));

    auto* target = server_packet_field<std::uint8_t*>(model, 0x1BDA);
    auto* target_vtable = server_packet_field<std::uint8_t*>(target, 0);
    using RefreshFn = void (__thiscall*)(void*, void*, void*, void*, std::int32_t, float);
    server_packet_field<RefreshFn>(target_vtable, 0x0C)(
        target, parent, model + 0x1BDE, model + 0x1BE2, position, lookahead_lat);
}
}
