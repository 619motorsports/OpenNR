#include "model_drafting.h"

#include <cmath>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/game_server_track_wrap.h"
#include "core/session_model_geometry.h"
#define DRAFTING_NAMESPACE nr2003::server
#define DRAFTING_UPDATE update_model_drafting_005af890
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005afd40
#define DRAFTING_FORWARD_WRAP track_pair_forward_wrap_005168ba
#define DRAFTING_ONE session_one_006e87d8
#define DRAFTING_LOWER session_half_006e944c
#define DRAFTING_DECAY_FLOOR session_percent_006e94a4
#define DRAFTING_MINIMUM_SPEED session_five_006e9514
#else
#include "core/game_server_track_reactions.h"
#include "track_coordinates.h"
#define DRAFTING_NAMESPACE nr::physics
#define DRAFTING_UPDATE update_model_drafting_005afd80
#define DRAFTING_COEFFICIENT model_drafting_coefficient_005b0230
#define DRAFTING_FORWARD_WRAP nr2003::core::track_pair_forward_wrap_00516daa
#define DRAFTING_ONE track_one_006e97d8
#define DRAFTING_LOWER lower
#define DRAFTING_DECAY_FLOOR decay_floor
#define DRAFTING_MINIMUM_SPEED minimum_speed
#endif

