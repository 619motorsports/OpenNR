#include "game_server_track_geometry.h"
#include <cstring>

namespace nr2003::core {
using nr::physics::track_length_00516e1a;

namespace {
inline float read_f32(const void* ptr) {
    float value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

inline float read_f32(float value) { return value; }

inline float read_f32(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline double call_track_length() {
    using LengthFn = double (__cdecl*)();
    return reinterpret_cast<LengthFn>(&track_length_00516e1a)();
}
}

// NR2003.exe 00401B10, 120 bytes. The two trailing caller words remain unused.
void __cdecl track_pair_braking_00401b10(void* model, void*, std::uint32_t) {
    double result;
    if (track_session_rules_00415210()->mode_00417fc0() == 1) {
        auto* selected = *reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::selected_model_00760b38);
        auto* fields = static_cast<std::uint8_t*>(model);
        const auto first = server_packet_field<std::int32_t>(selected, 0x1B02);
        const auto second = server_packet_field<std::int32_t>(fields, 0x1B02);
        if (first < second) {
            const auto turns = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(second) - static_cast<std::uint32_t>(first));
            const float braking = static_cast<float>(
                static_cast<double>(read_f32(track_pair_braking_base_006e9820)) -
                (static_cast<double>(turns) * read_f32(track_pair_braking_scale_006e9828) *
                    read_f32(input_span_threshold_006e9824)));
            const float numerator = static_cast<float>(
                static_cast<double>(server_packet_field<float>(fields, 0x186A)) *
                read_f32(track_lower_limit_006e981c));
            const double length = call_track_length();
            result = (static_cast<double>(braking) - (static_cast<double>(numerator) / length)) *
                read_f32(model_prepare_numerator_006e9818);
            // ABI: void-declared helper returns live floating-point value in x87 ST(0).
            __asm fld qword ptr [result]
            return;
        }
    }
    result = read_f32(track_pair_small_006e9814);
    // ABI: void-declared helper returns live floating-point value in x87 ST(0).
    __asm fld qword ptr [result]
}
}
