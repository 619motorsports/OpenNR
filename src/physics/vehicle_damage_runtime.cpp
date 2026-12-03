#include "vehicle_damage_runtime.h"

#include "damage_classification.h"
#include "damage_update.h"
#include "vehicle_tire_setup.h"
#include "../core/game_server_model_updates.h"
#include "../core/game_server_session_transition.h"
#include "../core/model_row_condition.h"
#include "../core/vehicle_state_startup.h"
#include "../graphics/particle_system_runtime.h"
#include "../menus/audio_impact_sounds.h"
#include "../network/context_protocol.h"

#include <cmath>
#include <cstddef>
#include <cstring>

namespace nr2003::graphics {
std::uint32_t __cdecl model_draw_feature_00548a00(std::uint32_t);
}

namespace nr2003::network {
void __cdecl publish_record_controller_model_00592dc0(std::uint8_t*, std::uint8_t);
std::int32_t __cdecl background_count_005f7cb0();
std::int32_t __cdecl task_rate_005f7c50();
}

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[];
std::int32_t __cdecl selected_server_model_0055ab00();
void __cdecl random_uniform_005f56b0(std::uint32_t);
}

namespace nr2003::physics {
extern std::uint8_t contact_reaction_effects_00bef3b8[];
}

namespace nr::physics {

namespace damage_abi {
inline double random_uniform_005f56b0(unsigned stream) {
    using RandomFn = double(__cdecl*)(std::uint32_t);
    auto* const fn = reinterpret_cast<RandomFn>(
        reinterpret_cast<void*>(&nr2003::core::random_uniform_005f56b0));
    return fn(stream);
}
}

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

template <class T>
T rd(const void* base, std::size_t off) {
    T v{};
    std::memcpy(&v, static_cast<const Byte*>(base) + off, sizeof(T));
    return v;
}

template <class T>
void wr(void* base, std::size_t off, T v) {
    std::memcpy(static_cast<Byte*>(base) + off, &v, sizeof(T));
}

inline Byte* main_cell(Word va) {
    return nr2003::core::main_zero_state_00761000 + (va - 0x00761000u);
}

// Stock NR2003.exe 00547E00: maps wheel index (0=LF, 1=RF, 2=LR, 3=RR) to
// axle/side index (0 for LF/RR, 1 for RF/LR).
inline Word wheel_to_axle_00547e00(Word wheel) {
    return (wheel == 0u || wheel == 3u) ? 0u : 1u;
}

// Stock NR2003.exe 00549C00..00549C3D: arms engine smoke/failure delay on model + 0x148b.
inline void arm_controller_damage_delay_00549c00(Word model_index) {
    auto* const model = static_cast<Byte*>(
        nr2003::core::server_model_interface_00562f70(model_index));
    if (!model || rd<std::int32_t>(model, 0x148bu) != 0)
        return;
    const auto rate = static_cast<float>(nr2003::network::task_rate_005f7c50());
    // Stock 006E9824 = 0.25f.
    wr<std::int32_t>(model, 0x148bu, static_cast<std::int32_t>(rate * 0.25f));
}

inline void set_switch_f32(void* sw, float val) {
    if (!sw)
        return;
    auto* const vt = rd<void* const*>(sw, 0u);
    if (vt && vt[0]) {
        reinterpret_cast<void(__fastcall*)(void*, void*, float)>(vt[0])(sw, nullptr, val);
    }
}

inline void set_morph_u32(void* morph, Word val) {
    if (!morph)
        return;
    auto* const vt = rd<void* const*>(morph, 0u);
    if (vt && vt[1]) {
        reinterpret_cast<void(__fastcall*)(void*, void*, Word)>(vt[1])(morph, nullptr, val);
    }
}

} // namespace

