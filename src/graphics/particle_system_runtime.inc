// Recovered Main-image particle spawners, 3D scene submission, and 3D debris
// simulation/rendering runtime. Included by main_model_render_particles.cpp
// under #if !defined(NR2003_SERVER_FOREGROUND).
//
// Stock NR2003.exe addresses:
//   00582690..00582F16  build_primary_particle_render_lists_00582690
//   00582F80..00583081  submit_primary_particle_lists_00582f80 (+ 00583040)
//   00583250..0058348D  emit_sparks_particles_00583250
//   00583490..0058358A  emit_fire_particle_00583490
//   00583A40..00583A9B  emit_paint_chip_particle_00583a40
//   00585B50..00585B86  update_debris_particles_00585b50 (+ 005859A0 physics)
//   005862C0..005866AB  spawn_crash_debris_005862c0
//   00585B90..00585D96  attach_debris_to_scene_00585b90 (+ 005850D0)

#include "particle_system_runtime.h"
#include "core/game_current_view_rate.h"
#include "core/game_session_lifecycle.h"
#include "core/session_model_lifecycle.h"
#include "core/session_renderer_resources.h"
#include "network/recording_lifecycle.h"
#include "network/session_activation.h"

namespace nr::physics {
std::int32_t __cdecl check_default_model_00502460();
void __cdecl normalize_track_vector_005f6a70(float*);
} // namespace nr::physics

namespace nr2003::core {
std::int32_t __cdecl game_background_phase_0055a5a0();
} // namespace nr2003::core

