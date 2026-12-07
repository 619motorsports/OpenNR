#include "../platform/msvc_alias.h"
#include "session_collision_helpers.h"
#include "core/game_server_model_updates.h"
#include "core/model_frame_lookups.h"
#include "core/session_model_geometry.h"
#include "physics/damage_update.h"
#include "physics/model_material_force.h"

#include <cstring>
#include <cmath>
#include <cstdint>

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/main_model_render_selection.h"

namespace nr2003::server {
std::uint32_t __cdecl transform_replay_vector_005f6830(float*, const float*, const float*);
}
#else
#include "graphics/main_model_render_update.h"
#include "menus/audio_tick.h"
#endif

#define NORMAL_SOLVER SESSION_MODEL_PROFILE(solve_normal_contact_00575920, solve_normal_contact_00575430)
#define NORMAL_FORCE_SCALE SESSION_MODEL_PROFILE(compute_normal_force_scale_00575890, compute_normal_force_scale_005753a0)
#define NORMAL_TRANSFORM SESSION_MODEL_PROFILE(menus::transform_audio_voice_vector_005f6d20, server::transform_replay_vector_005f6830)
#define NORMAL_DAMAGE_SCALE SESSION_MODEL_PROFILE(nr::physics::get_damage_scale_00547ec0, server::get_damage_scale_005479d0)
#define NORMAL_FRAME_CHANNEL SESSION_MODEL_PROFILE(core::model_frame_channel_00579ec0, server::model_frame_channel_005799d0)
#define NORMAL_MATERIAL_FORCE SESSION_MODEL_PROFILE(nr::physics::solve_material_force_00579f10, server::solve_material_force_00579a20)
#define NORMAL_MATERIAL_RESPONSE SESSION_MODEL_PROFILE(core::model_material_response_00579e50, server::model_material_response_00579960)
#define NORMAL_SELECTED_MODEL SESSION_MODEL_PROFILE(core::selected_server_model_0055ab00, server::selected_model_index_0055a610)
#define NORMAL_BANK_REFRESH SESSION_MODEL_PROFILE(refresh_00577cb0, refresh_005777c0)
#define NORMAL_LOCATE_REGION SESSION_MODEL_PROFILE(locate_model_contact_region_0054a710, locate_model_contact_region_0054a220)
#define NORMAL_REGION_MATERIAL SESSION_MODEL_PROFILE(contact_region_material_00547dd0, contact_region_material_005478e0)
#define NORMAL_QUEUE_CONTACT SESSION_MODEL_PROFILE(queue_model_contact_0054a760, queue_model_contact_0054a270)
#define NORMAL_FRAME_SOURCE SESSION_MODEL_PROFILE(server_bank_counter_00d358f4, server_zero_state_00760000 + 0x5d4964)
#define NORMAL_RENDER_PACKET SESSION_MODEL_PROFILE(model_render_packet_00c7e75c, server_zero_state_00760000 + 0x51d7cc)
#define NORMAL_MODEL_OBJECTS SESSION_MODEL_PROFILE(server_model_objects_00883500, server_zero_state_00760000 + 0x122570)
#define NORMAL_CONTACT_EPSILON SESSION_MODEL_PROFILE(collision_contact_epsilon_006f49d4, collision_contact_epsilon_006f39d4)

