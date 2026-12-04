#include "main_model_render_transform.h"
#include "main_model_render_preparation.h"
#include "core/game_server_session_transition.h"
#include "core/game_server_model_damage_adjust.h"
#include "core/platform_input.h"
#include "menus/audio_tick.h"
#include "physics/track_coordinates.h"
#include <cstring>

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl emit_model_render_particles_005830c0(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {
const std::uint32_t one = 0x3f800000;
const std::uint32_t zero = 0;
const std::uint32_t damage_threshold = 0x3ecccccd;
const std::uint32_t span_threshold = 0x3e4ccccd;
const std::uint32_t direction_length = 0x42540000;
constexpr auto* render_guard = server_zero_state_00760000 + 0x4a77d4;
constexpr auto* render_direction = server_zero_state_00760000 + 0x4f24cc;

std::uint8_t* __cdecl render_packet(std::uint8_t* model) {
    return model + 0x1493; // 005928C0
}
}

std::uint32_t __cdecl emit_model_render_adjustment_00583510(void*, void*, std::uint32_t, std::uint32_t);
#define RENDER_DIRECTION_DEST server_zero_state_00760000 + 4f24cch
#define RENDER_STRENGTH model_render_strength_00563040
#define RENDER_DIRECTION model_render_direction_00562fb0
#define RENDER_ADJUST adjust_model_render_frame_00564690
#define RENDER_EMIT emit_model_render_adjustment_00583510
#define RENDER_PARTICLES emit_model_render_particles_005830c0
#define RENDER_PACKET render_packet
#define track_one_006e97d8 one
#define track_zero_006ea454 zero
#define damage_selection_threshold_006ea470 damage_threshold
#define input_span_threshold_006e9824 span_threshold
#define model_render_constant_006f5d00 model_render_scale_006f4d00
#define model_render_constant_006f5e24 direction_length
#else
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using core::damage_selection_threshold_006ea470;
using core::input_span_threshold_006e9824;
constexpr auto* render_guard = model_render_guard_00c08764;
constexpr auto* render_direction = model_render_direction_00c5345c;
#define RENDER_DIRECTION_DEST model_render_direction_00c5345c
#define RENDER_STRENGTH model_render_strength_00563530
#define RENDER_DIRECTION model_render_direction_005634a0
#define RENDER_ADJUST adjust_model_render_frame_00564b80
#define RENDER_EMIT emit_model_render_adjustment_00583a00
#define RENDER_PARTICLES emit_model_render_particles_005835b0
#define RENDER_PACKET core::server_model_packet_00592db0
#endif
namespace render_adjustment_detail {
template<class T> volatile T& field(const void* p, std::uint32_t offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
float float_value(const void* p) {
    float v = 0.0f;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
}
using render_adjustment_detail::field;
using render_adjustment_detail::float_value;

namespace {
double compute_render_strength(void* model, void* packet) {
    if (!packet) packet = RENDER_PACKET(static_cast<std::uint8_t*>(model));
    const double one_val = static_cast<double>(float_value(&track_one_006e97d8));
    const double zero_val = static_cast<double>(float_value(&track_zero_006ea454));
    const double damage_val = static_cast<double>(float_value(&damage_selection_threshold_006ea470));
    const double span_val = static_cast<double>(float_value(&input_span_threshold_006e9824));
    double strength = static_cast<double>(field<float>(packet, 0x58)) +
        static_cast<double>(field<float>(packet, 0x4c));
    bool enabled = true;
    if (strength > one_val) {
        strength = one_val;
    } else {
        enabled = strength > damage_val;
    }
    if (enabled) {
        enabled = static_cast<double>(field<float>(model, 0x1510)) > zero_val;
    }
    if (enabled) {
        double throttle = static_cast<double>(field<float>(model, 0x1510));
        if (throttle < span_val) throttle = span_val;
        return strength * throttle;
    }
    return zero_val;
}
}

// Main 00563530 / Server 00563040.
void __cdecl RENDER_STRENGTH(void* model, void* packet) {
    (void)compute_render_strength(model, packet);
}

// Main 005634A0 / Server 00562FB0.
__declspec(noinline) void __cdecl RENDER_DIRECTION(void* model, void* output_ptr) {
    const auto old_guard = field<std::uint8_t>(render_guard);
    if ((old_guard & 1u) == 0) {
        const float dir_x = static_cast<float>(
            static_cast<double>(float_value(&model_render_constant_006f5d00)) *
            static_cast<double>(float_value(&model_render_constant_006f5e24)));
        field<std::uint32_t>(render_direction, 4) = 0;
        field<std::uint8_t>(render_guard) = old_guard | 1u;
        field<std::uint32_t>(render_direction, 8) = 0;
        field<float>(render_direction, 0) = dir_x;
    }
    auto* output = static_cast<float*>(output_ptr);
    auto* frame = field<std::uint8_t*>(model, 0x5AE);
    menus::transform_audio_voice_vector_005f6d20(output,
        reinterpret_cast<const float*>(frame + 0x58), reinterpret_cast<const float*>(render_direction));
    output[0] = field<float>(frame, 0) + output[0];
    output[1] = field<float>(frame, 4) + output[1];
    output[2] = field<float>(frame, 8) + output[2];
}

// Main 00564B80 / Server 00564690.
__declspec(noinline) void __cdecl RENDER_ADJUST(void* model, std::uint32_t) {
    auto* packet = RENDER_PACKET(static_cast<std::uint8_t*>(model));
    const double raw_strength = compute_render_strength(model, packet);
    const float strength_f = static_cast<float>(raw_strength);
    const double zero_val = static_cast<double>(float_value(&track_zero_006ea454));
    if (!(raw_strength > zero_val)) return;
    std::uint32_t vector[3];
    auto* volatile frame = field<std::uint8_t*>(model, 0x5AE);
    RENDER_DIRECTION(model, vector);
    std::uint32_t strength = 0;
    std::memcpy(&strength, &strength_f, sizeof(strength));
    const auto bank = field<std::uint32_t>(frame, 0x3C);
    RENDER_EMIT(vector, frame + 0xC, bank, strength);
}

// Main 00583A00 / Server 00583510. Neither image uses the bank word.
std::uint32_t __cdecl RENDER_EMIT(void* position, void* velocity,
    std::uint32_t, std::uint32_t strength) {
    const auto captured_strength = strength;
    auto* captured_velocity = velocity;
    auto* captured_position = position;
    return RENDER_PARTICLES(captured_position, captured_velocity, 0x3E4CCCCD, captured_strength, 0x10);
}
}
#pragma optimize("", on)