namespace nr2003::network {
void* __cdecl recorded_model_at_005aa360(std::uint32_t);

// Stock NR2003.exe 00750138 (debris enabled flag, bit 0) and 0075012E (forward render flag).
std::uint32_t debris_flags_00750138 = 1u;
static std::uint8_t particle_forward_flag_0075012e = 1u;

namespace particle_runtime_detail {

using Byte = std::uint8_t;
using Word = std::uint32_t;

inline Byte* main_cell(Word va) {
    return core::main_zero_state_00761000 + (va - 0x00761000u);
}

template <class T>
inline T rd(const void* base, std::size_t off) {
    T v{};
    std::memcpy(&v, static_cast<const Byte*>(base) + off, sizeof(T));
    return v;
}

template <class T>
inline void wr(void* base, std::size_t off, T v) {
    std::memcpy(static_cast<Byte*>(base) + off, &v, sizeof(T));
}

inline double draw_uniform_005f56b0() {
    return reinterpret_cast<double(__cdecl*)(std::uint32_t)>(
        &core::random_uniform_005f56b0)(0u);
}

// Stock NR2003.exe 00582E80: pop next sprite from session_renderer_resources_00d6a1c8
// and prepend it onto *bucket_head (linked via sprite + 0x24).
inline Byte* alloc_particle_sprite(void** bucket_head) {
    auto& cursor = *reinterpret_cast<Word*>(main_cell(0x00d77358u));
    if (cursor >= 255u)
        return nullptr;
    void* sprite = core::session_renderer_resources_00d6a1c8[cursor];
    if (!sprite)
        return nullptr;
    ++cursor;
    auto* const bytes = static_cast<Byte*>(sprite);
    wr<void*>(bytes, 0x24u, *bucket_head);
    *bucket_head = sprite;
    return bytes;
}

// Stock NR2003.exe 00582EA0: map particle kind bit to its bucket head address.
inline void** bucket_for_kind(Word kind) {
    switch (kind) {
    case 1u:  return reinterpret_cast<void**>(main_cell(0x00d7733cu)); // white smoke
    case 16u: return reinterpret_cast<void**>(main_cell(0x00d77340u)); // black/oil smoke
    case 2u:  return reinterpret_cast<void**>(main_cell(0x00d77344u)); // dust/dirt/grass
    case 4u:  return reinterpret_cast<void**>(main_cell(0x00d77348u)); // spray/mist
    case 8u:  return reinterpret_cast<void**>(main_cell(0x00d7734cu)); // fire/flames
    case 32u: return reinterpret_cast<void**>(main_cell(0x00d77350u)); // sparks
    case 64u: return reinterpret_cast<void**>(main_cell(0x00d77354u)); // paint/chips
    default:  return nullptr;
    }
}

// Stock NR2003.exe 00583040: set sprite+0x2B visibility byte on a sprite list.
inline void mark_sprite_list_visibility_00583040(void* head) {
    const bool filter_new =
        (core::current_view_rate_valid_00ebbd84 != 0u) &&
        (particle_forward_flag_0075012e != 0u);
    auto* cur = static_cast<Byte*>(head);
    while (cur != nullptr) {
        if (filter_new) {
            cur[0x2bu] = (cur[0x2au] > 1u) ? 1u : 0u;
        } else {
            cur[0x2bu] = 1u;
        }
        cur = rd<Byte*>(cur, 0x24u);
    }
}

inline std::int32_t sign_extend_12(Word v) {
    return static_cast<std::int32_t>(v << 20u) >> 20;
}

// Stock NR2003.exe 00585970: release a 32-slot debris entry.
inline void release_debris_slot_00585970(const Byte* effect) {
    const auto idx = rd<std::int32_t>(effect, 0x92u);
    if (idx < 0 || idx >= 32)
        return;
    main_cell(0x00d7cae0u)[idx] = 0u;
    main_cell(0x00d7cb00u)[idx] = 0u;
    auto& first_free = *reinterpret_cast<std::int32_t*>(main_cell(0x00d7cb20u));
    if (first_free > idx)
        first_free = idx;
}

// Stock NR2003.exe 005859A0: advance a single 3D debris slot by dt.
inline bool advance_debris_slot_005859a0(Byte* effect, float dt) {
    const auto rate = rd<std::int32_t>(main_cell(0x00c07560u), 0u);
    // Stock 006F68D8 = 10.0f seconds max lifetime (fallback 360 ticks if rate==0).
    const std::int32_t max_age = (rate > 0) ? (rate * 10) : 360;
    if (rd<std::int32_t>(effect, 0x8cu) > max_age) {
        release_debris_slot_00585970(effect);
        return false;
    }

    // Stock 006F6934 = 0.996f (linear drag), 006F6930 = 0.998f (angular drag).
    constexpr float kVelDamp = 0.996f;
    constexpr float kAngDamp = 0.998f;
    constexpr float kTwoPi = 6.283185307179586f;
    constexpr float kGravity = 9.80665f; // stock 006F6920

    if (!std::isfinite(dt) || !(dt > 0.0f)) {
        release_debris_slot_00585970(effect);
        return false;
    }

    for (unsigned i = 0; i < 3u; ++i) {
        const float px = rd<float>(effect, 0x04u + 4u * i);
        const float vx = rd<float>(effect, 0x10u + 4u * i);
        const float ax = rd<float>(effect, 0x1cu + 4u * i);
        const float av = rd<float>(effect, 0x28u + 4u * i);
        if (!std::isfinite(px) || !std::isfinite(vx) || !std::isfinite(ax) || !std::isfinite(av)) {
            release_debris_slot_00585970(effect);
            return false;
        }
        wr<float>(effect, 0x10u + 4u * i, vx * kVelDamp);
        wr<float>(effect, 0x28u + 4u * i, av * kAngDamp);
    }

    for (unsigned i = 0; i < 3u; ++i) {
        float ang = rd<float>(effect, 0x1cu + 4u * i) + dt * rd<float>(effect, 0x28u + 4u * i);
        if (!std::isfinite(ang)) {
            release_debris_slot_00585970(effect);
            return false;
        }
        ang = std::fmod(ang, kTwoPi);
        if (ang < 0.0f) ang += kTwoPi;
        wr<float>(effect, 0x1cu + 4u * i, ang);
    }

    for (unsigned i = 0; i < 3u; ++i) {
        const float next_pos = rd<float>(effect, 0x04u + 4u * i) + dt * rd<float>(effect, 0x10u + 4u * i);
        if (!std::isfinite(next_pos)) {
            release_debris_slot_00585970(effect);
            return false;
        }
        wr<float>(effect, 0x04u + 4u * i, next_pos);
    }

    core::write_track_position_005f58d0(effect + 0x34u, effect + 0x04u);
    if (rd<Word>(effect, 0x80u) == 0u) {
        release_debris_slot_00585970(effect);
        return false;
    }

    const float vz = rd<float>(effect, 0x18u) - dt * kGravity;
    wr<float>(effect, 0x18u, vz);

    const float ground_z = rd<float>(effect, 0x64u);
    if (rd<float>(effect, 0x0cu) < ground_z) {
        wr<float>(effect, 0x0cu, ground_z);
        wr<Word>(effect, 0x28u, 0u);
        wr<Word>(effect, 0x2cu, 0u);
        wr<Word>(effect, 0x30u, 0u);
        wr<float>(effect, 0x10u, rd<float>(effect, 0x10u) * 0.5f);
        wr<float>(effect, 0x14u, rd<float>(effect, 0x14u) * 0.5f);
        float bounced = vz * -0.5f - 0.3f;
        if (bounced < 0.0f)
            bounced = 0.0f;
        wr<float>(effect, 0x18u, bounced);
    }
    return true;
}

// Stock NR2003.exe 005861E0: reuse oldest debris slot (prefer type 1, then 2, then any).
inline Byte* reuse_debris_slot_005861e0() {
    auto* const used = main_cell(0x00d7cae0u);
    auto* const records = main_cell(0x00d7b7a0u);
    for (Word pass = 1u; pass <= 3u; ++pass) {
        Byte* best = nullptr;
        for (Word i = 0u; i < 32u; ++i) {
            if (used[i] == 0u)
                continue;
            Byte* const cand = records + i * 0x9au;
            if (pass != 3u && rd<Word>(cand, 0u) != pass)
                continue;
            if (!best || rd<std::int32_t>(cand, 0x8cu) > rd<std::int32_t>(best, 0x8cu))
                best = cand;
        }
        if (best)
            return best;
    }
    return nullptr;
}

} // namespace particle_runtime_detail

// Stock NR2003.exe 00583250..0058348D: metal/wall sparks spawner (kind 32).
std::uint32_t __cdecl emit_sparks_particles_00583250(
    const float* pos, const float* vel, float /*unused_param*/, float intensity) {
    using namespace particle_runtime_detail;
    if (!pos || !vel)
        return 1u;
    if (!std::isfinite(pos[0]) || !std::isfinite(pos[1]) || !std::isfinite(pos[2]) ||
        !std::isfinite(vel[0]) || !std::isfinite(vel[1]) || !std::isfinite(vel[2]) ||
        !std::isfinite(intensity) || !(intensity > 0.0f))
        return 1u;
    if ((static_cast<const volatile std::uint32_t&>(particle_flags_00750130) & 0x20u) == 0u)
        return 1u;

    const float clamped_intensity = (intensity > 3.2f) ? 3.2f : intensity;
    const std::int32_t count = static_cast<std::int32_t>(clamped_intensity * 20.0f);
    if (count <= 0)
        return 1u;

    const std::int32_t rate = task_rate_005f7c50();
    if (rate <= 0)
        return 1u;

    const float sub_dt = 1.0f / static_cast<float>(rate * count);
    const float dt = 1.0f / static_cast<float>(rate);

    float cur[3] = {pos[0], pos[1], pos[2]};
    const float neg_sub[3] = {-sub_dt * vel[0], -sub_dt * vel[1], -sub_dt * vel[2]};
    const float step_vel[3] = {dt * vel[0], dt * vel[1], dt * vel[2]};

    auto* const pool = reinterpret_cast<ModelRenderParticlePool*>(core::track_object_free_00d6a5d8);
    for (std::int32_t i = 0; i < count; ++i) {
        void* raw_node = nullptr;
        if (pool->allocate_00582320(&raw_node, 1u) == 0u || !raw_node)
            continue;
        auto* const node = static_cast<Byte*>(raw_node);

        const float px = cur[0];
        const float py = cur[1];
        const float pz = cur[2];
        cur[0] += neg_sub[0];
        cur[1] += neg_sub[1];
        cur[2] += neg_sub[2];

        // Stock 0058336F..005833BC: position jitter (rng - 0.5) * 0.05
        wr<float>(node, 0x2cu, px + static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.05000000074505806));
        wr<float>(node, 0x30u, py + static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.05000000074505806));
        wr<float>(node, 0x34u, pz + static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.05000000074505806));

        // Stock 005833BF..005833FD: velocity (rng - 0.5) * 0.1
        const float vx = static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.10000000149011612);
        const float vy = static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.10000000149011612);
        const float vz = static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.10000000149011612);
        wr<float>(node, 0x44u, vx);
        wr<float>(node, 0x48u, vy);
        wr<float>(node, 0x4cu, vz);

        // Stock 00583400..0058345C: streak tail vector at +0x38..+0x40
        const float tail_scale = static_cast<float>(draw_uniform_005f56b0() * -0.5);
        wr<float>(node, 0x38u, step_vel[0] * tail_scale + vx);
        wr<float>(node, 0x3cu, step_vel[1] * tail_scale + vy);
        wr<float>(node, 0x40u, step_vel[2] * tail_scale + vz);

        wr<Word>(node, 0x28u, 0x20u); // kind 32 = sparks
        wr<Word>(node, 0x1cu, 0u);    // ticks = 0
        wr<Word>(node, 0x00u, 0x447a0000u); // life = 1000.0f
    }
    return 1u;
}

