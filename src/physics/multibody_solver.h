#pragma once

#include "multibody_math_vm.h"

#include <cstdint>

namespace nr::physics {

// ---------------------------------------------------------------------------
// Stock NR2003.exe Symbolic Linear Algebra (005B7D10..005B978D) and
// 16-Body Articulated Dynamics Compiler / Featherstone ABA + RK2 Solver
// (005B2B90..005B4884).
// ---------------------------------------------------------------------------

// Forward declarations for Slice 3 & Slice 4 physics hooks called by the solver.
void __cdecl bind_vehicle_setup_0055e9b0();            // Stock 0055E9B0 (Slice 3)
void __cdecl eval_wheel_contact_0055d9c0(std::int32_t wheel_index); // Stock 0055D9C0 (Slice 3)
void __cdecl zero_wheel_accumulators_0055e410();       // Stock 0055E410 (Slice 3)
void __cdecl eval_tire_forces_0055f8e0();              // Stock 0055F8E0 (Slice 3)
void __cdecl eval_vehicle_forces_00560680();           // Stock 00560680 (Slice 4)
float __cdecl solve_variant_model_0055e1e0(            // Stock 0055E1E0 (exported in Slice 5)
    float* out_force, std::uint32_t stiffness_bits, float* out_point,
    const float* in_vel, std::uint32_t* state, std::uint32_t model_index,
    float n_x, float n_y, float n_z, float n_d, std::uint32_t material);

// ---------------------------------------------------------------------------
// Symbolic constant zero/identity arrays (Main 006F746C..006F755F).
// ---------------------------------------------------------------------------
extern float* sym_vec6_zero_006f746c[6];
extern float* sym_mat3_zero_006f7484[9];
extern float* sym_mat3_ident_006f74a8[9];
extern float* sym_mat6_ident_006f74d0[36];

// ---------------------------------------------------------------------------
// Symbolic 3-vector, 6-vector, 3x3-matrix, 6x6-matrix, and quaternion ops
// (Main 005B7D10..005B978D). Exported for Slices 3 & 4.
// ---------------------------------------------------------------------------
void __cdecl sym_vec3_copy_005b7d10(void* dst, void* src);
void __cdecl sym_vec3_neg_005b7d40(void* dst, void* src);
void __cdecl sym_vec3_add_005b7d70(void* dst, void* a, void* b);
void __cdecl sym_vec3_sub_005b7db0(void* dst, void* a, void* b);
void __cdecl sym_vec3_scale_005b7df0(void* dst, void* scalar, void* vec);
void __cdecl sym_vec3_dot_005b7e30(void* dst, void* a, void* b);
void __cdecl sym_vec3_cross_005b7e90(void* dst, void* a, void* b);
void __cdecl sym_vec3_len_005b7f80(void* dst, void* vec);
void __cdecl sym_vec3_normalize_005b7fa0(void* vec);

void __cdecl sym_vec6_copy_005b7fe0(void* dst, void* src);
void __cdecl sym_vec6_neg_005b8010(void* dst, void* src);
void __cdecl sym_vec6_add_005b8040(void* dst, void* a, void* b);
void __cdecl sym_vec6_sub_005b8080(void* dst, void* a, void* b);
void __cdecl sym_vec6_scale_005b80c0(void* dst, void* scalar, void* vec);
void __cdecl sym_vec6_dot_005b8100(void* dst, void* a, void* b);
void __cdecl sym_vec6_len_005b8160(void* dst, void* vec);

void __cdecl sym_mat3_copy_005b8180(void* dst, void* src);
void __cdecl sym_mat3_add_005b81c0(void* dst, void* a, void* b);
void __cdecl sym_mat3_sub_005b8210(void* dst, void* a, void* b);
void __cdecl sym_mat3_mul_005b8260(void* dst, void* a, void* b);
void __cdecl sym_mat3_mul_vec3_005b8370(void* dst, void* mat, void* vec);
void __cdecl sym_mat3_transpose_005b8440(void* dst, void* src);
void __cdecl sym_mat3_mul_transpose_005b85b0(void* dst, void* a, void* b);
void __cdecl sym_mat3_transpose_mul_005b86c0(void* dst, void* a, void* b);
void __cdecl sym_mat3_transpose_mul_vec3_005b87c0(void* dst, void* mat, void* vec);
void __cdecl sym_mat3_skew_005b8880(void* dst, void* vec);
void __cdecl sym_mat3_from_quat_005b8920(void* dst, void* quat);
void __cdecl sym_mat3_axis_angle_005b8b50(void* dst, std::int32_t axis, void* angle);
void __cdecl sym_mat3_from_euler_const_005b8c40(void* dst, float yaw, float pitch, float roll);

void __cdecl sym_mat6_copy_005b8d90(void* dst, void* src);
void __cdecl sym_mat6_add_005b8dd0(void* dst, void* a, void* b);
void __cdecl sym_mat6_sub_005b8e20(void* dst, void* a, void* b);
void __cdecl sym_mat6_scale_005b8e70(void* dst, void* scalar, void* mat);
void __cdecl sym_mat6_mul_005b8ec0(void* dst, void* a, void* b);
void __cdecl sym_mat6_mul_vec6_005b8fd0(void* dst, void* mat, void* vec);
void __cdecl sym_mat6_transpose_005b90a0(void* dst, void* src);
void __cdecl sym_mat6_mul_transpose_005b9210(void* dst, void* a, void* b);
void __cdecl sym_mat6_transpose_mul_005b9320(void* dst, void* a, void* b);
void __cdecl sym_mat6_transpose_mul_vec6_005b9420(void* dst, void* mat, void* vec);
void __cdecl sym_mat6_from_blocks_005b94e0(void* dst, void* tl, void* tr, void* bl, void* br);

void __cdecl sym_quat_normalize_005b9590(void* quat);
void __cdecl sym_quat_add_005b9620(void* dst, void* a, void* b);
void __cdecl sym_quat_mul_005b9660(void* dst, void* a, void* b);

// ---------------------------------------------------------------------------
// 16-Body Articulated Dynamics Compiler & Runtime Dispatchers
// (Main 005B2B90..005B4884).
// ---------------------------------------------------------------------------
void __cdecl multibody_step_phase1_005b2b90(void* chassis, const float* inputs_00bf6360);
void __cdecl multibody_eval_forces_005b2bd0();
void __cdecl multibody_step_phase2_005b2be0();
void __cdecl multibody_commit_state_005b2c00();
void __cdecl multibody_step_full_005b2c10(void* chassis, const float* inputs_00bf6360);
void __cdecl multibody_export_state_005b2cb0(float* out_state_00bf6d40, void* chassis);
void __cdecl multibody_compile_vehicle_005b2f20(void* chassis, const float* init_state_00bf6d40);
void __cdecl multibody_set_body_inertia_005b4840(void* body, float mass, float ixx, float iyy, float izz);

} // namespace nr::physics
