#include "../platform/msvc_alias.h"
#include "core/model_frame_lookups.h"
#include "core/session_model_geometry.h"
#include "physics/session_collision_contacts.h"
#include "physics/session_collision_helpers.h"
#include "physics/model_material_force.h"

#include <cstring>
#include <cmath>
#include <cstddef>
#include <cstdint>

#if defined(NR2003_SERVER_FOREGROUND)
#include "menus/audio_backend_dispatch.h"

namespace nr2003::server {
bool __cdecl in_server_005f83a0();
std::uint32_t __cdecl transform_replay_vector_005f6830(float*, const float*, const float*);
}
#else
#include "core/game_server_session_transition.h"
#include "core/game_server_track_step.h"
#include "core/task_scheduler.h"
#include "menus/audio_buffer_layout.h"
#include "menus/audio_tick.h"
#include "physics/model_damage_totals.h"
#include "physics/track_coordinates.h"
#endif

#define VARIANT_B_FRAME_SOURCE SESSION_MODEL_PROFILE(core::server_bank_counter_00d358f4, server_zero_state_00760000 + 0x5d4964)
#define VARIANT_B_TRANSFORM SESSION_MODEL_PROFILE(menus::transform_audio_voice_vector_005f6d20, server::transform_replay_vector_005f6830)
#define VARIANT_B_FRAME_CHANNEL SESSION_MODEL_PROFILE(core::model_frame_channel_00579ec0, server::model_frame_channel_005799d0)
#define VARIANT_B_IN_SERVER SESSION_MODEL_PROFILE(core::in_server_005f8890, server::in_server_005f83a0)
#define VARIANT_B_GET_MODEL_RECORD SESSION_MODEL_PROFILE(nr::physics::get_model_record_004f5970, get_contact_model_004f5480)
#define VARIANT_B_MATERIAL_FORCE SESSION_MODEL_PROFILE(nr::physics::solve_material_force_00579f10, server::solve_material_force_00579a20)
#define VARIANT_B_MATERIAL_RESPONSE SESSION_MODEL_PROFILE(core::model_material_response_00579e50, server::model_material_response_00579960)
#define VARIANT_B_QUEUE_CONTACT SESSION_MODEL_PROFILE(queue_model_contact_0054a760, queue_model_contact_0054a270)
#define VARIANT_B_CONTACT_EPSILON SESSION_MODEL_PROFILE(collision_contact_epsilon_006f49d4, collision_contact_epsilon_006f39d4)
#define VARIANT_B_ONE SESSION_MODEL_PROFILE(nr::physics::track_one_006e97d8, one)
#define VARIANT_B_ZERO SESSION_MODEL_PROFILE(nr::physics::track_zero_006ea454, zero)
#define VARIANT_B_DOUBLE_TWO SESSION_MODEL_PROFILE(core::controller_step_constant_006e9830, double_two)
#define VARIANT_B_CONTACT_CLIP SESSION_MODEL_PROFILE(menus::audio_pan_scale_006f5214, contact_clip)