// Stock NR2003.exe 00583490..0058358A: fuel fire/flame spawner (kind 8).
std::uint32_t __cdecl emit_fire_particle_00583490(
    const float* pos, const float* /*vel*/, float /*unused_param*/, float /*unused_intensity*/) {
    using namespace particle_runtime_detail;
    if (!pos || !std::isfinite(pos[0]) || !std::isfinite(pos[1]) || !std::isfinite(pos[2]))
        return 1u;
    if ((static_cast<const volatile std::uint32_t&>(particle_flags_00750130) & 0x08u) == 0u)
        return 1u;
    if (draw_uniform_005f56b0() < 0.5)
        return 1u;

    const float vx = static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.05000000074505806);
    const float vy = static_cast<float>((draw_uniform_005f56b0() - 0.5) * 0.05000000074505806);
    const Word anim_start = static_cast<Word>(core::random_integer_005f5670(0u)) >> 30u;

    void* raw_node = nullptr;
    auto* const pool = reinterpret_cast<ModelRenderParticlePool*>(core::track_object_free_00d6a5d8);
    if (pool->allocate_00582320(&raw_node, 1u) == 0u || !raw_node)
        return 0u;

    auto* const node = static_cast<Byte*>(raw_node);
    wr<float>(node, 0x2cu, pos[0]);
    wr<float>(node, 0x30u, pos[1]);
    wr<float>(node, 0x34u, pos[2]);
    wr<float>(node, 0x44u, vx);
    wr<float>(node, 0x48u, vy);
    wr<float>(node, 0x4cu, 0.0f);
    wr<Word>(node, 0x28u, 8u); // kind 8 = fire/flames
    wr<Word>(node, 0x18u, anim_start);
    wr<float>(node, 0x14u, static_cast<float>(draw_uniform_005f56b0() * 1.5 + 0.5));
    wr<Word>(node, 0x1cu, 0u);
    wr<Word>(node, 0x00u, 0x447a0000u);
    return 1u;
}

// Stock NR2003.exe 00583A40..00583A9B: colored paint/chip particle (kind 64).
void* __cdecl emit_paint_chip_particle_00583a40(
    const float* pos, std::uint32_t color_rgba) {
    using namespace particle_runtime_detail;
    if (!pos || !std::isfinite(pos[0]) || !std::isfinite(pos[1]) || !std::isfinite(pos[2]))
        return nullptr;
    void* raw_node = nullptr;
    auto* const pool = reinterpret_cast<ModelRenderParticlePool*>(core::track_object_free_00d6a5d8);
    if (pool->allocate_00582320(&raw_node, 1u) == 0u || !raw_node)
        return nullptr;
    auto* const node = static_cast<Byte*>(raw_node);
    wr<float>(node, 0x2cu, pos[0]);
    wr<float>(node, 0x30u, pos[1]);
    wr<float>(node, 0x34u, pos[2]);
    wr<Word>(node, 0x28u, 0x40u); // kind 64
    wr<Word>(node, 0x18u, color_rgba);
    wr<float>(node, 0x14u, 1.0f);
    wr<Word>(node, 0x1cu, 10u);
    wr<Word>(node, 0x00u, 0x447a0000u);
    return raw_node;
}