namespace DRAFTING_NAMESPACE {
namespace drafting_detail {

volatile std::uint32_t& word(const void* p, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}

void* pointer(std::uint32_t p) {
    return reinterpret_cast<void*>(p);
}

inline float bits_to_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline std::uint32_t float_to_bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

inline float load_float(const void* p, std::uint32_t offset = 0) {
    return bits_to_float(word(p, offset));
}

inline void store_float(void* p, float value, std::uint32_t offset = 0) {
    word(p, offset) = float_to_bits(value);
}

#if !defined(NR2003_SERVER_FOREGROUND)
constexpr std::uint32_t decay_floor = 0x3c23d70au;   // 0.01f
constexpr std::uint32_t minimum_speed = 0x40a00000u; // 5.0f
constexpr std::uint32_t lower = 0x3f000000u;         // 0.5f
#endif
constexpr std::uint32_t front_limit = 0x43840000u;    // 264.0f
constexpr std::uint32_t back_limit = 0x42840000u;     // 66.0f
constexpr std::uint32_t speed_scale = 0x42960000u;    // 75.0f
constexpr std::uint32_t lateral_limit = 0x40e00000u;  // 7.0f
constexpr std::uint32_t minimum_radius = 0x3dcccccdU; // 0.1f
constexpr std::uint32_t front_shape = 0x39d1b717u;    // 0.0004f
constexpr std::uint32_t back_shape = 0x3a83126fu;     // 0.001f
constexpr std::uint32_t decay_scale = 0x3da0ea0fu;    // ~0.07857143f
constexpr std::uint32_t decay_base = 0x3ee66666u;     // 0.45f
constexpr std::uint32_t blend = 0x3e99999au;          // 0.3f
constexpr std::uint32_t upper = 0x3f8ccccdu;          // 1.1f

inline double call_forward_wrap(std::uint32_t first, std::uint32_t second) {
#if defined(NR2003_SERVER_FOREGROUND)
    return static_cast<double>(DRAFTING_FORWARD_WRAP(first, second));
#else
    using ForwardWrapFn = double(__cdecl*)(std::uint32_t, std::uint32_t);
    return reinterpret_cast<ForwardWrapFn>(&DRAFTING_FORWARD_WRAP)(first, second);
#endif
}

inline double call_drafting_coefficient(std::uint32_t distance_bits, std::uint32_t lateral_bits) {
    return DRAFTING_COEFFICIENT(distance_bits, lateral_bits);
}

// Compute forward wrapped distance between track positions and verify it is strictly below limit.
inline bool begin_distance(std::uint32_t first, std::uint32_t second, double limit, double* out_raw_distance) {
    const double wrapped = call_forward_wrap(first, second);
    if (wrapped < limit) {
        *out_raw_distance = wrapped;
        return true;
    }
    return false;
}

// Scale raw longitudinal distance by (75.0 / max(speed * param_0xd4, 5.0)) and check against limit.
inline bool scale_distance(void* state, void* parameters, double raw_distance,
                           std::uint32_t* distance_out, double limit,
                           double min_speed, double speed_scale_val) {
    const double vx = static_cast<double>(load_float(state, 0x0cu));
    const double vy = static_cast<double>(load_float(state, 0x10u));
    const double vz = static_cast<double>(load_float(state, 0x14u));
    const double speed = std::sqrt(vx * vx + vy * vy + vz * vz);

    double effective_speed = speed * static_cast<double>(load_float(parameters, 0xd4u));
    if (effective_speed < min_speed) {
        effective_speed = min_speed;
    }

    const double scaled = raw_distance * (speed_scale_val / effective_speed);
    *distance_out = float_to_bits(static_cast<float>(scaled));

    // Original: fcomp limit; return !greater(status) (true when scaled <= limit or unordered).
    return !(scaled > limit);
}

// |current - state[0x40]| with binary32 subtraction and sign-bit clear.
inline std::uint32_t lateral_distance(double current_val, void* state) {
    const double diff = current_val - static_cast<double>(load_float(state, 0x40u));
    return float_to_bits(static_cast<float>(diff)) & 0x7fffffffu;
}

// Accumulate drafting drag/downforce influence and lateral wake decay for one neighbor.
inline void influence(void* output, void* parameters, std::uint32_t distance_bits,
                      std::uint32_t lateral_bits, std::uint32_t* product,
                      std::uint32_t* decay, bool reverse, double one,
                      double shape, double min_radius_val,
                      double decay_scale_val, double decay_base_val) {
    const std::uint32_t signed_distance_bits =
        reverse ? float_to_bits(-bits_to_float(distance_bits)) : distance_bits;
    const double coeff = call_drafting_coefficient(signed_distance_bits, lateral_bits);

    const double decay_val = static_cast<double>(bits_to_float(*decay));
    const double weighted = coeff * static_cast<double>(load_float(parameters, 0xd0u)) * decay_val;

    const double updated_product = (one + weighted) * static_cast<double>(bits_to_float(*product));
    *product = float_to_bits(static_cast<float>(updated_product));

    const double dist = static_cast<double>(bits_to_float(distance_bits));
    const double lat = static_cast<double>(bits_to_float(lateral_bits));
    const double dist_sq = dist * dist;
    const double radius = std::sqrt(dist_sq + lat * lat);

    if (radius > min_radius_val) {
        const double denom = (dist_sq * shape + one) * radius;
        const double factor = (weighted * dist) / denom + one;
        const double updated_output = factor * static_cast<double>(load_float(output));
        store_float(output, static_cast<float>(updated_output));
    }

    const double next_decay = (lat * decay_scale_val + decay_base_val) * decay_val;
    *decay = float_to_bits(static_cast<float>(next_decay));
}

// Combine front and back drafting multipliers: min(f,b) * (1 - 0.3 * (1 - max(f,b))), clamped to [0.5, 1.1].
void combine(void* output, const std::uint32_t* front, const std::uint32_t* back) {
    const double f = static_cast<double>(bits_to_float(*front));
    const double b = static_cast<double>(bits_to_float(*back));
    const double min_val = (f < b) ? f : b;
    const double max_val = (f > b) ? f : b;

    const double one = static_cast<double>(load_float(&DRAFTING_ONE));
    const double blend_val = static_cast<double>(bits_to_float(blend));
    double combined = (one - (one - max_val) * blend_val) * min_val;

    const double lower_val = static_cast<double>(load_float(&DRAFTING_LOWER));
    const double upper_val = static_cast<double>(bits_to_float(upper));
    if (combined < lower_val) {
        combined = lower_val;
    } else if (combined > upper_val) {
        combined = upper_val;
    }
    store_float(output, static_cast<float>(combined));
}

// Clamp float at *output to [0.5, 1.1].
void clamp(void* output) {
    double value = static_cast<double>(load_float(output));
    const double lower_val = static_cast<double>(load_float(&DRAFTING_LOWER));
    const double upper_val = static_cast<double>(bits_to_float(upper));
    if (value < lower_val) {
        value = lower_val;
    } else if (value > upper_val) {
        value = upper_val;
    }
    store_float(output, static_cast<float>(value));
}

} // namespace drafting_detail

// Main 005AFD80 / Server 005AF890, 1,198 bytes. Walk both circular links with native binary32 stores.
void __cdecl DRAFTING_UPDATE(void* model) {
    using namespace drafting_detail;
    const auto previous = word(model, 4);
    if (previous == 0) return;

    auto* state = pointer(word(model, 0x5ae));
    const auto position = word(state, 0x3c);
    const auto lateral = word(state, 0x40);
    std::uint32_t front = 0x3f800000u; // 1.0f
    std::uint32_t back = 0x3f800000u;  // 1.0f

    const double lateral_val = static_cast<double>(bits_to_float(lateral));
    const double decay_floor_val = static_cast<double>(load_float(&DRAFTING_DECAY_FLOOR));
    const double lateral_limit_val = static_cast<double>(bits_to_float(lateral_limit));
    const double min_speed_val = static_cast<double>(load_float(&DRAFTING_MINIMUM_SPEED));
    const double speed_scale_val = static_cast<double>(bits_to_float(speed_scale));
    const double one_val = static_cast<double>(load_float(&DRAFTING_ONE));
    const double min_radius_val = static_cast<double>(bits_to_float(minimum_radius));
    const double decay_scale_val = static_cast<double>(bits_to_float(decay_scale));
    const double decay_base_val = static_cast<double>(bits_to_float(decay_base));
    const auto self_addr = reinterpret_cast<std::uintptr_t>(model);

    for (std::uint32_t direction = 0; direction < 2; ++direction) {
        std::uint32_t decay = 0x3f800000u; // 1.0f
        const bool reverse = direction != 0;
        const std::uint32_t link_offset = reverse ? 8u : 4u;
        const auto link = reverse ? word(model, 8) : previous;
        auto current = link == 0 ? 0u : link - 4u;
        const double limit_val = static_cast<double>(bits_to_float(reverse ? back_limit : front_limit));
        const double shape_val = static_cast<double>(bits_to_float(reverse ? back_shape : front_shape));
        void* const output_ptr = pointer(self_addr + (reverse ? 0x5a6u : 0x5a2u));
        std::uint32_t* const product_ptr = reverse ? &back : &front;

        while (current != self_addr) {
            if (!(static_cast<double>(bits_to_float(decay)) > decay_floor_val)) break;

            auto* neighbor = pointer(current);
            auto* neighbor_state = pointer(word(neighbor, 0x5ae));
            const auto neighbor_position = word(neighbor_state, 0x3c);
            const auto first = reverse ? neighbor_position : position;
            const auto second = reverse ? position : neighbor_position;

            double raw_distance = 0.0;
            if (!begin_distance(first, second, limit_val, &raw_distance)) break;

            auto* parameters = pointer(word(neighbor, 0x58a));
            std::uint32_t distance = 0;
            if (!scale_distance(neighbor_state, parameters, raw_distance, &distance,
                                limit_val, min_speed_val, speed_scale_val)) break;

            const auto separation = lateral_distance(lateral_val, neighbor_state);
            if (static_cast<double>(bits_to_float(separation)) < lateral_limit_val) {
                influence(output_ptr, parameters, distance, separation,
                          product_ptr, &decay, reverse, one_val, shape_val,
                          min_radius_val, decay_scale_val, decay_base_val);
            }

            const auto next = word(neighbor, link_offset);
            current = next == 0 ? 0u : next - 4u;
        }
    }

    combine(pointer(reinterpret_cast<std::uintptr_t>(model) + 0x59eu), &front, &back);
    clamp(pointer(reinterpret_cast<std::uintptr_t>(model) + 0x5a2u));
    clamp(pointer(reinterpret_cast<std::uintptr_t>(model) + 0x5a6u));
}

} // namespace DRAFTING_NAMESPACE