namespace nr2003::physics {
using Word = std::uint32_t;
namespace {
template <class T>
__forceinline T& field(void* base, std::ptrdiff_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

template <class T>
__forceinline const T& field(const void* base, std::ptrdiff_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const std::uint8_t*>(base) + offset);
}

template <class To, class From>
__forceinline To bit_copy(From src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst{};
    std::memcpy(&dst, &src, sizeof(dst));
    return dst;
}
__forceinline float as_float(float value) { return value; }
__forceinline float as_float(Word bits) { return bit_copy<float>(bits); }

__forceinline double as_double(std::uint64_t bits) { return bit_copy<double>(bits); }
__forceinline double as_double(const std::uint8_t* ptr) {
    return *reinterpret_cast<const double*>(ptr);
}

// Private B operands: Main 006F60F8/FC, Server 006F50F8/FC.
const Word variant_scale = 0xc3043d7bu;
const Word variant_cutoff = 0xb89e962du;

#if defined(NR2003_SERVER_FOREGROUND)
using server::server_zero_state_00760000;
using server::transform_replay_vector_005f6830;
using server::model_material_response_00579960;
using menus::transform_listener_vector_005f6dc0;

// Immutable material and FP constants. The operands retain their native widths.
const Word one = 0x3f800000u;
const std::uint64_t double_two = 0x4000000000000000ull;
const Word zero = 0x00000000u;
const Word quarter = 0x3e800000u;
const Word contact_clip = 0x461c4000u;
const Word spring_clip = 0x47435000u;

// Server 004F5480.
std::uint8_t* __cdecl get_contact_model_004f5480(int index) {
    return server_zero_state_00760000 + 0x36baa0 + static_cast<std::ptrdiff_t>(index) * 0x2214;
}

// Server 005B9820.
void __cdecl dispatch_variant_callback_005b9820(Word callback) {
    reinterpret_cast<void(__cdecl*)()>(callback)();
}

// Server 0055DCF0: marshal the spring state, invoke the installed model evaluator, and read its output.
float __cdecl solve_variant_model_0055dcf0(
    float* out_force, Word param_4a74b4, float* out_pos, const float* in_vel,
    void* contact_state, std::uint32_t slot_index,
    float plane_nx, float plane_ny, float plane_nz, float plane_d, Word material_id) {
    auto* state = server_zero_state_00760000;
    field<Word>(state, 0x4a7690) = field<Word>(contact_state, 0x0c);
    field<Word>(state, 0x4a72fc) = field<Word>(contact_state, 0x10);
    field<Word>(state, 0x4a74b4) = param_4a74b4;

    const std::size_t record_off = static_cast<std::size_t>(slot_index) * 0xa39u;
    field<Word>(state, 0x492d50 + record_off) = material_id;

    float* eval_nx = field<float*>(state, 0x4a7698);
    const Word jit_fn = field<Word>(state, 0x723c00 + static_cast<std::size_t>(slot_index) * 4u);
    if (!eval_nx || !jit_fn) {
        if (out_force) {
            out_force[0] = 0.0f;
            out_force[1] = 0.0f;
            out_force[2] = 0.0f;
        }
        if (out_pos) {
            out_pos[0] = 0.0f;
            out_pos[1] = 0.0f;
            out_pos[2] = 0.0f;
        }
        return 0.0f;
    }

    *eval_nx = plane_nx;
    *field<float*>(state, 0x4a769c) = plane_ny;
    *field<float*>(state, 0x4a76a0) = plane_nz;
    *field<float*>(state, 0x4a75d8) = plane_d;

    const auto* vel_words = reinterpret_cast<const Word*>(in_vel);
    *field<Word*>(state, 0x4a7374) = vel_words[0];
    *field<Word*>(state, 0x4a7378) = vel_words[1];
    *field<Word*>(state, 0x4a737c) = vel_words[2];

    *field<Word*>(state, 0x4a75a8) = field<Word>(contact_state, 0x00);
    *field<Word*>(state, 0x4a75ac) = field<Word>(contact_state, 0x04);
    *field<Word*>(state, 0x4a75b0) = field<Word>(contact_state, 0x08);

    dispatch_variant_callback_005b9820(jit_fn);

    out_force[0] = *field<float*>(state, 0x4a763c);
    out_force[1] = *field<float*>(state, 0x4a7640);
    out_force[2] = *field<float*>(state, 0x4a7644);

    field<Word>(contact_state, 0x0c) = field<Word>(state, 0x4a7690);
    field<Word>(contact_state, 0x10) = field<Word>(state, 0x4a72fc);

    out_pos[0] = *field<float*>(state, 0x4a75c4);
    out_pos[1] = *field<float*>(state, 0x4a75c8);
    out_pos[2] = *field<float*>(state, 0x4a75cc);

    const Word mode = field<Word>(state, 0x4a72f4);
    if (mode == 2u) {
        field<float>(contact_state, 0x00) = out_pos[0];
        field<float>(contact_state, 0x04) = out_pos[1];
        field<float>(contact_state, 0x08) = out_pos[2];
    } else if (mode == 1u) {
        const double dt = field<float>(state, 0x4a7694);
        field<float>(contact_state, 0x00) = static_cast<float>(
            static_cast<double>(out_pos[0]) - dt * (*field<float*>(state, 0x4a7604)));
        field<float>(contact_state, 0x04) = static_cast<float>(
            static_cast<double>(out_pos[1]) - dt * (*field<float*>(state, 0x4a7608)));
        field<float>(contact_state, 0x08) = static_cast<float>(
            static_cast<double>(out_pos[2]) - dt * (*field<float*>(state, 0x4a760c)));
    }

    field<Word>(state, 0x493488 + record_off) = *field<Word*>(state, 0x4a7310);
    field<Word>(state, 0x49348c + record_off) = *field<Word*>(state, 0x4a7314);
    field<Word>(state, 0x493490 + record_off) = *field<Word*>(state, 0x4a7318);
    field<float>(state, 0x49347c + record_off) = out_pos[0];
    field<float>(state, 0x493480 + record_off) = out_pos[1];
    field<float>(state, 0x493484 + record_off) = out_pos[2];

    const float abs_fx = bit_copy<float>(bit_copy<Word>(out_force[0]) & 0x7fffffffu);
    const float abs_fy = bit_copy<float>(bit_copy<Word>(out_force[1]) & 0x7fffffffu);
    return static_cast<float>(
        static_cast<double>(abs_fx) * as_float(quarter) + static_cast<double>(abs_fy));
}
#endif

} // namespace

// Main 005764E0 / Server 00575FF0: resolve the frame and solve the material response.
void __fastcall
SESSION_MODEL_PROFILE(solve_variant_b_contact_005764e0, solve_variant_b_contact_00575ff0)(
    void* self, void*, Word other_obj_word, Word plane_obj_word, Word local_pt_word,
    Word penetration_word, Word contact_anchor_word) {
    auto* plane_obj = reinterpret_cast<void*>(plane_obj_word);
    if ((field<Word>(plane_obj, 0x04) & 0x40000000u) != 0u) {
        return;
    }

    auto* other_obj = reinterpret_cast<void*>(other_obj_word);
    const auto* local_pt = reinterpret_cast<const float*>(local_pt_word);
    auto* contact_anchor = reinterpret_cast<float*>(contact_anchor_word);

    const auto* frame_mat = *reinterpret_cast<const float* const*>(VARIANT_B_FRAME_SOURCE);
    float world_pt_frame[3];
    VARIANT_B_TRANSFORM(world_pt_frame, frame_mat, local_pt);
    world_pt_frame[0] = static_cast<float>(static_cast<double>(frame_mat[9]) + world_pt_frame[0]);
    world_pt_frame[1] = static_cast<float>(static_cast<double>(frame_mat[10]) + world_pt_frame[1]);
    world_pt_frame[2] = static_cast<float>(static_cast<double>(frame_mat[11]) + world_pt_frame[2]);

    float anchor_delta[3];
    anchor_delta[0] = static_cast<float>(static_cast<double>(world_pt_frame[0]) - contact_anchor[0]);
    anchor_delta[1] = static_cast<float>(static_cast<double>(world_pt_frame[1]) - contact_anchor[1]);
    anchor_delta[2] = static_cast<float>(static_cast<double>(world_pt_frame[2]) - contact_anchor[2]);

    auto* self_body = field<std::uint8_t*>(self, 0x04);
    const auto* self_mat = reinterpret_cast<const float*>(self_body + 0xf0);
    const auto* self_omega = reinterpret_cast<const float*>(self_body + 0x124);

    float rel_vel[3];
    rel_vel[0] = static_cast<float>(
        static_cast<double>(local_pt[2]) * self_omega[1] - static_cast<double>(local_pt[1]) * self_omega[2]);
    rel_vel[1] = static_cast<float>(
        static_cast<double>(local_pt[0]) * self_omega[2] - static_cast<double>(self_omega[0]) * local_pt[2]);
    rel_vel[2] = static_cast<float>(
        static_cast<double>(self_omega[0]) * local_pt[1] - static_cast<double>(local_pt[0]) * self_omega[1]);

    VARIANT_B_TRANSFORM(rel_vel, self_mat, rel_vel);
    const auto* self_lin_vel = reinterpret_cast<const float*>(self_body + 0xa4);
    rel_vel[0] = static_cast<float>(static_cast<double>(rel_vel[0]) + self_lin_vel[0]);
    rel_vel[1] = static_cast<float>(static_cast<double>(rel_vel[1]) + self_lin_vel[1]);
    rel_vel[2] = static_cast<float>(static_cast<double>(rel_vel[2]) + self_lin_vel[2]);

    float r_self[3];
    VARIANT_B_TRANSFORM(r_self, self_mat, local_pt);

    float anchor_dir[3];
    float delta_pos[3] = {0.0f, 0.0f, 0.0f};
    auto* other_body = field<std::uint8_t*>(other_obj, 0x04);
    if (other_body != nullptr) {
        const auto* other_mat = reinterpret_cast<const float*>(other_body + 0xf0);
        VARIANT_B_TRANSFORM(anchor_dir, other_mat, anchor_delta);

        float other_omega_world[3];
        VARIANT_B_TRANSFORM(other_omega_world, other_mat, reinterpret_cast<const float*>(other_body + 0x124));

        const auto* self_pos = reinterpret_cast<const float*>(self_body + 0x98);
        const auto* other_pos = reinterpret_cast<const float*>(other_body + 0x98);
        delta_pos[0] = static_cast<float>(static_cast<double>(self_pos[0]) - other_pos[0]);
        delta_pos[1] = static_cast<float>(static_cast<double>(self_pos[1]) - other_pos[1]);
        delta_pos[2] = static_cast<float>(static_cast<double>(self_pos[2]) - other_pos[2]);

        delta_pos[0] = static_cast<float>(static_cast<double>(delta_pos[0]) + r_self[0]);
        delta_pos[1] = static_cast<float>(static_cast<double>(delta_pos[1]) + r_self[1]);
        delta_pos[2] = static_cast<float>(static_cast<double>(delta_pos[2]) + r_self[2]);

        float other_vel[3];
        other_vel[2] = static_cast<float>(
            static_cast<double>(delta_pos[1]) * other_omega_world[0] -
            static_cast<double>(other_omega_world[1]) * delta_pos[0]);
        other_vel[0] = static_cast<float>(
            static_cast<double>(other_omega_world[1]) * delta_pos[2] -
            static_cast<double>(other_omega_world[2]) * delta_pos[1]);
        other_vel[1] = static_cast<float>(
            static_cast<double>(other_omega_world[2]) * delta_pos[0] -
            static_cast<double>(delta_pos[2]) * other_omega_world[0]);

        const auto* other_lin_vel = reinterpret_cast<const float*>(other_body + 0xa4);
        other_vel[0] = static_cast<float>(static_cast<double>(other_vel[0]) + other_lin_vel[0]);
        other_vel[1] = static_cast<float>(static_cast<double>(other_vel[1]) + other_lin_vel[1]);
        other_vel[2] = static_cast<float>(static_cast<double>(other_vel[2]) + other_lin_vel[2]);

        rel_vel[0] = static_cast<float>(static_cast<double>(rel_vel[0]) - other_vel[0]);
        rel_vel[1] = static_cast<float>(static_cast<double>(rel_vel[1]) - other_vel[1]);
        rel_vel[2] = static_cast<float>(static_cast<double>(rel_vel[2]) - other_vel[2]);
    } else {
        anchor_dir[0] = anchor_delta[0];
        anchor_dir[1] = anchor_delta[1];
        anchor_dir[2] = anchor_delta[2];
    }

    using PlaneQueryFn = const float*(__fastcall*)(void*, void*, void*);
    const auto* plane_vtable = *reinterpret_cast<const void* const* const*>(plane_obj);
    const float* plane_normal = reinterpret_cast<PlaneQueryFn>(const_cast<void*>(plane_vtable[3]))(
        plane_obj, nullptr, other_body);

    const float contact_eps = as_float(VARIANT_B_CONTACT_EPSILON);
    const float one_val = as_float(VARIANT_B_ONE);

    const double vn_d = (static_cast<double>(rel_vel[1]) * plane_normal[1] +
                         static_cast<double>(rel_vel[2]) * plane_normal[2]) +
                        static_cast<double>(rel_vel[0]) * plane_normal[0];
    const float vn = static_cast<float>(vn_d);

    float vt_dir[3];
    vt_dir[0] = static_cast<float>(static_cast<double>(rel_vel[0]) - static_cast<float>(vn_d * plane_normal[0]));
    vt_dir[1] = static_cast<float>(static_cast<double>(rel_vel[1]) - static_cast<float>(static_cast<double>(vn) * plane_normal[1]));
    const double vt_z = static_cast<double>(rel_vel[2]) - static_cast<double>(vn) * plane_normal[2];
    const double vt_len_d = std::sqrt(
        (vt_z * vt_z + static_cast<double>(vt_dir[1]) * vt_dir[1]) +
        static_cast<double>(vt_dir[0]) * vt_dir[0]);
    float vt_len = static_cast<float>(vt_len_d);
    if (vt_len_d > contact_eps) {
        const double inv_vt = static_cast<double>(one_val) / vt_len;
        vt_dir[0] = static_cast<float>(static_cast<double>(vt_dir[0]) * inv_vt);
        vt_dir[1] = static_cast<float>(static_cast<double>(vt_dir[1]) * inv_vt);
        vt_dir[2] = static_cast<float>(vt_z * inv_vt);
    } else {
        vt_dir[0] = 0.0f;
        vt_dir[1] = 0.0f;
        vt_dir[2] = 0.0f;
        vt_len = 0.0f;
    }

    const double an_d = (static_cast<double>(anchor_dir[2]) * plane_normal[2] +
                         static_cast<double>(anchor_dir[1]) * plane_normal[1]) +
                        static_cast<double>(anchor_dir[0]) * plane_normal[0];
    const double at_x = static_cast<double>(anchor_dir[0]) - static_cast<float>(an_d * plane_normal[0]);
    anchor_dir[1] = static_cast<float>(static_cast<double>(anchor_dir[1]) - static_cast<float>(an_d * plane_normal[1]));
    const double at_z = static_cast<double>(anchor_dir[2]) - static_cast<float>(an_d * plane_normal[2]);
    const double at_len_d = std::sqrt(
        (at_z * at_z + static_cast<double>(anchor_dir[1]) * anchor_dir[1]) + at_x * at_x);
    float anchor_t_len = static_cast<float>(at_len_d);
    if (at_len_d > contact_eps) {
        const double inv_at = static_cast<double>(one_val) / anchor_t_len;
        anchor_dir[0] = static_cast<float>(inv_at * at_x);
        anchor_dir[1] = static_cast<float>(static_cast<double>(anchor_dir[1]) * inv_at);
        anchor_dir[2] = static_cast<float>(at_z * inv_at);
    } else {
        anchor_dir[0] = 0.0f;
        anchor_dir[1] = 0.0f;
        anchor_dir[2] = 0.0f;
        anchor_t_len = 0.0f;
    }

    const Word self_mat_id = field<Word>(self, 0x10);
    const Word plane_mat_id = field<Word>(plane_obj, 0x04) & 0x3fffffffu;
    float channel_val = VARIANT_B_FRAME_CHANNEL(self_mat_id, plane_mat_id);

    if (VARIANT_B_IN_SERVER()) {
        const std::int32_t model_idx = field<std::int32_t>(self_body, 0x1a4);
        if (model_idx >= 0) {
            auto* record = VARIANT_B_GET_MODEL_RECORD(model_idx);
            if (record != nullptr && field<std::uint8_t>(record, 0x59b) != 0u) {
                const float wear = field<float>(record, 0x1876);
                if (wear < as_float(variant_cutoff) && field<Word>(self, 0x10) == 0x12u) {
                    channel_val = static_cast<float>(
                        static_cast<double>(wear) * channel_val * as_float(variant_scale));
                }
            }
        }
    }

    float friction_scale = field<float>(self_body, 0x1ac);
    if (other_body != nullptr) {
        friction_scale = static_cast<float>(
            static_cast<double>(friction_scale) * field<float>(other_body, 0x1ac));
    }

    float out_force[3];
    float out_impulse_mag = 0.0f;
    float out_slide_limit = 0.0f;
    const float force_mag = static_cast<float>(VARIANT_B_MATERIAL_FORCE(
        out_force, &out_impulse_mag, &out_slide_limit,
        field<Word>(self, 0x10), plane_mat_id, channel_val,
        plane_normal, vt_dir, anchor_dir,
        vn, vt_len, penetration_word, anchor_t_len, friction_scale));

    if (anchor_t_len > out_slide_limit) {
        const double ratio = static_cast<double>(out_slide_limit) / anchor_t_len;
        anchor_delta[0] = static_cast<float>(static_cast<double>(anchor_delta[0]) * ratio);
        anchor_delta[1] = static_cast<float>(static_cast<double>(anchor_delta[1]) * ratio);
        anchor_delta[2] = static_cast<float>(static_cast<double>(anchor_delta[2]) * ratio);
        contact_anchor[0] = static_cast<float>(static_cast<double>(world_pt_frame[0]) - anchor_delta[0]);
        contact_anchor[1] = static_cast<float>(static_cast<double>(world_pt_frame[1]) - anchor_delta[1]);
        contact_anchor[2] = static_cast<float>(static_cast<double>(world_pt_frame[2]) - anchor_delta[2]);
    }

    const double scaled_resp =
        static_cast<double>(VARIANT_B_MATERIAL_RESPONSE(plane_mat_id)) * force_mag;
    const double two_val = as_double(VARIANT_B_DOUBLE_TWO);
    const bool should_queue =
        (force_mag > as_float(VARIANT_B_ZERO) &&
         (std::fabs(static_cast<double>(vn)) > two_val ||
          std::fabs(static_cast<double>(vt_len)) > two_val)) ||
        (scaled_resp > as_float(VARIANT_B_CONTACT_CLIP));

    if (should_queue) {
        float contact_pos_world[3];
        const float* contact_pos_ptr = world_pt_frame;
        if (other_body != nullptr) {
            const auto* self_pos = reinterpret_cast<const float*>(self_body + 0x98);
            contact_pos_world[0] = static_cast<float>(static_cast<double>(self_pos[0]) + r_self[0]);
            contact_pos_world[1] = static_cast<float>(static_cast<double>(self_pos[1]) + r_self[1]);
            contact_pos_world[2] = static_cast<float>(static_cast<double>(self_pos[2]) + r_self[2]);
            contact_pos_ptr = contact_pos_world;
        }
        void* other_body_arg =
            (other_body != nullptr && field<std::int32_t>(other_body, 0x1a4) >= 0) ? other_body : nullptr;
        VARIANT_B_QUEUE_CONTACT(
            self, force_mag, field<Word>(self, 0x10), plane_mat_id,
            contact_pos_ptr, local_pt, world_pt_frame, self_body + 0xa4,
            bit_copy<Word>(vn), vt_len, other_body_arg, plane_normal);
    }

    if (field<Word>(self_body, 0x1a0) != 0u || static_cast<std::int32_t>(plane_mat_id) < 0x11) {
        auto* self_force = reinterpret_cast<float*>(self_body + 0x160);
        self_force[0] = static_cast<float>(static_cast<double>(self_force[0]) + out_force[0]);
        self_force[1] = static_cast<float>(static_cast<double>(self_force[1]) + out_force[1]);
        self_force[2] = static_cast<float>(static_cast<double>(self_force[2]) + out_force[2]);

        float self_torque_delta[3];
        self_torque_delta[2] = static_cast<float>(
            static_cast<double>(out_force[1]) * r_self[0] - static_cast<double>(r_self[1]) * out_force[0]);
        self_torque_delta[0] = static_cast<float>(
            static_cast<double>(out_force[2]) * r_self[1] - static_cast<double>(out_force[1]) * r_self[2]);
        self_torque_delta[1] = static_cast<float>(
            static_cast<double>(r_self[2]) * out_force[0] - static_cast<double>(out_force[2]) * r_self[0]);

        auto* self_torque = reinterpret_cast<float*>(self_body + 0x16c);
        self_torque[0] = static_cast<float>(static_cast<double>(self_torque[0]) + self_torque_delta[0]);
        self_torque[1] = static_cast<float>(static_cast<double>(self_torque[1]) + self_torque_delta[1]);
        self_torque[2] = static_cast<float>(static_cast<double>(self_torque[2]) + self_torque_delta[2]);
    }

    if (other_body != nullptr && field<Word>(other_body, 0x1a0) != 0u) {
        auto* other_force = reinterpret_cast<float*>(other_body + 0x160);
        other_force[0] = static_cast<float>(static_cast<double>(other_force[0]) - out_force[0]);
        other_force[1] = static_cast<float>(static_cast<double>(other_force[1]) - out_force[1]);
        other_force[2] = static_cast<float>(static_cast<double>(other_force[2]) - out_force[2]);

        float other_torque_delta[3];
        other_torque_delta[2] = static_cast<float>(
            static_cast<double>(out_force[1]) * delta_pos[0] - static_cast<double>(delta_pos[1]) * out_force[0]);
        other_torque_delta[0] = static_cast<float>(
            static_cast<double>(out_force[2]) * delta_pos[1] - static_cast<double>(out_force[1]) * delta_pos[2]);
        other_torque_delta[1] = static_cast<float>(
            static_cast<double>(delta_pos[2]) * out_force[0] - static_cast<double>(out_force[2]) * delta_pos[0]);

        auto* other_torque = reinterpret_cast<float*>(other_body + 0x16c);
        other_torque[0] = static_cast<float>(static_cast<double>(other_torque[0]) - other_torque_delta[0]);
        other_torque[1] = static_cast<float>(static_cast<double>(other_torque[1]) - other_torque_delta[1]);
        other_torque[2] = static_cast<float>(static_cast<double>(other_torque[2]) - other_torque_delta[2]);
    }
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 00576910: Variant A: marshal the model evaluator, project its impulse and queue the contact.
void __fastcall solve_variant_a_contact_00576910(
    void* self, void*, Word other_obj_word, Word plane_obj_word, Word local_pt_word,
    Word, Word contact_state_word) {
    auto* plane_obj = reinterpret_cast<void*>(plane_obj_word);
    if ((field<Word>(plane_obj, 0x04) & 0x40000000u) != 0u) {
        return;
    }

    auto* other_obj = reinterpret_cast<void*>(other_obj_word);
    const auto* local_pt = reinterpret_cast<const float*>(local_pt_word);
    auto* contact_state = reinterpret_cast<void*>(contact_state_word);
    auto* self_body = field<std::uint8_t*>(self, 0x04);
    auto* other_body = field<std::uint8_t*>(other_obj, 0x04);

    float delta_pos[3] = {0.0f, 0.0f, 0.0f};
    float other_vel[3] = {0.0f, 0.0f, 0.0f};
    const float* vel_ptr = nullptr;

    if (other_body != nullptr) {
        float r_self[3];
        transform_replay_vector_005f6830(
            r_self, reinterpret_cast<const float*>(self_body + 0xf0), local_pt);

        float other_omega_world[3];
        transform_replay_vector_005f6830(
            other_omega_world,
            reinterpret_cast<const float*>(other_body + 0xf0),
            reinterpret_cast<const float*>(other_body + 0x124));

        const auto* self_pos = reinterpret_cast<const float*>(self_body + 0x98);
        const auto* other_pos = reinterpret_cast<const float*>(other_body + 0x98);
        delta_pos[0] = static_cast<float>(static_cast<double>(self_pos[0]) - other_pos[0]);
        delta_pos[1] = static_cast<float>(static_cast<double>(self_pos[1]) - other_pos[1]);
        delta_pos[2] = static_cast<float>(static_cast<double>(self_pos[2]) - other_pos[2]);

        delta_pos[0] = static_cast<float>(static_cast<double>(delta_pos[0]) + r_self[0]);
        delta_pos[1] = static_cast<float>(static_cast<double>(delta_pos[1]) + r_self[1]);
        delta_pos[2] = static_cast<float>(static_cast<double>(delta_pos[2]) + r_self[2]);

        other_vel[2] = static_cast<float>(
            static_cast<double>(delta_pos[1]) * other_omega_world[0] -
            static_cast<double>(other_omega_world[1]) * delta_pos[0]);
        other_vel[0] = static_cast<float>(
            static_cast<double>(other_omega_world[1]) * delta_pos[2] -
            static_cast<double>(other_omega_world[2]) * delta_pos[1]);
        other_vel[1] = static_cast<float>(
            static_cast<double>(other_omega_world[2]) * delta_pos[0] -
            static_cast<double>(delta_pos[2]) * other_omega_world[0]);

        const auto* other_lin_vel = reinterpret_cast<const float*>(other_body + 0xa4);
        other_vel[0] = static_cast<float>(static_cast<double>(other_vel[0]) + other_lin_vel[0]);
        other_vel[1] = static_cast<float>(static_cast<double>(other_vel[1]) + other_lin_vel[1]);
        other_vel[2] = static_cast<float>(static_cast<double>(other_vel[2]) + other_lin_vel[2]);
        vel_ptr = other_vel;
    } else {
        vel_ptr = reinterpret_cast<const float*>(server_zero_state_00760000 + 0x5d4980);
    }

    auto* state = server_zero_state_00760000;
    field<std::uint8_t>(state, 0x556368) = 0;
    field<Word>(state, 0x51d800) = 0;
    field<Word>(state, 0x51d7fc) = 0;

    using PlaneQueryFn = const float*(__fastcall*)(void*, void*, void*);
    const auto* plane_vtable = *reinterpret_cast<const void* const* const*>(plane_obj);
    const float* plane_coeff = reinterpret_cast<PlaneQueryFn>(const_cast<void*>(plane_vtable[3]))(
        plane_obj, nullptr, other_body);

    float friction_scale = field<float>(self_body, 0x1ac);
    if (other_body != nullptr) {
        friction_scale = static_cast<float>(
            static_cast<double>(friction_scale) * field<float>(other_body, 0x1ac));
    }

    const Word plane_mat_id = field<Word>(plane_obj, 0x04) & 0x3fffffffu;
    float out_force[3] = {0.0f, 0.0f, 0.0f};
    float out_pos[3] = {0.0f, 0.0f, 0.0f};
    float force_mag = 0.0f;

    if (field<Word>(self_body, 0x1a0) != 0u || static_cast<std::int32_t>(plane_mat_id) < 0x11) {
        force_mag = solve_variant_model_0055dcf0(
            out_force, bit_copy<Word>(friction_scale), out_pos, vel_ptr,
            contact_state, field<Word>(self, 0x41),
            plane_coeff[0], plane_coeff[1], plane_coeff[2], plane_coeff[3], plane_mat_id);
    }

    const double scaled_resp =
        static_cast<double>(model_material_response_00579960(plane_mat_id)) * force_mag;
    const float plane_normal_copy[3] = {plane_coeff[0], plane_coeff[1], plane_coeff[2]};
    const std::uint8_t surface_flag = field<std::uint8_t>(state, 0x556368);

    if (scaled_resp > as_float(spring_clip) ||
        (force_mag > as_float(zero) && surface_flag != 0u)) {
        const Word extra_flag = surface_flag != 0u ? 0x2000000u : 0u;
        const float* pos_arg7 = out_pos;
        if (other_body != nullptr) {
            transform_listener_vector_005f6dc0(
                delta_pos, reinterpret_cast<const float*>(other_body + 0xf0), delta_pos);
            pos_arg7 = delta_pos;
        }
        void* other_body_arg =
            (other_body != nullptr && field<std::int32_t>(other_body, 0x1a4) >= 0) ? other_body : nullptr;
        queue_model_contact_0054a270(
            self, force_mag, field<Word>(self, 0x10) | extra_flag, plane_mat_id,
            out_pos, local_pt, pos_arg7, self_body + 0xa4,
            field<Word>(state, 0x51d7fc), field<float>(state, 0x51d800),
            other_body_arg, plane_normal_copy);
    }

    if (other_body != nullptr) {
        const double force_sq =
            (static_cast<double>(out_force[2]) * out_force[2] +
             static_cast<double>(out_force[1]) * out_force[1]) +
            static_cast<double>(out_force[0]) * out_force[0];
        if (force_sq > as_float(zero) && field<Word>(other_body, 0x1a0) != 0u) {
            auto* other_force = reinterpret_cast<float*>(other_body + 0x160);
            other_force[0] = static_cast<float>(static_cast<double>(other_force[0]) - out_force[0]);
            other_force[1] = static_cast<float>(static_cast<double>(other_force[1]) - out_force[1]);
            other_force[2] = static_cast<float>(static_cast<double>(other_force[2]) - out_force[2]);

            const auto* other_pos = reinterpret_cast<const float*>(other_body + 0x98);
            const float rx = static_cast<float>(static_cast<double>(out_pos[0]) - other_pos[0]);
            const float ry = static_cast<float>(static_cast<double>(out_pos[1]) - other_pos[1]);
            const float rz = static_cast<float>(static_cast<double>(out_pos[2]) - other_pos[2]);

            const double tz = static_cast<double>(out_force[1]) * rx - static_cast<double>(ry) * out_force[0];
            const double tx = static_cast<double>(ry) * out_force[2] - static_cast<double>(rz) * out_force[1];
            const double ty = static_cast<double>(rz) * out_force[0] - static_cast<double>(out_force[2]) * rx;

            auto* other_torque = reinterpret_cast<float*>(other_body + 0x16c);
            other_torque[0] = static_cast<float>(static_cast<double>(other_torque[0]) - tx);
            other_torque[1] = static_cast<float>(static_cast<double>(other_torque[1]) - ty);
            other_torque[2] = static_cast<float>(static_cast<double>(other_torque[2]) - tz);
        }
    }
}
#endif

} // namespace nr2003::physics