// Stock NR2003.exe 00548AA0..00548B5D.
void __cdecl set_gear_damage_bit_00548aa0(std::uint32_t gear, std::uint32_t broken) {
    const auto sel = static_cast<Word>(nr2003::core::selected_server_model_0055ab00());
    auto* const model = nr2003::core::server_model_interface_00562f70(sel);
    if (!model)
        return;
    auto* const vt = rd<void* const*>(model, 0u);
    if (!vt || !vt[2])
        return;
    using GetWritableDmg = void*(__thiscall*)(void*);
    void* const dmg = reinterpret_cast<GetWritableDmg>(vt[2])(model);
    if (!dmg || gear > 8u || gear == 1u)
        return;
    const Word bit = (gear == 0u) ? 0u : (gear - 1u);
    set_damage_flag_byte_0054b940(dmg, nullptr, bit, broken);
}

// Stock NR2003.exe 0051C300..0051C379.
void __cdecl step_gearbox_failure_0051c300(void* drivetrain_state, float /*dt*/) {
    if (!drivetrain_state)
        return;
    const Word gear = rd<Word>(drivetrain_state, 0x0cu);
    if ((nr2003::graphics::model_draw_feature_00548a00(gear) & 0xffu) != 0u)
        return;
    const double stress = static_cast<double>(rd<float>(drivetrain_state, 0x04u));
    const double scale = static_cast<double>(get_damage_scale_00547ec0());
    // Stock 006F47E0 = 3.3333333333333334e-14.
    const double prob = scale * (stress * stress * stress) * 3.3333333333333334e-14;
    if (damage_abi::random_uniform_005f56b0(0u) <= prob) {
        set_gear_damage_bit_00548aa0(gear, 1u);
        set_gear_override_0055e7e0(static_cast<std::int32_t>(gear));
    }
    wr<Word>(drivetrain_state, 0x04u, 0u);
    wr<Word>(drivetrain_state, 0x00u, 0u);
}

// Stock NR2003.exe 0051C380..0051C3CF.
void __cdecl step_clutch_failure_0051c380(void* /*drivetrain_state*/, float dt) {
    const auto sel = static_cast<Word>(nr2003::core::selected_server_model_0055ab00());
    auto* const model = nr2003::core::server_model_interface_00562f70(sel);
    if (!model)
        return;
    auto* const vt = rd<void* const*>(model, 0u);
    if (!vt || !vt[2])
        return;
    using GetWritableDmg = Byte*(__thiscall*)(void*);
    Byte* const dmg = reinterpret_cast<GetWritableDmg>(vt[2])(model);
    if (!dmg)
        return;
    if ((dmg[0x0eu] & 0x80u) != 0u)
        return;
    // Stock 006F47E8 = 1.3888889043300878e-06f.
    const double threshold = static_cast<double>(dt * 1.3888889043300878e-06f);
    if (damage_abi::random_uniform_005f56b0(0u) < threshold) {
        set_damage_flag_byte_0054b940(dmg, nullptr, 7u, 1u);
    }
}

// Stock NR2003.exe 0051C3D0..0051C3EA.
void __cdecl step_drivetrain_failures_0051c3d0(void* drivetrain_state, float dt) {
    step_gearbox_failure_0051c300(drivetrain_state, dt);
    step_clutch_failure_0051c380(drivetrain_state, dt);
}

// Stock NR2003.exe 0054A2A0..0054A322.
void __cdecl check_fuel_fire_ignition_0054a2a0(void* bg_model, float spark_energy) {
    if (!bg_model)
        return;
    auto* const model_bytes = static_cast<Byte*>(bg_model);
    auto* const dmg = nr2003::core::server_model_packet_00592db0(model_bytes);
    if (!dmg)
        return;
    const float fuel_leak = rd<float>(dmg, 0x54u);
    if (!(fuel_leak > 0.0f))
        return;
    if ((dmg[0x0fu] & 1u) != 0u && fuel_leak != 0.0f)
        return;
    // Stock 006EA508 = 0.05f.
    const double threshold =
        static_cast<double>(spark_energy) * static_cast<double>(fuel_leak) * 0.05;
    if (damage_abi::random_uniform_005f56b0(0u) <= threshold) {
        set_damage_component_enabled_0054b7d0(dmg, nullptr, 1u);
        reinterpret_cast<nr2003::core::ModelDamageState*>(dmg)->set_value_0054b800(0x3f800000u);
        nr2003::network::publish_record_controller_model_00592dc0(model_bytes, 1u);
    }
}

