#include "audio_impact_sounds.h"

#include "audio_startup.h"
#include "menu_voice_lifecycle.h"
#include "sound_resource_startup.h"
#include "startup_audio.h"
#include "../core/model_frame_lookups.h"
#include "../graphics/main_model_draw_dependencies.h"
#include "../network/record_controller_finish.h"
#include "../network/recording_handler_startup.h"
#include "../physics/track_coordinates.h"

#include <cmath>
#include <cstring>

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[];
std::int32_t __cdecl selected_server_model_0055ab00();
std::uint8_t* __cdecl server_model_interface_00562f70(std::uint32_t);
void __cdecl write_track_position_005f58d0(void*, const void*);
} // namespace nr2003::core

namespace nr2003::menus {

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

template <class T>
T rd(const void* base, std::size_t offset) {
    T value{};
    std::memcpy(&value, static_cast<const Byte*>(base) + offset, sizeof(T));
    return value;
}

template <class T>
void wr(void* base, std::size_t offset, T value) {
    std::memcpy(static_cast<Byte*>(base) + offset, &value, sizeof(T));
}

Word f32_to_bits(float value) {
    Word bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

float bits_to_f32(Word bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

volatile Byte& gearshift_sound_pending_00bf6f35() {
    return *reinterpret_cast<volatile Byte*>(
        nr2003::core::main_zero_state_00761000 + (0x00bf6f35u - 0x00761000u));
}

} // namespace

// Stock NR2003.exe 00579F00..00579F0A.
float __cdecl scale_impact_sound_gain_00579f00(float impact_force) {
    // Stock 006F6610 = 0x35FB5814 = 1.8726591406448279e-06f.
    const float kScale = bits_to_f32(0x35fb5814u);
    return impact_force * kScale;
}

// Stock NR2003.exe 005576F0..0055774E.
void __cdecl record_sound_event_005576f0(std::uint32_t sound_index,
                                         const float* position,
                                         float gain) {
    nr2003::network::begin_controller_event_00501870(6u);
    void* const payload = nr2003::network::reserve_controller_event_00501a20(0x14u);
    if (!payload)
        return;

    if (position != nullptr) {
        wr<float>(payload, 0x00u, position[0]);
        wr<float>(payload, 0x04u, position[1]);
        wr<float>(payload, 0x08u, position[2]);
    } else {
        wr<Word>(payload, 0x00u, 0u);
        wr<Word>(payload, 0x04u, 0u);
        wr<Word>(payload, 0x08u, 0u);
    }
    wr<float>(payload, 0x0cu, gain);
    wr<Word>(payload, 0x10u, sound_index);
    nr2003::network::commit_controller_event_00501a40();
}

// Stock NR2003.exe 005576A0..005576E6.
void __cdecl play_sound_resource_005576a0(const float* position,
                                          float gain,
                                          std::uint32_t sound_index,
                                          float priority,
                                          std::int32_t channel_handle) {
    if (sound_index >= 41u)
        return;
    const auto resource = reinterpret_cast<std::uintptr_t>(
        static_cast<void* volatile&>(sound_resources_00d8c358[sound_index]));
    if (resource != 0u) {
        const Word voice_mode =
            nr2003::graphics::model_draw_kind_modes_0074ca88[sound_index];
        nr2003::network::play_recorded_sound_00557480(
            static_cast<Word>(resource),
            position,
            1u,
            0u,
            f32_to_bits(gain),
            voice_mode,
            f32_to_bits(priority),
            static_cast<Word>(channel_handle),
            0u,
            1u);
    }
    record_sound_event_005576f0(sound_index, position, gain);
}

// Stock NR2003.exe 00557650..00557690.
void __cdecl play_impact_sound_00557650(std::uint32_t surface_a,
                                        std::uint32_t surface_b,
                                        const float* position,
                                        float gain,
                                        float priority) {
    if (surface_b >= 20u)
        return;
    const std::uint32_t row = (surface_a == 0x11u) ? 0u : 1u;
    const std::uint32_t table_index = surface_b + row * 20u;
    const auto sound_index = static_cast<std::uint32_t>(
        static_cast<const volatile std::int32_t*>(sound_flags_00c01290)[table_index]);
    play_sound_resource_005576a0(
        position, gain, sound_index, priority, audio_channel_handle_00c01508);
}

// Stock NR2003.exe 005543E0..005543E7.
void __cdecl trigger_gearshift_sound_005543e0() {
    gearshift_sound_pending_00bf6f35() = 1u;
}

// Stock NR2003.exe 005503F0..00550480.
void __cdecl play_pending_gearshift_sound_005503f0() {
    if (gearshift_sound_pending_00bf6f35() == 0u)
        return;
    gearshift_sound_pending_00bf6f35() = 0u;

    const auto sel = static_cast<Word>(nr2003::core::selected_server_model_0055ab00());
    auto* const model = static_cast<Byte*>(
        nr2003::core::server_model_interface_00562f70(sel));
    if (!model || rd<Word>(model, 4u) == 0u)
        return;

    void* const frame = rd<void*>(model, 0x5aeu);
    const auto resource = reinterpret_cast<std::uintptr_t>(
        static_cast<void* volatile&>(sound_resources_00d8c358[8]));
    if (resource == 0u || !frame)
        return;

    void* voice_holder = nullptr;
    create_menu_voice_holder_004ed0d0(
        &voice_holder,
        nullptr,
        static_cast<Word>(resource),
        static_cast<Word>(reinterpret_cast<std::uintptr_t>(frame)),
        1u,
        0u,
        0x3f800000u,
        6u,
        1u,
        0u,
        0u,
        0u);
    record_sound_event_005576f0(8u, static_cast<const float*>(frame), 1.0f);
    nr2003::network::release_session_object_holder_004ed160(&voice_holder);
}

// Stock NR2003.exe 00549DB6..00549E35 and 00549F20..0054A1B7 (sound portion).
void __cdecl apply_collision_impact_and_scrape_sounds_00549db6(
    void* self_model, const void* damage_event) {
    if (!self_model || !damage_event)
        return;

    auto* const model = static_cast<Byte*>(self_model);
    const auto* const ev = static_cast<const Byte*>(damage_event);

    const Word packed_a = rd<Word>(ev, 0x08u);
    const Word flags_hi = packed_a & 0xff000000u;
    const Word surface_a = packed_a & 0x00ffffffu;
    const Word surface_b = rd<Word>(ev, 0x0cu);

    // Stock 00549CD9..00549CF6: focus car uses model_sound_settings_0074e90c.focus_priority.
    float focus_priority = 0.0f;
    if (void* const transition = nr2003::network::default_session_transition_0055a610()) {
        if (rd<void*>(transition, 0x0cu) == self_model)
            focus_priority = model_sound_settings_0074e90c.focus_priority;
    }

    // Stock 00549DB6..00549E35: one-shot crash/impact sound (hit_hard/hit_med/hit_soft/hit_fenc).
    const float vx = rd<float>(ev, 0x34u);
    const float vy = rd<float>(ev, 0x38u);
    const float vz = rd<float>(ev, 0x3cu);
    const float rel_vel = std::sqrt(vx * vx + vy * vy + vz * vz);
    const float impulse = rd<float>(ev, 0x04u);
    const float mat_response = nr2003::core::model_material_response_00579e50(surface_b);
    const float impact_gain = scale_impact_sound_gain_00579f00(mat_response * impulse);

    // Stock 006EF6C8 = 0.1 (double), 006F5858 = 1.7f (0x3FD9999A).
    if (static_cast<double>(impact_gain) > 0.1 && rel_vel > bits_to_f32(0x3fd9999au)) {
        const float pos[3] = {
            rd<float>(ev, 0x10u),
            rd<float>(ev, 0x14u),
            rd<float>(ev, 0x18u),
        };
        play_impact_sound_00557650(surface_a, surface_b, pos, impact_gain, focus_priority);
    }

    // Stock 00549F20..00549F3D: continuous scrape sound gate and surface switch.
    if (surface_a != 0x11u && (flags_hi & 0x02000000u) == 0u)
        return;
    if (surface_b < 1u || surface_b > 17u)
        return;

    // Stock jump map 0054A280 (index = surface_b - 1):
    // 0 -> 00549F52 (scr_pave: asphalt=1, concrete=2, apron=4)
    // 1 -> 0054A1B9 (dirt/grass/sand spray, no scrape voice)
    // 2 -> 0054A0C7 (scr_rail: wall/guardrail=10, car body=17)
    // 3 -> 0054A047 (sparks only, no scrape voice)
    // 4 -> 0054A229 (none)
    static constexpr Byte kScrapeSwitch[17] = {
        0, 0, 4, 0, 1, 1, 1, 1, 4, 2, 4, 4, 3, 4, 4, 4, 2
    };
    const Byte branch = kScrapeSwitch[surface_b - 1u];
    const float tangential_speed = rd<float>(ev, 0x50u);
    const float kEnvStep = bits_to_f32(0x3d4ccccdu);   // 006EA508 = 0.05f
    const float kGainScale = bits_to_f32(0x3456bf95u); // 006F585C = 2.0e-7f

    if (branch == 0u) {
        // Stock 00549F52..0054A042: pavement scrape (scr_pave -> model+0x119E, pos model+0x12FF).
        // Threshold 006EA514 = 5.0f.
        if (tangential_speed > 5.0f) {
            float env = rd<float>(model, 0x124bu) + kEnvStep;
            if (env > 1.0f)
                env = 1.0f;
            wr<float>(model, 0x124bu, env);

            float gain = tangential_speed * impulse * kGainScale;
            if (gain > env)
                gain = env;
            wr<float>(model, 0x119eu, gain);

            // Stock 0054A01E..0054A037: copy contact world position (ev + 0x10..0x18) to model + 0x12FF.
            wr<float>(model, 0x12ffu, rd<float>(ev, 0x10u));
            wr<float>(model, 0x1303u, rd<float>(ev, 0x14u));
            wr<float>(model, 0x1307u, rd<float>(ev, 0x18u));
        }
    } else if (branch == 2u) {
        // Stock 0054A0C7..0054A1B7: wall/rail/car scrape (scr_rail -> model+0x119A, pos model+0x12A7).
        // Threshold 006EA628 = 8.0f.
        if (tangential_speed > 8.0f) {
            float env = rd<float>(model, 0x124bu) + kEnvStep;
            if (env > 1.0f)
                env = 1.0f;
            wr<float>(model, 0x124bu, env);

            float gain = tangential_speed * impulse * kGainScale;
            if (gain > env)
                gain = env;
            wr<float>(model, 0x119au, gain);

            // Stock 0054A193..0054A1AC: copy contact world position (ev + 0x10..0x18) to model + 0x12A7.
            wr<float>(model, 0x12a7u, rd<float>(ev, 0x10u));
            wr<float>(model, 0x12abu, rd<float>(ev, 0x14u));
            wr<float>(model, 0x12afu, rd<float>(ev, 0x18u));
        }
    }
}

} // namespace nr2003::menus