namespace nr2003::physics {
using Word = std::uint32_t;
const Word NORMAL_CONTACT_EPSILON = 0x33d6bf95u;

int __cdecl NORMAL_LOCATE_REGION(Word, const void*);
Word __cdecl NORMAL_REGION_MATERIAL(Word);
void __cdecl NORMAL_QUEUE_CONTACT(void*, float, Word, Word, const void*,
    const void*, const void*, const void*, Word, float, void*, const void*);

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
using server::server_zero_state_00760000;
#else
using core::server_bank_counter_00d358f4;
using core::server_model_objects_00883500;
using network::model_render_packet_00c7e75c;
#endif

// Both images use the same immutable bits and operand widths.
constexpr float one_f = 1.0f;                                          // 0x3f800000
constexpr double double_two = 2.0;                                     // 0x4000000000000000
constexpr float half_f = 0.5f;                                         // 0x3f000000
constexpr float zero_f = 0.0f;                                         // 0x00000000
template <class To, class From>
__forceinline To bit_copy(From src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst{};
    std::memcpy(&dst, &src, sizeof(dst));
    return dst;
}
constexpr float angle_bias_f = 0.1f;            // 0x3dcccccdu
constexpr float angle_limit_f = 0.9f;           // 0x3f666666u
constexpr float negative_slop_f = -0.01f;       // 0xbc23d70au
constexpr float contact_clip_f = 10000.0f;                             // 0x461c4000
constexpr std::uint8_t normal_material_enabled[20] = {1, 1, 1, 1, 1};
constexpr float force_numerator_f = 180000.0f;                         // 0x482fc800
constexpr float force_offset_f = 120000.0f;                            // 0x47ea6000
constexpr float force_threshold_f = 60000.0f;                          // 0x476a6000
constexpr float angle_ratio_f = 50.0f / 3.0f;   // 0x41855555u
constexpr float angle_boundary_f = 0.96f;       // 0x3f75c28fu

inline float read_f32(const std::uint8_t* base, std::size_t offset) {
    return *reinterpret_cast<const float*>(base + offset);
}

inline float* ptr_f32(std::uint8_t* base, std::size_t offset) {
    return reinterpret_cast<float*>(base + offset);
}

inline const float* cptr_f32(const std::uint8_t* base, std::size_t offset) {
    return reinterpret_cast<const float*>(base + offset);
}

inline Word read_u32(const std::uint8_t* base, std::size_t offset) {
    return *reinterpret_cast<const Word*>(base + offset);
}

inline std::int32_t read_i32(const std::uint8_t* base, std::size_t offset) {
    return *reinterpret_cast<const std::int32_t*>(base + offset);
}

inline std::uint8_t* read_ptr(const std::uint8_t* base, std::size_t offset) {
    return *reinterpret_cast<std::uint8_t* const*>(base + offset);
}

inline void refresh_collision_bank(void* bank) {
    reinterpret_cast<SESSION_MODEL_NAMESPACE::ServerBankModel*>(bank)->NORMAL_BANK_REFRESH();
}

// Main 00575890 / Server 005753A0: computes the projected damage scale (originally returned in ST0).
double __fastcall NORMAL_FORCE_SCALE(void* self_ptr, void* /*edx*/,
    const float* /*normal*/, const float* force_vec, float /*penetration*/, Word invert_flag) {
    const auto* self = reinterpret_cast<const std::uint8_t*>(self_ptr);
    const std::uint8_t* body = read_ptr(self, 0x04);

    float transformed[3];
    NORMAL_TRANSFORM(transformed, cptr_f32(body, 0xf0), cptr_f32(self, 0x14));

    const float dot = static_cast<float>(
        static_cast<double>(transformed[2]) * force_vec[2] +
        static_cast<double>(transformed[1]) * force_vec[1] +
        static_cast<double>(transformed[0]) * force_vec[0]);

    double projected = static_cast<double>(NORMAL_DAMAGE_SCALE()) *
        static_cast<double>(read_f32(self, 0x20)) *
        static_cast<double>(dot);
    if ((invert_flag & 0xffu) == 0u) {
        projected = -projected;
    }

    const float current_scale = read_f32(self, 0x3c);
    if (projected < static_cast<double>(force_threshold_f)) {
        return static_cast<double>(current_scale);
    }

    const double next_scale = static_cast<double>(one_f) -
        static_cast<double>(force_numerator_f) / (projected + static_cast<double>(force_offset_f));
    if (next_scale < static_cast<double>(current_scale)) {
        return static_cast<double>(current_scale);
    }
    return next_scale;
}

} // namespace