// Stock NR2003.exe 00582690..00582F16: build per-kind particle sprite lists.
void __cdecl build_primary_particle_render_lists_00582690() {
    using namespace particle_runtime_detail;

    // Clear the 7 bucket heads (00D7733C..00D77354) and sprite cursor (00D77358).
    for (Word addr = 0x00d7733cu; addr <= 0x00d77358u; addr += 4u)
        wr<Word>(main_cell(addr), 0u, 0u);

    // Ensure the 255 sprite objects at 00D6A1C8 are allocated.
    if (core::session_renderer_resources_00d6a1c8[0] == nullptr) {
        core::begin_session_resources_00583170();
        if (core::session_renderer_resources_00d6a1c8[0] == nullptr)
            return;
    }

    const Word emit_flags = particle_emission_flags_00583150();

    if ((nr::physics::check_default_model_00502460() & 0xff) == 0) {
        // Live path (005826D6..00582877).
        particle_forward_flag_0075012e = 1u;
        void* const live_scene = rd<void*>(main_cell(0x00c72160u), 0u);
        if (live_scene) {
            auto* const svt = rd<void* const*>(live_scene, 0u);
            if (svt && svt[0x64 / 4]) {
                reinterpret_cast<void(__fastcall*)(void*)>(svt[0x64 / 4])(live_scene);
            }
        }

        auto* node = rd<Byte*>(core::track_object_head_00d6a5e0, 0u);
        while (node != nullptr) {
            const Word kind = rd<Word>(node, 0x28u);
            if ((kind & emit_flags) != 0u) {
                void** const bucket = bucket_for_kind(kind);
                Byte* const sprite = bucket ? alloc_particle_sprite(bucket) : nullptr;
                if (sprite) {
                    switch (kind) {
                    case 1u:
                    case 2u:
                    case 16u: {
                        const auto alpha_i = static_cast<std::int32_t>(rd<float>(node, 0x10u));
                        sprite[0x28u] = static_cast<Byte>(alpha_i & 0xff);
                        const float radius = rd<float>(node, 0x14u);
                        wr<float>(sprite, 0x20u, (radius < 51.5f) ? radius : 51.5f);
                        break;
                    }
                    case 8u: {
                        sprite[0x29u] = node[0x18u];
                        const float radius = rd<float>(node, 0x14u);
                        wr<float>(sprite, 0x20u, (radius < 3.2875f) ? radius : 3.2875f);
                        break;
                    }
                    case 32u: {
                        wr<float>(sprite, 0x14u, rd<float>(node, 0x2cu) + rd<float>(node, 0x38u));
                        wr<float>(sprite, 0x18u, rd<float>(node, 0x30u) + rd<float>(node, 0x3cu));
                        wr<float>(sprite, 0x1cu, rd<float>(node, 0x34u) + rd<float>(node, 0x40u));
                        break;
                    }
                    case 64u: {
                        const Word col = rd<Word>(node, 0x18u);
                        sprite[0x28u] = static_cast<Byte>((col >> 16u) & 0xffu);
                        sprite[0x29u] = static_cast<Byte>((col >> 8u) & 0xffu);
                        sprite[0x2au] = static_cast<Byte>(col & 0xffu);
                        sprite[0x2bu] = static_cast<Byte>((col >> 24u) & 0xffu);
                        const float radius = rd<float>(node, 0x14u);
                        wr<float>(sprite, 0x20u, (radius < 3.2875f) ? radius : 3.2875f);
                        break;
                    }
                    default:
                        break;
                    }

                    if (kind != 64u) {
                        const auto ticks = rd<std::int32_t>(node, 0x1cu);
                        sprite[0x2au] = (ticks > 255) ? 0xffu : static_cast<Byte>(ticks);
                    }
                    wr<float>(sprite, 0x04u, rd<float>(node, 0x2cu));
                    wr<float>(sprite, 0x08u, rd<float>(node, 0x30u));
                    wr<float>(sprite, 0x0cu, rd<float>(node, 0x34u));
                    wr<float>(sprite, 0x10u, 1.0f);
                }
            }
            node = rd<Byte*>(node, 0xa8u);
        }
        return;
    }

    // Replay path (00582878..00582D78): decode packed replay particle stream at 00D68FD8.
    particle_forward_flag_0075012e = recording_copy_direction_0075012f[0];
    const Word buf_len = rd<Word>(main_cell(0x00d7735cu), 0u);
    if (buf_len < 1u)
        return;

    const Byte* const buf_start = main_cell(0x00d68fd8u);
    const Byte* const buf_end = buf_start + buf_len;
    const std::int32_t total_records = static_cast<std::int32_t>(buf_start[0]);
    if (total_records <= 0)
        return;

    const Byte* p = buf_start + 1u;
    std::int32_t processed = 0;
    float base_pos[3] = {0.0f, 0.0f, 0.0f};

    while (processed < total_records && p < buf_end) {
        const Byte hdr = p[0];
        const Word kind = static_cast<Word>(hdr & 0x7fu);
        const bool is_new = (hdr & 0x80u) != 0u;
        ++processed;

        std::int32_t run_count = 0;
        if (kind == 0x20u) {
            if (p + 18u > buf_end)
                break;
            base_pos[0] = rd<float>(p, 2u);
            base_pos[1] = rd<float>(p, 6u);
            base_pos[2] = rd<float>(p, 10u);
            if ((emit_flags & 0x20u) != 0u) {
                Byte* const sprite = alloc_particle_sprite(bucket_for_kind(0x20u));
                if (sprite) {
                    const Word packed_v = rd<Word>(p, 14u);
                    const float vx = static_cast<float>(sign_extend_12(packed_v)) * 0.01f;
                    const float vy = static_cast<float>(sign_extend_12(packed_v >> 12u)) * 0.01f;
                    const float vz = static_cast<float>(static_cast<std::int8_t>(p[17])) * 0.01f;
                    wr<float>(sprite, 0x04u, base_pos[0]);
                    wr<float>(sprite, 0x08u, base_pos[1]);
                    wr<float>(sprite, 0x0cu, base_pos[2]);
                    wr<float>(sprite, 0x10u, 1.0f);
                    wr<float>(sprite, 0x14u, base_pos[0] + vx);
                    wr<float>(sprite, 0x18u, base_pos[1] + vy);
                    wr<float>(sprite, 0x1cu, base_pos[2] + vz);
                    sprite[0x2au] = is_new ? 0u : 10u;
                }
            }
            run_count = static_cast<std::int32_t>(p[1]);
            p += 18u;
        } else {
            if (p + 16u > buf_end)
                break;
            run_count = static_cast<std::int32_t>(p[15]);
            base_pos[0] = rd<float>(p, 3u);
            base_pos[1] = rd<float>(p, 7u);
            base_pos[2] = rd<float>(p, 11u);
            if ((kind & emit_flags) != 0u) {
                void** const bucket = bucket_for_kind(kind);
                Byte* const sprite = bucket ? alloc_particle_sprite(bucket) : nullptr;
                if (sprite) {
                    sprite[0x28u] = p[1];
                    sprite[0x29u] = p[1];
                    wr<float>(sprite, 0x04u, base_pos[0]);
                    wr<float>(sprite, 0x08u, base_pos[1]);
                    wr<float>(sprite, 0x0cu, base_pos[2]);
                    wr<float>(sprite, 0x10u, 1.0f);
                    sprite[0x2au] = is_new ? 0u : 10u;
                    if (kind == 1u || kind == 2u || kind == 16u) {
                        wr<float>(sprite, 0x20u, static_cast<float>(p[2]) * 0.2f + 0.5f);
                    } else if (kind == 8u) {
                        wr<float>(sprite, 0x20u, static_cast<float>(p[2]) * 0.0125f + 0.1f);
                    } else if (kind == 64u) {
                        const Word b = p[1];
                        const Word col = (((((b & 0xe0u) | 0xffffff00u) << 5u) | (b & 0x1cu)) << 5u | (b & 3u)) << 6u;
                        sprite[0x28u] = static_cast<Byte>((col >> 16u) & 0xffu);
                        sprite[0x29u] = static_cast<Byte>((col >> 8u) & 0xffu);
                        sprite[0x2au] = static_cast<Byte>(col & 0xffu);
                        sprite[0x2bu] = static_cast<Byte>((col >> 24u) & 0xffu);
                        wr<float>(sprite, 0x20u, static_cast<float>(p[2]) * 0.0125f + 0.1f);
                    }
                }
            }
            p += 16u;
        }

        // Delta-encoded follow-up run (00582AD2..00582D67).
        if (run_count > 0) {
            processed += run_count;
            for (std::int32_t r = 0; r < run_count && p < buf_end; ++r) {
                const Byte rhdr = p[0];
                const Word rkind = static_cast<Word>(rhdr & 0x7fu);
                const bool rnew = (rhdr & 0x80u) != 0u;
                if (rkind == 0x20u) {
                    if (p + 9u > buf_end)
                        break;
                    if ((emit_flags & 0x20u) != 0u) {
                        Byte* const sprite = alloc_particle_sprite(bucket_for_kind(0x20u));
                        if (sprite) {
                            const Word dp = rd<Word>(p, 1u);
                            const float px = base_pos[0] + static_cast<float>(sign_extend_12(dp)) * 0.01f;
                            const float py = base_pos[1] + static_cast<float>(sign_extend_12(dp >> 12u)) * 0.01f;
                            const float pz = base_pos[2] + static_cast<float>(static_cast<std::int8_t>(p[4])) * 0.01f;
                            const Word dv = rd<Word>(p, 5u);
                            const float vx = static_cast<float>(sign_extend_12(dv)) * 0.01f;
                            const float vy = static_cast<float>(sign_extend_12(dv >> 12u)) * 0.01f;
                            const float vz = static_cast<float>(static_cast<std::int8_t>(p[8])) * 0.01f;
                            wr<float>(sprite, 0x04u, px);
                            wr<float>(sprite, 0x08u, py);
                            wr<float>(sprite, 0x0cu, pz);
                            wr<float>(sprite, 0x10u, 1.0f);
                            wr<float>(sprite, 0x14u, px + vx);
                            wr<float>(sprite, 0x18u, py + vy);
                            wr<float>(sprite, 0x1cu, pz + vz);
                            sprite[0x2au] = rnew ? 0u : 10u;
                        }
                    }
                    p += 9u;
                } else {
                    if (p + 7u > buf_end)
                        break;
                    if ((rkind & emit_flags) != 0u) {
                        void** const bucket = bucket_for_kind(rkind);
                        Byte* const sprite = bucket ? alloc_particle_sprite(bucket) : nullptr;
                        if (sprite) {
                            sprite[0x28u] = p[1];
                            sprite[0x29u] = p[1];
                            const Word dp = rd<Word>(p, 3u);
                            const float px = base_pos[0] + static_cast<float>(sign_extend_12(dp)) * 0.01f;
                            const float py = base_pos[1] + static_cast<float>(sign_extend_12(dp >> 12u)) * 0.01f;
                            const float pz = base_pos[2] + static_cast<float>(static_cast<std::int8_t>(p[6])) * 0.01f;
                            wr<float>(sprite, 0x04u, px);
                            wr<float>(sprite, 0x08u, py);
                            wr<float>(sprite, 0x0cu, pz);
                            wr<float>(sprite, 0x10u, 1.0f);
                            sprite[0x2au] = rnew ? 0u : 10u;
                            if (rkind == 1u || rkind == 2u || rkind == 16u) {
                                wr<float>(sprite, 0x20u, static_cast<float>(p[2]) * 0.2f + 0.5f);
                            } else if (rkind == 8u) {
                                wr<float>(sprite, 0x20u, static_cast<float>(p[2]) * 0.0125f + 0.1f);
                            } else if (rkind == 64u) {
                                const Word b = p[1];
                                const Word col = (((((b & 0xe0u) | 0xffffff00u) << 5u) | (b & 0x1cu)) << 5u | (b & 3u)) << 6u;
                                sprite[0x28u] = static_cast<Byte>((col >> 16u) & 0xffu);
                                sprite[0x29u] = static_cast<Byte>((col >> 8u) & 0xffu);
                                sprite[0x2au] = static_cast<Byte>(col & 0xffu);
                                sprite[0x2bu] = static_cast<Byte>((col >> 24u) & 0xffu);
                                wr<float>(sprite, 0x20u, static_cast<float>(p[2]) * 0.0125f + 0.1f);
                            }
                        }
                    }
                    p += 7u;
                }
            }
        }
    }
}