// Stock NR2003.exe 0054A330..0054A700.
void __cdecl process_wheel_damage_queue_0054a330() {
    auto& count = *reinterpret_cast<volatile std::int32_t*>(
        nr2003::core::server_damage_event_count_00bf39e8);
    if (count <= 0) {
        count = 0;
        return;
    }

    const auto sel = nr2003::core::selected_server_model_0055ab00();
    for (std::int32_t i = 0; i < count; ++i) {
        auto* const entry = nr2003::physics::contact_reaction_effects_00bef3b8 +
                            static_cast<std::size_t>(i) * 0x34u;
        const auto car_idx = rd<std::int32_t>(entry, 0x00u);
        auto* const model = static_cast<Byte*>(
            nr2003::core::server_model_interface_00562f70(static_cast<Word>(car_idx)));
        if (!model || rd<Word>(model, 4u) == 0u)
            continue;

        auto* const dmg = nr2003::core::server_model_packet_00592db0(model);
        if (!dmg)
            continue;

        const Word wheel = rd<Word>(entry, 0x04u);
        const std::int32_t new_tire = rd<std::int32_t>(entry, 0x08u);
        const std::int32_t new_susp = rd<std::int32_t>(entry, 0x0cu);
        const Word new_axle_flag = rd<Word>(entry, 0x10u);

        const Word shift = (wheel * 2u) & 31u;
        const auto cur_susp = static_cast<std::int32_t>(((rd<std::uint16_t>(dmg, 0u) >> 6u) >> shift) & 3u);
        const auto cur_tire = static_cast<std::int32_t>(((rd<std::uint16_t>(dmg, 2u) & 0xfffu) >> shift) & 3u);
        const Word axle = wheel_to_axle_00547e00(wheel);
        const bool cur_axle_damaged =
            (((rd<Word>(dmg, 0x0cu) >> 29u) & (1u << axle)) & 3u) != 0u;

        const bool worsened = (new_tire > cur_tire) || (new_susp > cur_susp) ||
                              (new_axle_flag != 0u && !cur_axle_damaged);
        if (!worsened)
            continue;
        if (cur_tire == 3 && car_idx != sel)
            continue;

        // Stock 0054A477..0054A4B6: publish prior state, re-fetch packet, apply updates.
        nr2003::network::publish_record_controller_model_00592dc0(model, 1u);
        auto* const live_dmg = nr2003::core::server_model_packet_00592db0(model);
        if (!live_dmg)
            continue;
        reinterpret_cast<nr2003::core::ModelDamageState*>(live_dmg)
            ->set_surface_state_0054b970(wheel, static_cast<Word>(new_tire));
        set_damage_suspension_state_0054b9b0(
            live_dmg, nullptr, wheel, static_cast<Word>(new_susp));
        set_damage_boolean_0054ba50(
            live_dmg, nullptr, axle, new_axle_flag != 0u ? 1u : 0u);

        // Stock 0054A5A4..0054A5B2: blown tire / detached wheel marks recording flag.
        if (new_tire == 3) {
            reinterpret_cast<nr2003::core::VehicleAuxiliaryDamage*>(live_dmg)
                ->reset_recording_0054b4c0(1u);
        }
        nr2003::network::publish_record_controller_model_00592dc0(model, 1u);
    }

    count = 0;
}