// Main 00575920 / Server 00575430: resolve the frame, solve, and queue the contact.
void __fastcall NORMAL_SOLVER(void* self_ptr, void* /*edx*/,
    Word other_contact_word, Word surface_word, Word local_point_word,
    Word penetration_word, Word ref_point_word) {
    auto* surface = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(surface_word));
    if ((read_u32(surface, 0x04) & 0x40000000u) != 0u) {
        return;
    }

    auto* self = reinterpret_cast<std::uint8_t*>(self_ptr);
    auto* other_contact = reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(other_contact_word));
    const auto* local_point = reinterpret_cast<const float*>(static_cast<std::uintptr_t>(local_point_word));
    const float penetration = bit_copy<float>(penetration_word);
    auto* ref_point = reinterpret_cast<float*>(static_cast<std::uintptr_t>(ref_point_word));

    const std::uint8_t* frame_source = *reinterpret_cast<std::uint8_t* const*>(NORMAL_FRAME_SOURCE);
    float world_point[3];
    NORMAL_TRANSFORM(world_point, cptr_f32(frame_source, 0x00), local_point);

    const float* frame_origin = cptr_f32(frame_source, 0x24);
    world_point[0] += frame_origin[0];
    world_point[1] += frame_origin[1];
    world_point[2] += frame_origin[2];

    float delta_world[3] = {
        world_point[0] - ref_point[0],
        world_point[1] - ref_point[1],
        world_point[2] - ref_point[2],
    };

    std::uint8_t* self_body = read_ptr(self, 0x04);
    const float* self_omega = cptr_f32(self_body, 0x124);
    float vel[3] = {
        local_point[2] * self_omega[1] - local_point[1] * self_omega[2],
        local_point[0] * self_omega[2] - self_omega[0] * local_point[2],
        self_omega[0] * local_point[1] - local_point[0] * self_omega[1],
    };
    NORMAL_TRANSFORM(vel, cptr_f32(self_body, 0xf0), vel);

    const float* self_lin_vel = cptr_f32(self_body, 0xa4);
    vel[0] += self_lin_vel[0];
    vel[1] += self_lin_vel[1];
    vel[2] += self_lin_vel[2];

    float lever_arm[3];
    NORMAL_TRANSFORM(lever_arm, cptr_f32(self_body, 0xf0), local_point);

    std::uint8_t* other_body = read_ptr(other_contact, 0x04);
    float rel_pos[3];
    float r_other[3] = {0.0f, 0.0f, 0.0f};
    if (other_body != nullptr) {
        NORMAL_TRANSFORM(rel_pos, cptr_f32(other_body, 0xf0), delta_world);

        float other_omega_world[3];
        NORMAL_TRANSFORM(other_omega_world, cptr_f32(other_body, 0xf0), cptr_f32(other_body, 0x124));

        const float* self_pos = cptr_f32(self_body, 0x98);
        const float* other_pos = cptr_f32(other_body, 0x98);
        r_other[0] = (self_pos[0] - other_pos[0]) + lever_arm[0];
        r_other[1] = (self_pos[1] - other_pos[1]) + lever_arm[1];
        r_other[2] = (self_pos[2] - other_pos[2]) + lever_arm[2];

        const float* other_lin_vel = cptr_f32(other_body, 0xa4);
        const float other_vel[3] = {
            (other_omega_world[1] * r_other[2] - other_omega_world[2] * r_other[1]) + other_lin_vel[0],
            (other_omega_world[2] * r_other[0] - r_other[2] * other_omega_world[0]) + other_lin_vel[1],
            (r_other[1] * other_omega_world[0] - other_omega_world[1] * r_other[0]) + other_lin_vel[2],
        };
        vel[0] -= other_vel[0];
        vel[1] -= other_vel[1];
        vel[2] -= other_vel[2];
    } else {
        rel_pos[0] = delta_world[0];
        rel_pos[1] = delta_world[1];
        rel_pos[2] = delta_world[2];
    }

    using GetSurfaceNormalFn = const float* (__thiscall*)(void*, void*);
    auto* vtable = *reinterpret_cast<void* const* const*>(surface);
    const auto get_normal = reinterpret_cast<GetSurfaceNormalFn>(vtable[3]);
    const float* normal = get_normal(surface, other_body);

    const float contact_eps = bit_copy<float>(NORMAL_CONTACT_EPSILON);

    const float normal_vel = static_cast<float>(
        static_cast<double>(vel[1]) * normal[1] +
        static_cast<double>(vel[2]) * normal[2] +
        static_cast<double>(vel[0]) * normal[0]);

    float tang_vel[3] = {
        vel[0] - normal_vel * normal[0],
        vel[1] - normal_vel * normal[1],
        static_cast<float>(static_cast<double>(vel[2]) - static_cast<double>(normal_vel) * normal[2]),
    };
    double tang_vel_z = static_cast<double>(vel[2]) - static_cast<double>(normal_vel) * normal[2];
    float tang_vel_mag = static_cast<float>(std::sqrt(
        static_cast<double>(tang_vel[0]) * tang_vel[0] +
        tang_vel_z * tang_vel_z +
        static_cast<double>(tang_vel[1]) * tang_vel[1]));
    if (tang_vel_mag > contact_eps) {
        const double inv_mag = static_cast<double>(one_f) / static_cast<double>(tang_vel_mag);
        tang_vel[0] = static_cast<float>(static_cast<double>(tang_vel[0]) * inv_mag);
        tang_vel[1] = static_cast<float>(static_cast<double>(tang_vel[1]) * inv_mag);
        tang_vel[2] = static_cast<float>(tang_vel_z * inv_mag);
    } else {
        tang_vel[0] = 0.0f;
        tang_vel[1] = 0.0f;
        tang_vel[2] = 0.0f;
        tang_vel_mag = 0.0f;
    }

    const double dot_pos =
        static_cast<double>(rel_pos[2]) * normal[2] +
        static_cast<double>(rel_pos[1]) * normal[1] +
        static_cast<double>(rel_pos[0]) * normal[0];
    const float proj_pos[3] = {
        static_cast<float>(dot_pos * normal[0]),
        static_cast<float>(dot_pos * normal[1]),
        static_cast<float>(dot_pos * normal[2]),
    };
    const double slip_x = static_cast<double>(rel_pos[0]) - proj_pos[0];
    float slip_y = rel_pos[1] - proj_pos[1];
    const double slip_z = static_cast<double>(rel_pos[2]) - proj_pos[2];
    float slip_mag = static_cast<float>(std::sqrt(
        slip_x * slip_x + slip_z * slip_z + static_cast<double>(slip_y) * slip_y));
    float slip_dir[3];
    if (slip_mag > contact_eps) {
        const double inv_slip = static_cast<double>(one_f) / static_cast<double>(slip_mag);
        slip_dir[0] = static_cast<float>(inv_slip * slip_x);
        slip_dir[1] = static_cast<float>(static_cast<double>(slip_y) * inv_slip);
        slip_dir[2] = static_cast<float>(slip_z * inv_slip);
    } else {
        slip_dir[0] = 0.0f;
        slip_dir[1] = 0.0f;
        slip_dir[2] = 0.0f;
        slip_mag = 0.0f;
    }

    self_body = read_ptr(self, 0x04);
    float stiffness_scale = read_f32(self_body, 0x1ac);
    other_body = read_ptr(other_contact, 0x04);
    if (other_body != nullptr) {
        stiffness_scale *= read_f32(other_body, 0x1ac);
    }

    const Word surface_mat = read_u32(surface, 0x04) & 0x3fffffffu;
    const Word self_mat = read_u32(self, 0x10);
    float channel_val = NORMAL_FRAME_CHANNEL(self_mat, surface_mat);

    double penetration_scale = static_cast<double>(one_f);
    if (self_mat == 0x11u && normal_material_enabled[surface_mat] != 0u) {
        const float ratio = static_cast<float>(
            (static_cast<double>(read_f32(self, 0x2c)) - local_point[2]) / read_f32(self, 0x30));
        if (ratio > angle_limit_f) {
            if (ratio > angle_boundary_f) {
                penetration_scale = std::sqrt(static_cast<double>(tang_vel_mag)) * half_f + one_f;
                channel_val = static_cast<float>((static_cast<double>(angle_bias_f) / penetration_scale) * channel_val);
            } else {
                const float t = (angle_boundary_f - ratio) * angle_ratio_f;
                penetration_scale = std::sqrt(static_cast<double>(tang_vel_mag)) *
                    (static_cast<double>(one_f) - t) * half_f + one_f;
                channel_val = static_cast<float>(
                    ((static_cast<double>(t) * angle_limit_f + angle_bias_f) / penetration_scale) * channel_val);
            }
        }
    }

    const float scaled_penetration = static_cast<float>(penetration_scale * penetration);
    float force_vec[3];
    float out_param_20 = 0.0f;
    float out_param_1c = 0.0f;
    const float material_force = static_cast<float>(NORMAL_MATERIAL_FORCE(
        force_vec, &out_param_20, &out_param_1c,
        self_mat, surface_mat, channel_val,
        normal, tang_vel, slip_dir,
        normal_vel, tang_vel_mag, bit_copy<Word>(scaled_penetration),
        slip_mag, stiffness_scale));

    if (slip_mag > out_param_1c) {
        const double clip_ratio = static_cast<double>(out_param_1c) / static_cast<double>(slip_mag);
        delta_world[0] = static_cast<float>(static_cast<double>(delta_world[0]) * clip_ratio);
        delta_world[1] = static_cast<float>(static_cast<double>(delta_world[1]) * clip_ratio);
        delta_world[2] = static_cast<float>(static_cast<double>(delta_world[2]) * clip_ratio);
        ref_point[0] = world_point[0] - delta_world[0];
        ref_point[1] = world_point[1] - delta_world[1];
        ref_point[2] = world_point[2] - delta_world[2];
    }

    const double mat_response = NORMAL_MATERIAL_RESPONSE(read_u32(surface, 0x04) & 0x3fffffffu);
    float response_force[3] = {
        static_cast<float>(static_cast<double>(force_vec[0]) * mat_response),
        static_cast<float>(static_cast<double>(force_vec[1]) * mat_response),
        static_cast<float>(static_cast<double>(force_vec[2]) * mat_response),
    };

    if (static_cast<double>(NORMAL_DAMAGE_SCALE()) > static_cast<double>(zero_f) &&
        penetration < negative_slop_f) {
        const double resp_mag = std::sqrt(
            static_cast<double>(response_force[0]) * response_force[0] +
            static_cast<double>(response_force[2]) * response_force[2] +
            static_cast<double>(response_force[1]) * response_force[1]);
        if (resp_mag > static_cast<double>(force_threshold_f)) {
            if (read_f32(self, 0x38) > zero_f) {
                const double scale = NORMAL_FORCE_SCALE(self, nullptr, normal, response_force, penetration, 0u);
                const float prev_scale = read_f32(self, 0x3c);
                if (scale != static_cast<double>(prev_scale)) {
                    const float new_scale = static_cast<float>((scale + prev_scale) * half_f);
                    *ptr_f32(self, 0x3c) = new_scale;
                    const double factor = static_cast<double>(one_f) -
                        static_cast<double>(new_scale) * read_f32(self, 0x20) * read_f32(self, 0x38);
                    *ptr_f32(self, 0x24) = static_cast<float>(factor * read_f32(self, 0x14));
                    *ptr_f32(self, 0x28) = static_cast<float>(factor * read_f32(self, 0x18));
                    *ptr_f32(self, 0x2c) = static_cast<float>(factor * read_f32(self, 0x1c));

                    const std::int32_t model_idx = read_i32(read_ptr(self, 0x04), 0x1a4);
                    void* bank = (model_idx == static_cast<std::int32_t>(NORMAL_SELECTED_MODEL()))
                        ? *reinterpret_cast<void* const*>(NORMAL_RENDER_PACKET)
                        : reinterpret_cast<void* const*>(NORMAL_MODEL_OBJECTS)[model_idx];
                    refresh_collision_bank(bank);
                }
            }

            other_body = read_ptr(other_contact, 0x04);
            if (other_body != nullptr) {
                const std::int32_t other_idx = read_i32(other_body, 0x1a4);
                if (other_idx >= 0) {
                    void* other_bank = (other_idx == static_cast<std::int32_t>(NORMAL_SELECTED_MODEL()))
                        ? *reinterpret_cast<void* const*>(NORMAL_RENDER_PACKET)
                        : reinterpret_cast<void* const*>(NORMAL_MODEL_OBJECTS)[other_idx];
                    if (other_bank != nullptr) {
                        const int region = NORMAL_LOCATE_REGION(static_cast<Word>(other_idx), world_point);
                        if (region != -1) {
                            const Word mat = NORMAL_REGION_MATERIAL(static_cast<Word>(region));
                            if (static_cast<int>(mat) != -1) {
                                auto* other_node = *reinterpret_cast<std::uint8_t**>(
                                    reinterpret_cast<std::uint8_t*>(other_bank) + mat * 4u + 0x28u);
                                const double other_scale = NORMAL_FORCE_SCALE(
                                    other_node, nullptr, normal, response_force, penetration, 1u);
                                const float prev_other = read_f32(other_node, 0x3c);
                                if (other_scale != static_cast<double>(prev_other)) {
                                    const float new_scale = static_cast<float>((other_scale + prev_other) * half_f);
                                    *ptr_f32(other_node, 0x3c) = new_scale;
                                    const double factor = static_cast<double>(one_f) -
                                        static_cast<double>(new_scale) *
                                        (static_cast<double>(read_f32(other_node, 0x38)) * read_f32(other_node, 0x20));
                                    *ptr_f32(other_node, 0x24) = static_cast<float>(factor * read_f32(other_node, 0x14));
                                    *ptr_f32(other_node, 0x28) = static_cast<float>(factor * read_f32(other_node, 0x18));
                                    *ptr_f32(other_node, 0x2c) = static_cast<float>(factor * read_f32(other_node, 0x1c));
                                    refresh_collision_bank(other_bank);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    const Word final_surface_mat = read_u32(surface, 0x04) & 0x3fffffffu;
    const double scaled_material_force =
        static_cast<double>(NORMAL_MATERIAL_RESPONSE(final_surface_mat)) * material_force;
    self_body = read_ptr(self, 0x04);
    const float* self_vel_ptr = cptr_f32(self_body, 0xa4);

    const bool should_queue =
        (material_force > zero_f &&
            (std::fabs(static_cast<double>(normal_vel)) > double_two ||
             std::fabs(static_cast<double>(tang_vel_mag)) > double_two)) ||
        (scaled_material_force > static_cast<double>(contact_clip_f));

    if (should_queue) {
        const float* contact_pos = world_point;
        if (read_ptr(other_contact, 0x04) != nullptr) {
            const float* self_pos = cptr_f32(self_body, 0x98);
            response_force[0] = self_pos[0] + lever_arm[0];
            response_force[1] = self_pos[1] + lever_arm[1];
            response_force[2] = self_pos[2] + lever_arm[2];
            contact_pos = response_force;
        }

        std::uint8_t* queue_other = read_ptr(other_contact, 0x04);
        if (queue_other == nullptr || read_i32(queue_other, 0x1a4) < 0) {
            queue_other = nullptr;
        }

        NORMAL_QUEUE_CONTACT(
            self,
            material_force,
            read_u32(self, 0x10),
            read_u32(surface, 0x04) & 0x3fffffffu,
            contact_pos,
            local_point,
            world_point,
            self_vel_ptr,
            bit_copy<Word>(normal_vel),
            tang_vel_mag,
            queue_other,
            normal);
    }

    self_body = read_ptr(self, 0x04);
    if (read_u32(self_body, 0x1a0) != 0u || (read_u32(surface, 0x04) & 0x3fffffffu) < 0x11u) {
        float* self_force = ptr_f32(self_body, 0x160);
        self_force[0] += force_vec[0];
        self_force[1] += force_vec[1];
        self_force[2] += force_vec[2];

        const float torque[3] = {
            lever_arm[1] * force_vec[2] - lever_arm[2] * force_vec[1],
            lever_arm[2] * force_vec[0] - force_vec[2] * lever_arm[0],
            force_vec[1] * lever_arm[0] - lever_arm[1] * force_vec[0],
        };
        float* self_torque = ptr_f32(read_ptr(self, 0x04), 0x16c);
        self_torque[0] += torque[0];
        self_torque[1] += torque[1];
        self_torque[2] += torque[2];
    }

    other_body = read_ptr(other_contact, 0x04);
    if (other_body != nullptr && read_u32(other_body, 0x1a0) != 0u) {
        float* other_force = ptr_f32(other_body, 0x160);
        other_force[0] -= force_vec[0];
        other_force[1] -= force_vec[1];
        other_force[2] -= force_vec[2];

        const float other_torque[3] = {
            force_vec[2] * r_other[1] - force_vec[1] * r_other[2],
            r_other[2] * force_vec[0] - force_vec[2] * r_other[0],
            force_vec[1] * r_other[0] - r_other[1] * force_vec[0],
        };
        float* other_torque_accum = ptr_f32(read_ptr(other_contact, 0x04), 0x16c);
        other_torque_accum[0] -= other_torque[0];
        other_torque_accum[1] -= other_torque[1];
        other_torque_accum[2] -= other_torque[2];
    }
}

} // namespace nr2003::physics