// Stock NR2003.exe 00582F80..00583081: submit primary particle sprite lists to IScene.
void __cdecl submit_primary_particle_lists_00582f80(void* live_scene) {
    using namespace particle_runtime_detail;
    if (!live_scene)
        live_scene = rd<void*>(main_cell(0x00c72160u), 0u);
    if (!live_scene)
        return;

    auto* const svt = rd<void* const*>(live_scene, 0u);
    if (!svt)
        return;

    if (svt[0x64 / 4]) {
        reinterpret_cast<void(__fastcall*)(void*)>(svt[0x64 / 4])(live_scene);
    }

    void* const list_white_smoke = rd<void*>(main_cell(0x00d7733cu), 0u);
    void* const list_black_smoke = rd<void*>(main_cell(0x00d77340u), 0u);
    void* const list_dust = rd<void*>(main_cell(0x00d77344u), 0u);
    void* const list_fire = rd<void*>(main_cell(0x00d7734cu), 0u);
    void* const list_sparks = rd<void*>(main_cell(0x00d77350u), 0u);
    void* const list_chips = rd<void*>(main_cell(0x00d77354u), 0u);

    mark_sprite_list_visibility_00583040(list_white_smoke);
    mark_sprite_list_visibility_00583040(list_black_smoke);
    mark_sprite_list_visibility_00583040(list_dust);
    mark_sprite_list_visibility_00583040(list_fire);
    mark_sprite_list_visibility_00583040(list_sparks);

    auto submit_slot = [&](std::size_t vtable_off, void* list_head) {
        if (svt[vtable_off / 4]) {
            reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(
                svt[vtable_off / 4])(live_scene, nullptr, list_head);
        }
    };
    submit_slot(0x48u, list_white_smoke);
    submit_slot(0x4cu, list_black_smoke);
    submit_slot(0x50u, list_dust);
    submit_slot(0x58u, list_fire);
    submit_slot(0x5cu, list_sparks);
    submit_slot(0x60u, list_chips);
}