// Stock NR2003.exe 00549C40..0054A26B.
void __cdecl process_client_damage_events_00549c40() {
    std::memset(main_cell(0x00bef380u), 0, 48u);
    process_wheel_damage_queue_0054a330();

    auto& ctrl_count = *reinterpret_cast<volatile std::int32_t*>(
        nr2003::core::server_damage_event_cursor_00bf39ec);
    for (std::int32_t i = 0; i < ctrl_count; ++i) {
        const Word model_idx = rd<Word>(main_cell(0x00bef710u), static_cast<std::size_t>(i) * 4u);
        arm_controller_damage_delay_00549c00(model_idx);
    }
    ctrl_count = 0;

    auto* volatile& head = *reinterpret_cast<Byte* volatile*>(nr2003::core::server_damage_events_00bf39f0);
    auto* volatile& free_head = *reinterpret_cast<Byte* volatile*>(nr2003::core::server_damage_free_00bf09c0);
    while (head != nullptr) {
        Byte* const ev = head;
        Byte* const source = rd<Byte*>(ev, 0u);
        Byte* const owner = source ? rd<Byte*>(source, 4u) : nullptr;
        if (owner != nullptr) {
            const Word self_idx = rd<Word>(owner, 0x1a4u);
            auto* const self_model = static_cast<Byte*>(
                nr2003::core::server_model_interface_00562f70(self_idx));
            if (self_model != nullptr && rd<Word>(self_model, 4u) != 0u) {
                Byte* const other = rd<Byte*>(ev, 0x54u);
                if (other != nullptr) {
                    const Word other_idx = rd<Word>(other, 0x1a4u);
                    auto* const other_model = static_cast<Byte*>(
                        nr2003::core::server_model_interface_00562f70(other_idx));
                    if (other_model != nullptr) {
                        auto* const other_dmg =
                            nr2003::core::server_model_packet_00592db0(other_model);
                        Word delay = 0u;
                        Byte* const severe_flag =
                            (other_idx < 48u) ? (main_cell(0x00bef380u) + other_idx) : nullptr;
                        if (other_dmg &&
                            nr2003::core::update_session_damage_00549290(
                                other_idx, other_dmg, ev, &delay, severe_flag) != 0u) {
                            if (delay != 0u) {
                                wr<Word>(other_model, 0x1487u,
                                         static_cast<Word>(nr2003::network::background_count_005f7cb0()) + delay);
                            }
                            nr2003::network::publish_record_controller_model_00592dc0(other_model, 1u);
                        }
                    }
                }

                auto* const self_dmg = nr2003::core::server_model_packet_00592db0(self_model);
                Word delay = 0u;
                Byte* const severe_flag =
                    (self_idx < 48u) ? (main_cell(0x00bef380u) + self_idx) : nullptr;
                if (self_dmg &&
                    nr2003::core::update_session_damage_00549290(
                        self_idx, self_dmg, ev, &delay, severe_flag) != 0u) {
                    if (delay != 0u) {
                        wr<Word>(self_model, 0x1487u,
                                 static_cast<Word>(nr2003::network::background_count_005f7cb0()) + delay);
                    }
                    nr2003::network::publish_record_controller_model_00592dc0(self_model, 1u);
                }

                // Stock 00549DB6..0054A1B7: impact one-shot sounds (hit_hard/med/soft/fenc)
                // and continuous rail/pavement scrape sound envelopes/positions.
                nr2003::menus::apply_collision_impact_and_scrape_sounds_00549db6(self_model, ev);

                const float contact_pos[3] = {
                    rd<float>(ev, 0x10u), rd<float>(ev, 0x14u), rd<float>(ev, 0x18u)
                };
                const float rel_vel[3] = {
                    rd<float>(ev, 0x34u), rd<float>(ev, 0x38u), rd<float>(ev, 0x3cu)
                };
                const Word surface_b = rd<Word>(ev, 0x4cu);

                // Stock 00549E38..00549F1E: spawn 3D crash debris + check fuel fire ignition
                // on high-energy impacts.
                const float scaled_imp = damage_scale_00bef700 * rd<float>(ev, 4u);
                if (scaled_imp > 50000.0f) {
                    float energy = (scaled_imp - 50000.0f) * 2.8571428174473112e-06f;
                    if (energy > 1.0f)
                        energy = 1.0f;
                    nr2003::network::spawn_crash_debris_005862c0(
                        contact_pos, rel_vel, self_idx, 0.0f, energy);
                    check_fuel_fire_ignition_0054a2a0(self_model, energy);
                    if (other != nullptr) {
                        const Word other_idx = rd<Word>(other, 0x1a4u);
                        if (surface_b == 0x11u) {
                            const float neg_vel[3] = {-rel_vel[0], -rel_vel[1], -rel_vel[2]};
                            nr2003::network::spawn_crash_debris_005862c0(
                                contact_pos, neg_vel, other_idx, 0.0f, energy);
                        }
                        auto* const other_model =
                            nr2003::core::server_model_interface_00562f70(other_idx);
                        if (other_model != nullptr)
                            check_fuel_fire_ignition_0054a2a0(other_model, energy);
                    }
                }

                // Stock 00549F33..0054A226: surface-specific sparks (00583250) and
                // fire/dirt-burst particles (00583490) + spark-driven fuel ignition.
                const float slip_speed = rd<float>(ev, 0x50u);
                const float raw_imp = rd<float>(ev, 4u);
                if (surface_b == 1u || surface_b == 2u || surface_b == 4u) {
                    if (slip_speed > 5.0f) {
                        float spark_e = slip_speed * raw_imp * 6.329999905574368e-06f;
                        if (spark_e > 1.0f) spark_e = 1.0f;
                        nr2003::network::emit_sparks_particles_00583250(
                            contact_pos, rel_vel, 0.0f, spark_e);
                        check_fuel_fire_ignition_0054a2a0(self_model, spark_e);
                    }
                } else if (surface_b == 10u || surface_b == 17u) {
                    if (slip_speed > 8.0f) {
                        float spark_e = slip_speed * raw_imp * 6.329999905574368e-06f;
                        if (spark_e > 1.0f) spark_e = 1.0f;
                        nr2003::network::emit_sparks_particles_00583250(
                            contact_pos, rel_vel, 0.0f, spark_e);
                        check_fuel_fire_ignition_0054a2a0(self_model, spark_e);
                    }
                } else if (surface_b == 13u) {
                    if (slip_speed > 8.0f) {
                        float spark_e = slip_speed * raw_imp * 6.329999905574368e-06f;
                        if (spark_e > 0.2f) spark_e = 0.2f;
                        nr2003::network::emit_sparks_particles_00583250(
                            contact_pos, rel_vel, 0.0f, spark_e);
                        check_fuel_fire_ignition_0054a2a0(self_model, spark_e);
                    }
                } else if (surface_b >= 5u && surface_b <= 8u) {
                    if (slip_speed > 10.0f) {
                        float e = slip_speed * raw_imp * 6.329999905574368e-06f;
                        if (e > 1.0f) e = 1.0f;
                        nr2003::network::emit_fire_particle_00583490(
                            contact_pos, rel_vel, 0.0f, e);
                    }
                }
            }
        }

        // Return event node to free list (stock 0054A229..0054A245).
        Byte* const next = rd<Byte*>(ev, 0x5cu);
        head = next;
        wr<Byte*>(ev, 0u, free_head);
        free_head = ev;
    }

    // Clear 32-entry event slot hash table (stock 0054A255..0054A262).
    std::memset(nr2003::core::server_damage_event_slots_00bf0940, 0, 32u * sizeof(Word));
}

// Stock NR2003.exe 0042B1F0..0042B401.
void __cdecl apply_car_visual_wheel_damage_0042b1f0(std::uint8_t* view,
                                                   const std::uint8_t* damage_pkt) {
    if (!view || !damage_pkt)
        return;

    const std::uint16_t wheel_bits = rd<std::uint16_t>(damage_pkt, 2u);
    constexpr float kTiltRad = 0.34906584f; // 006EE4CC (20 deg)
    constexpr float kRaiseZ = 0.14f;        // 006EA4D4
    static constexpr float kShiftY[4] = {-0.16f, 0.15f, -0.15f, 0.15f}; // 006EE4C8 / 006EE4C4
    static constexpr float kTiltSign[4] = {-1.0f, 1.0f, -1.0f, 1.0f};
    static constexpr Word kWheelNodeOff[4] = {0xf0u, 0xf8u, 0x100u, 0x108u};
    static constexpr Word kBlurOff[4] = {0x2b8u, 0x2bcu, 0x2c0u, 0x2c4u};
    static constexpr Word kPosOff[4] = {0x22cu, 0x238u, 0x244u, 0x250u};
    static constexpr Word kRotOff[4] = {0x25cu, 0x268u, 0x274u, 0x280u};

    for (unsigned w = 0u; w < 4u; ++w) {
        if (((wheel_bits >> (w * 2u)) & 3u) != 3u)
            continue;
        set_switch_f32(rd<void*>(view, kBlurOff[w]), 0.0f);
        void* const wnode = rd<void*>(view, kWheelNodeOff[w]);
        if (!wnode)
            continue;
        auto* const wvt = rd<void* const*>(wnode, 0u);
        if (!wvt)
            continue;
        float cur_yaw = 0.0f;
        float cur_pitch = 0.0f;
        float cur_roll = 0.0f;
        if (wvt[0x10 / 4]) {
            reinterpret_cast<void(__fastcall*)(void*, void*, float*, float*, float*)>(
                wvt[0x10 / 4])(wnode, nullptr, &cur_yaw, &cur_pitch, &cur_roll);
        }
        if (wvt[0x08 / 4]) {
            const float orig_roll = rd<float>(view, kRotOff[w] + 8u);
            reinterpret_cast<void(__fastcall*)(void*, void*, float, float, float)>(
                wvt[0x08 / 4])(wnode, nullptr, cur_yaw, orig_roll + kTiltSign[w] * kTiltRad, 0.0f);
        }
        if (wvt[0]) {
            const float ox = rd<float>(view, kPosOff[w] + 0u);
            const float oy = rd<float>(view, kPosOff[w] + 4u);
            const float oz = rd<float>(view, kPosOff[w] + 8u);
            reinterpret_cast<void(__fastcall*)(void*, void*, float, float, float)>(
                wvt[0])(wnode, nullptr, ox, oy + kShiftY[w], oz + kRaiseZ);
        }
    }
}