// Stock NR2003.exe 00585B50..00585B86: tick all 32 secondary 3D debris slots.
void __cdecl update_debris_particles_00585b50() {
    using namespace particle_runtime_detail;
    auto* const used = main_cell(0x00d7cae0u);
    auto* const records = main_cell(0x00d7b7a0u);
    float dt = rd<float>(main_cell(0x00c074c4u), 0u);
    if (!(dt > 0.0f)) {
        const auto rate = task_rate_005f7c50();
        dt = (rate > 0) ? (1.0f / static_cast<float>(rate)) : (1.0f / 36.0f);
    }

    for (unsigned i = 0u; i < 32u; ++i) {
        if (used[i] == 0u)
            continue;
        Byte* const effect = records + i * 0x9au;
        wr<std::int32_t>(effect, 0x8cu, rd<std::int32_t>(effect, 0x8cu) + 1);
        const std::int32_t kind = rd<std::int32_t>(effect, 0u);
        if (kind == 1 || kind == 2) {
            advance_debris_slot_005859a0(effect, dt);
        }
    }
}

// Stock NR2003.exe 005862C0..005866AB: spawn crash debris pieces (type 1).
std::uint32_t __cdecl spawn_crash_debris_005862c0(
    const float* pos, const float* vel, std::uint32_t model_index,
    float dt, float energy) {
    using namespace particle_runtime_detail;
    if (!pos || !vel)
        return 1u;
    if (!std::isfinite(pos[0]) || !std::isfinite(pos[1]) || !std::isfinite(pos[2]) ||
        !std::isfinite(vel[0]) || !std::isfinite(vel[1]) || !std::isfinite(vel[2]) ||
        !std::isfinite(energy) || !std::isfinite(dt))
        return 1u;

    const float vel_len = std::sqrt(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
    if (!std::isfinite(vel_len))
        return 1u;
    const float inv_len = (vel_len > 1.0e-4f) ? (1.0f / vel_len) : 1.0f;

    const float safe_energy = (energy < 0.0f) ? 0.0f : ((energy > 5.0f) ? 5.0f : energy);
    const std::int32_t raw_count = 2 - static_cast<std::int32_t>(safe_energy * -6.0f);
    const std::int32_t count = (raw_count > 32) ? 32 : raw_count;
    auto* const model = static_cast<const Byte*>(core::server_model_interface_00562f70(model_index));
    if (!model || rd<Word>(model, 0x596u) == 0u || count <= 0)
        return 1u;

    const float spread = safe_energy + 0.3f;
    const float spin_scale = safe_energy + 0.2f;
    const std::uint16_t car_bits = static_cast<std::uint16_t>(model_index & 0x7fu);
    const std::uint16_t sub_type = static_cast<std::uint16_t>(model[0x58eu] & 7u);

    auto* const used = main_cell(0x00d7cae0u);
    auto* const dirty = main_cell(0x00d7cb00u);
    auto& first_free = *reinterpret_cast<std::int32_t*>(main_cell(0x00d7cb20u));
    auto* const records = main_cell(0x00d7b7a0u);
    auto& seq_counter = *reinterpret_cast<Word*>(main_cell(0x00d7cb28u));
    auto& part_rr = *reinterpret_cast<std::int32_t*>(main_cell(0x00d7cb30u));

    for (std::int32_t n = 0; n < count; ++n) {
        Byte* effect = nullptr;
        const std::int32_t slot = first_free;
        if (slot >= 0 && slot < 32) {
            used[slot] = 1u;
            dirty[slot] = 1u;
            std::int32_t next_free = slot;
            do {
                ++next_free;
                first_free = next_free;
            } while (next_free < 32 && used[next_free] != 0u);
            effect = records + static_cast<std::size_t>(slot) * 0x9au;
            wr<std::int32_t>(effect, 0x92u, slot);
        } else {
            effect = reuse_debris_slot_005861e0();
        }
        if (!effect)
            continue;

        wr<Word>(effect, 0u, 1u); // type 1 = crash debris
        wr<Word>(effect, 0x96u, seq_counter++);

        ++part_rr;
        if (part_rr >= 16)
            part_rr = 0;
        std::uint16_t meta = rd<std::uint16_t>(effect, 0x90u);
        meta = static_cast<std::uint16_t>((meta & 0xff80u) | car_bits);
        meta = static_cast<std::uint16_t>((meta & 0xc7ffu) | (sub_type << 11u));
        meta = static_cast<std::uint16_t>((meta & 0xf87fu) | ((static_cast<std::uint16_t>(part_rr) & 0xfu) << 7u));
        wr<std::uint16_t>(effect, 0x90u, meta);

        // Position + random [-0.5, 0.5] offset, clamped above track ground.
        wr<float>(effect, 0x04u, pos[0] + static_cast<float>(0.5 - draw_uniform_005f56b0()));
        wr<float>(effect, 0x08u, pos[1] + static_cast<float>(0.5 - draw_uniform_005f56b0()));
        wr<float>(effect, 0x0cu, pos[2] + static_cast<float>(0.5 - draw_uniform_005f56b0()));
        core::write_track_position_005f58d0(effect + 0x34u, effect + 0x04u);
        if (rd<float>(effect, 0x64u) > rd<float>(effect, 0x0cu))
            wr<float>(effect, 0x0cu, rd<float>(effect, 0x64u));

        // Velocity direction with energy-scaled spread.
        float dir[3] = {vel[0], vel[1], vel[2]};
        const float w[3] = {
            1.0f - dir[0] * inv_len,
            1.0f - dir[1] * inv_len,
            1.0f - dir[2] * inv_len,
        };
        for (unsigned i = 0; i < 3u; ++i) {
            dir[i] += static_cast<float>((draw_uniform_005f56b0() - 0.5) * spread * w[i] * vel_len);
        }
        nr::physics::normalize_track_vector_005f6a70(dir);
        const float speed = static_cast<float>(draw_uniform_005f56b0()) * vel_len * 0.75f;
        wr<float>(effect, 0x10u, dir[0] * speed);
        wr<float>(effect, 0x14u, dir[1] * speed);
        float vz = dir[2] * speed;
        if (vz < 0.0f)
            vz = -vz;
        wr<float>(effect, 0x18u, vz);

        // Random orientation and spin.
        wr<float>(effect, 0x1cu, static_cast<float>(draw_uniform_005f56b0() * 6.28000020980835));
        wr<float>(effect, 0x20u, static_cast<float>(draw_uniform_005f56b0() * 6.28000020980835));
        wr<float>(effect, 0x24u, static_cast<float>(draw_uniform_005f56b0() * 6.28000020980835));
        wr<float>(effect, 0x28u, static_cast<float>(draw_uniform_005f56b0() * spin_scale * 15.0));
        wr<float>(effect, 0x2cu, static_cast<float>(draw_uniform_005f56b0() * spin_scale * 5.0));
        wr<float>(effect, 0x30u, static_cast<float>(draw_uniform_005f56b0() * spin_scale * 15.0));
        wr<std::int32_t>(effect, 0x8cu, 0);

        if (dt > 0.0f) {
            const float step_dt = rd<float>(main_cell(0x00c074c4u), 0u) * dt;
            if (step_dt > 0.0f)
                advance_debris_slot_005859a0(effect, step_dt);
        }
    }
    return 1u;
}

// Stock NR2003.exe 00585B90..00585D96 + 005850D0: attach active 3D debris to IScene.
std::int32_t __cdecl attach_debris_to_scene_00585b90(
    void* live_scene, void** out_attached, std::int32_t max_attached) {
    using namespace particle_runtime_detail;
    if (!live_scene || !out_attached || max_attached <= 0)
        return 0;

    auto* const svt = rd<void* const*>(live_scene, 0u);
    if (!svt || !svt[0x34 / 4])
        return 0;

    auto* const rec_marks = main_cell(0x00d7b770u);
    auto* const rec_used = main_cell(0x00d7b750u);
    auto* const rec_pool = main_cell(0x00d77610u);
    auto& rec_free = *reinterpret_cast<std::int32_t*>(main_cell(0x00d7b790u));
    std::memset(rec_marks, 0, 32u);
    wr<Word>(main_cell(0x00d7cb2cu), 0u, 0u);

    auto sweep_unmarked = [&]() {
        for (std::int32_t i = 0; i < 32; ++i) {
            if (rec_marks[i] == 0u) {
                if (rec_used[i] != 0u) {
                    auto* const rec = reinterpret_cast<core::SessionModelRecord*>(
                        rec_pool + static_cast<std::size_t>(i) * 0x20au);
                    core::release_session_model_record_00584de0(rec);
                }
                rec_used[i] = 0u;
                if (rec_free > i)
                    rec_free = i;
            }
        }
    };

    if ((debris_flags_00750138 & 1u) == 0u) {
        sweep_unmarked();
        return 0;
    }

    auto* const sim_used = main_cell(0x00d7cae0u);
    auto* const sim_pool = main_cell(0x00d7b7a0u);
    for (std::int32_t i = 0; i < 32; ++i) {
        if (sim_used[i] != 0u)
            rec_marks[i] = 1u;
    }
    sweep_unmarked();

    const bool replay_active =
        (core::game_background_phase_0055a5a0() == 1) ||
        ((nr::physics::check_default_model_00502460() & 0xff) != 0);
    Byte* const class_bank = main_cell(0x008726f8u);

    std::int32_t attached_count = 0;
    for (std::int32_t i = 0; i < 32 && attached_count < max_attached; ++i) {
        if (sim_used[i] == 0u)
            continue;
        Byte* const effect = sim_pool + static_cast<std::size_t>(i) * 0x9au;
        const Word kind = rd<Word>(effect, 0u);
        if (kind != 1u && kind != 2u)
            continue;

        Byte* const rec = rec_pool + static_cast<std::size_t>(i) * 0x20au;
        const Word seq = rd<Word>(effect, 0x96u);
        const std::uint16_t meta = rd<std::uint16_t>(effect, 0x90u);
        const Word car_idx = static_cast<Word>(meta & 0x7fu);

        void* drv = rd<void*>(rec, 0x18u);
        void* root_xf = rd<void*>(rec, 0x1cu);
        if (rec_used[i] == 0u || rd<Word>(rec, 0x20u) != seq || !drv) {
            if (drv) {
                auto* const dvt = rd<void* const*>(drv, 0u);
                if (dvt && dvt[0x0c / 4]) {
                    reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(
                        dvt[0x0c / 4])(drv, nullptr, nullptr);
                }
                if (dvt && dvt[1])
                    reinterpret_cast<void(__fastcall*)(void*)>(dvt[1])(drv);
                drv = nullptr;
                root_xf = nullptr;
                wr<void*>(rec, 0x18u, nullptr);
                wr<void*>(rec, 0x1cu, nullptr);
            }
            if (car_idx < 48u) {
                const Byte* const car_row = client_model_records_00c72730 + car_idx * 0xceu;
                void* const tmpl = rd<void*>(car_row, 0xbau);
                if (tmpl) {
                    auto* const tvt = rd<void* const*>(tmpl, 0u);
                    if (tvt && tvt[0x08 / 4]) {
                        void* cloned = nullptr;
                        reinterpret_cast<Word(__fastcall*)(void*, void*, void**)>(
                            tvt[0x08 / 4])(tmpl, nullptr, &cloned);
                        drv = cloned;
                    }
                    if (drv) {
                        auto* const dvt = rd<void* const*>(drv, 0u);
                        if (dvt && dvt[0x1c / 4]) {
                            reinterpret_cast<Word(__fastcall*)(void*, void*, const char*, void**)>(
                                dvt[0x1c / 4])(drv, nullptr, nullptr, &root_xf);
                        }
                    }
                }
            }
            rec_used[i] = 1u;
            wr<Word>(rec, 0x14u, 2u);
            wr<void*>(rec, 0x18u, drv);
            wr<void*>(rec, 0x1cu, root_xf);
            wr<Word>(rec, 0x20u, seq);
            wr<Word>(rec, 0x24u, kind);
            wr<std::uint16_t>(rec, 0x28u, meta);
            wr<Word>(rec, 0x36u, car_idx);
        }

        if (!drv)
            continue;

        // Stock NR2003.exe 005851E2..00585251: populate debris record's source car
        // paint texture (+0x2e, from 005747B0), car make (+0x32), class view (+0x3a,
        // from 004284F0), and car config (+0x3e) so the stock MODEL_VIEW_PRIMARY
        // pre-draw callback (005867C0 / 005868D0) binds the car's paintjob onto
        // pieces.3do (+0xe8) and selects the right make, kind, and fragment piece.
        void* paint_tex = nullptr;
        void* class_view = nullptr;
        void* car_config = nullptr;
        Word make_idx = 0u;
        if (car_idx < 48u) {
            const Byte* const car_row = client_model_records_00c72730 + car_idx * 0xceu;
            paint_tex = (car_row[3] != 0u && rd<void*>(car_row, 0xc2u) != nullptr)
                            ? rd<void*>(car_row, 0xc2u)
                            : rd<void*>(car_row, 0xbeu);
            const Byte* car_model = replay_active
                ? static_cast<const Byte*>(recorded_model_at_005aa360(car_idx))
                : static_cast<const Byte*>(core::server_model_interface_00562f70(car_idx));
            if (!car_model)
                car_model = static_cast<const Byte*>(core::server_model_interface_00562f70(car_idx));
            if (car_model) {
                const Word class_idx = rd<Word>(car_model, 0x596u);
                if (class_idx < 5u &&
                    rd<void*>(class_bank, ((class_idx * 7u) << 9) + 4u) != nullptr) {
                    class_view = class_bank + ((class_idx * 7u) << 9);
                }
                car_config = rd<void*>(car_model, 0x58au);
                make_idx = rd<Word>(car_model, 0x592u);
            }
        }
        wr<void*>(rec, 0x2eu, paint_tex);
        wr<Word>(rec, 0x32u, make_idx);
        wr<void*>(rec, 0x3au, class_view);
        wr<void*>(rec, 0x3eu, car_config);

        const float dx = rd<float>(effect, 0x04u);
        const float dy = rd<float>(effect, 0x08u);
        const float dz = rd<float>(effect, 0x0cu);
        const float rx = rd<float>(effect, 0x1cu);
        const float ry = rd<float>(effect, 0x20u);
        const float rz = rd<float>(effect, 0x24u);
        if (!std::isfinite(dx) || !std::isfinite(dy) || !std::isfinite(dz) ||
            !std::isfinite(rx) || !std::isfinite(ry) || !std::isfinite(rz)) {
            release_debris_slot_00585970(effect);
            continue;
        }

        if (root_xf) {
            auto* const xvt = rd<void* const*>(root_xf, 0u);
            if (xvt && xvt[0]) {
                reinterpret_cast<void(__fastcall*)(void*, void*, float, float, float)>(
                    xvt[0])(root_xf, nullptr, dx, dy, dz);
            }
            if (xvt && xvt[0x08 / 4]) {
                reinterpret_cast<void(__fastcall*)(void*, void*, float, float, float)>(
                    xvt[0x08 / 4])(root_xf, nullptr, rx, ry, rz);
            }
        }

        auto* const dvt = rd<void* const*>(drv, 0u);
        if (dvt) {
            if (dvt[0x0c / 4] && rd<const void*>(rec, 0u) != nullptr) {
                reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(
                    dvt[0x0c / 4])(drv, nullptr, rec);
            }
            if (dvt[0x10 / 4]) {
                reinterpret_cast<void(__fastcall*)(void*, void*, Word)>(
                    dvt[0x10 / 4])(drv, nullptr, 0u);
            }
        }

        reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(
            svt[0x34 / 4])(live_scene, nullptr, drv);
        out_attached[attached_count++] = drv;
    }

    return attached_count;
}

void __cdecl detach_debris_from_scene(
    void* live_scene, void* const* attached, std::int32_t count) {
    using namespace particle_runtime_detail;
    if (!live_scene || !attached || count <= 0)
        return;
    auto* const svt = rd<void* const*>(live_scene, 0u);
    if (!svt || !svt[0x44 / 4])
        return;
    for (std::int32_t i = 0; i < count; ++i) {
        if (attached[i]) {
            auto* const dvt = rd<void* const*>(attached[i], 0u);
            if (dvt && dvt[0x0c / 4]) {
                reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(
                    dvt[0x0c / 4])(attached[i], nullptr, nullptr);
            }
            reinterpret_cast<void(__fastcall*)(void*, void*, void*)>(
                svt[0x44 / 4])(live_scene, nullptr, attached[i]);
        }
    }
}

} // namespace nr2003::network