// Stock NR2003.exe 0042B6C0..0042BACD.
void __cdecl apply_car_visual_body_damage_0042b6c0(std::uint8_t* view,
                                                  const std::uint8_t* damage_pkt) {
    if (!view || !damage_pkt)
        return;

    float r[11]{};
    int max_state = 0;
    for (int i = 0; i < 11; ++i) {
        const float v = rd<float>(damage_pkt, 0x10u + static_cast<std::size_t>(i) * 4u);
        r[i] = v;
        if (v > 0.0f) {
            if (max_state < 1)
                max_state = 1;
            if (v == 2.0f && max_state < 2)
                max_state = 2;
        }
    }

    auto to_byte = [](float v) -> Word {
        int b = static_cast<int>(v * 255.0f);
        if (b < 0)
            b = 0;
        if (b > 255)
            b = 255;
        return static_cast<Word>(b);
    };

    bool front_detached = false;
    bool rear_detached = false;

    // Region 1 (front nose/bumper): switch view+0xbc, morph view+0xa0.
    if (r[1] == 2.0f) {
        front_detached = true;
        set_switch_f32(rd<void*>(view, 0xbcu), 1.0f);
        set_morph_u32(rd<void*>(view, 0xa0u), 0xffu);
    } else {
        set_switch_f32(rd<void*>(view, 0xbcu), 0.0f);
        set_morph_u32(rd<void*>(view, 0xa0u), to_byte(r[1]));
    }

    // Region 0 (rear bumper): switch view+0xc4, morph view+0xa8.
    if (r[0] == 2.0f) {
        rear_detached = true;
        set_switch_f32(rd<void*>(view, 0xc4u), 1.0f);
        set_morph_u32(rd<void*>(view, 0xa8u), 0xffu);
    } else {
        set_switch_f32(rd<void*>(view, 0xc4u), 0.0f);
        set_morph_u32(rd<void*>(view, 0xa8u), to_byte(r[0]));
    }

    // Regions 2..5 (LF/RF/LR/RR fenders): switches 0xb0/0xac/0xb8/0xb4, packed morph view+0x9c.
    Word fender_pack = 0u;
    if (r[2] == 2.0f) {
        front_detached = true;
        set_switch_f32(rd<void*>(view, 0xb0u), 1.0f);
        fender_pack |= 0xffu;
    } else {
        set_switch_f32(rd<void*>(view, 0xb0u), 0.0f);
        fender_pack |= to_byte(r[2]);
    }
    if (r[3] == 2.0f) {
        front_detached = true;
        set_switch_f32(rd<void*>(view, 0xacu), 1.0f);
        fender_pack |= 0xff00u;
    } else {
        set_switch_f32(rd<void*>(view, 0xacu), 0.0f);
        fender_pack |= (to_byte(r[3]) << 8u);
    }
    if (r[4] == 2.0f) {
        rear_detached = true;
        set_switch_f32(rd<void*>(view, 0xb8u), 1.0f);
        fender_pack |= 0xff0000u;
    } else {
        set_switch_f32(rd<void*>(view, 0xb8u), 0.0f);
        fender_pack |= (to_byte(r[4]) << 16u);
    }
    if (r[5] == 2.0f) {
        rear_detached = true;
        set_switch_f32(rd<void*>(view, 0xb4u), 1.0f);
        fender_pack |= 0xff000000u;
    } else {
        set_switch_f32(rd<void*>(view, 0xb4u), 0.0f);
        fender_pack |= (to_byte(r[5]) << 24u);
    }
    set_morph_u32(rd<void*>(view, 0x9cu), fender_pack);

    // Region 6 (hood): switch view+0xc0, morph view+0xa4.
    if (r[6] == 2.0f) {
        front_detached = true;
        set_switch_f32(rd<void*>(view, 0xc0u), 1.0f);
        set_morph_u32(rd<void*>(view, 0xa4u), 0xffu);
    } else {
        set_switch_f32(rd<void*>(view, 0xc0u), 0.0f);
        set_morph_u32(rd<void*>(view, 0xa4u), to_byte(r[6]));
    }

    // Regions 7..10 (left side, right side, roof, decklid): packed morph view+0x98.
    const Word b10 = to_byte(r[10]);
    const Word b8 = to_byte(r[8]);
    const Word b9 = to_byte(r[9]);
    const Word b7 = to_byte(r[7]);
    if (b10 > 0u) {
        set_switch_f32(rd<void*>(view, 0x54u), 0.0f);
    }
    const Word body_pack = (b10 << 24u) | (b8 << 16u) | (b9 << 8u) | b7;
    set_morph_u32(rd<void*>(view, 0x98u), body_pack);

    // Overall damage state switches (view+0xd0, view+0xc8 front, view+0xcc rear).
    if (max_state == 0) {
        set_switch_f32(rd<void*>(view, 0xd0u), 0.0f);
    } else if (max_state == 1) {
        set_switch_f32(rd<void*>(view, 0xd0u), 1.0f);
    } else if (max_state == 2) {
        set_switch_f32(rd<void*>(view, 0xd0u), 2.0f);
        set_switch_f32(rd<void*>(view, 0xc8u), front_detached ? 1.0f : 0.0f);
        set_switch_f32(rd<void*>(view, 0xccu), rear_detached ? 1.0f : 0.0f);
    }
}

} // namespace nr::physics
