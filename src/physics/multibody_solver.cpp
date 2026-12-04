#include "multibody_solver.h"

#include <cmath>
#include <cstddef>
#include <cstring>

namespace nr::physics {

// ---------------------------------------------------------------------------
// Symbolic constant zero/identity arrays (Main 006F746C..006F755F).
// Initialized dynamically on first use in case static init order varies.
// ---------------------------------------------------------------------------
float* sym_vec6_zero_006f746c[6]{};
float* sym_mat3_zero_006f7484[9]{};
float* sym_mat3_ident_006f74a8[9]{};
float* sym_mat6_ident_006f74d0[36]{};

namespace {

constexpr float kDegToRad = 0.01745329238474369f; // Main 006E97F0

// Stock Main VAs for multi-body runtime state & compiled kernel pointers.
constexpr std::uint32_t kPrescribedInputsVa = 0x00e84474u; // 9 float* handles
constexpr std::uint32_t kKernelKinematicsVa = 0x00e84498u;
constexpr std::uint32_t kKernelStep1Va = 0x00e84548u;
constexpr std::uint32_t kKernelCommitVa = 0x00e84604u;
constexpr std::uint32_t kInputCursorVa = 0x00e84664u;
constexpr std::uint32_t kStateCursorVa = 0x00e847c8u;
constexpr std::uint32_t kKernelWheelBaseVa = 0x00e84b90u; // 4 wheel kernels
constexpr std::uint32_t kKernelStep2Va = 0x00e84ba0u;
constexpr std::uint32_t kKernelForcesVa = 0x00e84bdcu;

void ensure_symbolic_constants_initialized() {
    if (sym_mat3_ident_006f74a8[0] == sym_const_one_0074fd84)
        return;
    for (int i = 0; i < 6; ++i)
        sym_vec6_zero_006f746c[i] = sym_const_zero_0074fd80;
    for (int i = 0; i < 9; ++i) {
        sym_mat3_zero_006f7484[i] = sym_const_zero_0074fd80;
        sym_mat3_ident_006f74a8[i] = (i % 4 == 0) ? sym_const_one_0074fd84 : sym_const_zero_0074fd80;
    }
    for (int i = 0; i < 36; ++i)
        sym_mat6_ident_006f74d0[i] = (i % 7 == 0) ? sym_const_one_0074fd84 : sym_const_zero_0074fd80;
}

inline float** sym_arr(void* p) {
    return static_cast<float**>(p);
}

inline std::uint8_t* body_bytes(void* body) {
    return static_cast<std::uint8_t*>(body);
}

template <typename T>
inline T& body_field(void* body, std::uint32_t offset) {
    return *reinterpret_cast<T*>(body_bytes(body) + offset);
}

inline void* body_ptr(void* body, std::uint32_t offset) {
    return body_bytes(body) + offset;
}

// Main 005B2EF0: visits all direct children of `body` in sibling order.
void visit_children_005b2ef0(void* body, void(__cdecl* fn)(void*)) {
    void* child = body_field<void*>(body, 0x75u);
    while (child != nullptr) {
        fn(child);
        child = body_field<void*>(child, 0x71u);
    }
}

// ---------------------------------------------------------------------------
// Forward declarations of internal Featherstone / RK2 compiler passes.
// ---------------------------------------------------------------------------
void __cdecl export_body_state_005b2cd0(void* body);
void __cdecl commit_body_state_005b2fb0(void* body);
void __cdecl compile_all_kernels_005b3090(void* chassis);
void __cdecl update_kinematics_and_aba_005b3180(void* chassis);
void __cdecl aba_backward_root_005b31a0(void* body);
void __cdecl aba_backward_child_005b31e0(void* body);
void __cdecl build_spatial_transform_005b32e0(void* body);
void __cdecl aba_forward_root_005b3390(void* body);
void __cdecl sym_lu_decompose_005b3490(void* lu_out, void* mat_in, std::int32_t n, const std::int32_t* dofs);
void __cdecl sym_lu_solve_005b36c0(void* x_out, void* lu_in, void* b_in, std::int32_t n, const std::int32_t* dofs);
void __cdecl aba_forward_child_005b3850(void* body);
void __cdecl eval_all_forces_005b3990();
void __cdecl step1_root_005b39a0(void* chassis);
void __cdecl step_pos_root_005b39e0(void* body, void* vel, void* dt);
std::int32_t __cdecl read_prescribed_trans_005b3a90(void* body);
void __cdecl step_orient_005b3ae0(void* body, void* vel, void* dt);
std::int32_t __cdecl read_prescribed_rot_005b3c60(void* body);
void __cdecl step_momentum_005b3cb0(void* body, void* force, void* dt);
void __cdecl step1_child_005b3d40(void* body);
void __cdecl step_pos_child_005b3d80(void* body, void* vel, void* dt);
void __cdecl step2_root_005b3e50(void* chassis);
void __cdecl step2_child_005b3ed0(void* body);
void __cdecl analyze_pass_root_005b3f50(void* chassis);
void __cdecl analyze_pass_child_005b3fd0(void* body);
void __cdecl init_body_symbols_005b4060(void* body);
void __cdecl import_body_state_005b4560(void* body);

} // namespace

// ---------------------------------------------------------------------------
// Symbolic 3-vector operations (Main 005B7D10..005B7FD2).
// ---------------------------------------------------------------------------
void __cdecl sym_vec3_copy_005b7d10(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    for (int i = 0; i < 3; ++i)
        sym_copy(&d[i], &s[i]);
}

void __cdecl sym_vec3_neg_005b7d40(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    for (int i = 0; i < 3; ++i)
        sym_neg(&d[i], &s[i]);
}

void __cdecl sym_vec3_add_005b7d70(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* va = sym_arr(a);
    auto* vb = sym_arr(b);
    for (int i = 0; i < 3; ++i)
        sym_add(&d[i], &va[i], &vb[i]);
}

void __cdecl sym_vec3_sub_005b7db0(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* va = sym_arr(a);
    auto* vb = sym_arr(b);
    for (int i = 0; i < 3; ++i)
        sym_sub(&d[i], &va[i], &vb[i]);
}

void __cdecl sym_vec3_scale_005b7df0(void* dst, void* scalar, void* vec) {
    auto* d = sym_arr(dst);
    auto* v = sym_arr(vec);
    for (int i = 0; i < 3; ++i)
        sym_mul(&d[i], scalar, &v[i]);
}

void __cdecl sym_vec3_dot_005b7e30(void* dst, void* a, void* b) {
    auto* va = sym_arr(a);
    auto* vb = sym_arr(b);
    static float* tmp{};
    sym_mul(dst, &va[0], &vb[0]);
    for (int i = 1; i < 3; ++i) {
        sym_mul(&tmp, &va[i], &vb[i]);
        sym_add_inplace(dst, &tmp);
    }
    sym_touch_variable_0057cb80(dst);
}

void __cdecl sym_vec3_cross_005b7e90(void* dst, void* a, void* b) {
    auto* va = sym_arr(a);
    auto* vb = sym_arr(b);
    static float* tmp_out[3]{};
    auto* out = (dst == a || dst == b) ? tmp_out : sym_arr(dst);
    static float* prod{};

    sym_mul(&prod, &va[1], &vb[2]);
    sym_mul(&out[0], &vb[1], &va[2]);
    sym_sub(&out[0], &prod, &out[0]);

    sym_mul(&prod, &va[2], &vb[0]);
    sym_mul(&out[1], &vb[2], &va[0]);
    sym_sub(&out[1], &prod, &out[1]);

    sym_mul(&prod, &va[0], &vb[1]);
    sym_mul(&out[2], &vb[0], &va[1]);
    sym_sub(&out[2], &prod, &out[2]);

    if (out != sym_arr(dst))
        sym_vec3_copy_005b7d10(dst, out);
}

void __cdecl sym_vec3_len_005b7f80(void* dst, void* vec) {
    sym_vec3_dot_005b7e30(dst, vec, vec);
    sym_sqrt(dst, dst);
}

void __cdecl sym_vec3_normalize_005b7fa0(void* vec) {
    static float* inv_len{};
    sym_vec3_len_005b7f80(&inv_len, vec);
    sym_recip(&inv_len, &inv_len);
    sym_vec3_scale_005b7df0(vec, &inv_len, vec);
}

// ---------------------------------------------------------------------------
// Symbolic 6-vector operations (Main 005B7FE0..005B817F).
// ---------------------------------------------------------------------------
void __cdecl sym_vec6_copy_005b7fe0(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    for (int i = 0; i < 6; ++i)
        sym_copy(&d[i], &s[i]);
}

void __cdecl sym_vec6_neg_005b8010(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    for (int i = 0; i < 6; ++i)
        sym_neg(&d[i], &s[i]);
}

void __cdecl sym_vec6_add_005b8040(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* va = sym_arr(a);
    auto* vb = sym_arr(b);
    for (int i = 0; i < 6; ++i)
        sym_add(&d[i], &va[i], &vb[i]);
}

void __cdecl sym_vec6_sub_005b8080(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* va = sym_arr(a);
    auto* vb = sym_arr(b);
    for (int i = 0; i < 6; ++i)
        sym_sub(&d[i], &va[i], &vb[i]);
}

void __cdecl sym_vec6_scale_005b80c0(void* dst, void* scalar, void* vec) {
    auto* d = sym_arr(dst);
    auto* v = sym_arr(vec);
    for (int i = 0; i < 6; ++i)
        sym_mul(&d[i], scalar, &v[i]);
}

void __cdecl sym_vec6_dot_005b8100(void* dst, void* a, void* b) {
    auto* va = sym_arr(a);
    auto* vb = sym_arr(b);
    static float* tmp{};
    sym_mul(dst, &va[0], &vb[0]);
    for (int i = 1; i < 6; ++i) {
        sym_mul(&tmp, &va[i], &vb[i]);
        sym_add_inplace(dst, &tmp);
    }
    sym_touch_variable_0057cb80(dst);
}

void __cdecl sym_vec6_len_005b8160(void* dst, void* vec) {
    sym_vec6_dot_005b8100(dst, vec, vec);
    sym_sqrt(dst, dst);
}

// ---------------------------------------------------------------------------
// Symbolic 3x3 matrix operations (Main 005B8180..005B8D8B).
// ---------------------------------------------------------------------------
void __cdecl sym_mat3_copy_005b8180(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    for (int i = 0; i < 9; ++i)
        sym_copy(&d[i], &s[i]);
}

void __cdecl sym_mat3_add_005b81c0(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    for (int i = 0; i < 9; ++i)
        sym_add(&d[i], &ma[i], &mb[i]);
}

void __cdecl sym_mat3_sub_005b8210(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    for (int i = 0; i < 9; ++i)
        sym_sub(&d[i], &ma[i], &mb[i]);
}

void __cdecl sym_mat3_mul_005b8260(void* dst, void* a, void* b) {
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    static float* tmp_out[9]{};
    auto* out = (dst == a || dst == b) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            auto* cell = &out[r * 3 + c];
            sym_mul(cell, &ma[r * 3 + 0], &mb[0 * 3 + c]);
            for (int k = 1; k < 3; ++k) {
                sym_mul(&prod, &ma[r * 3 + k], &mb[k * 3 + c]);
                sym_add_inplace(cell, &prod);
            }
            sym_touch_variable_0057cb80(cell);
        }
    }
    if (out != sym_arr(dst))
        sym_mat3_copy_005b8180(dst, out);
}

void __cdecl sym_mat3_mul_vec3_005b8370(void* dst, void* mat, void* vec) {
    auto* m = sym_arr(mat);
    auto* v = sym_arr(vec);
    static float* tmp_out[3]{};
    auto* out = (dst == vec) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 3; ++r) {
        auto* cell = &out[r];
        sym_mul(cell, &m[r * 3 + 0], &v[0]);
        for (int k = 1; k < 3; ++k) {
            sym_mul(&prod, &m[r * 3 + k], &v[k]);
            sym_add_inplace(cell, &prod);
        }
        sym_touch_variable_0057cb80(cell);
    }
    if (out != sym_arr(dst))
        sym_vec3_copy_005b7d10(dst, out);
}

void __cdecl sym_mat3_transpose_005b8440(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    if (d == s) {
        static float* tmp{};
        for (int r = 0; r < 3; ++r) {
            for (int c = r + 1; c < 3; ++c) {
                sym_copy(&tmp, &s[r * 3 + c]);
                sym_copy(&d[r * 3 + c], &s[c * 3 + r]);
                sym_copy(&d[c * 3 + r], &tmp);
            }
        }
    } else {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c)
                sym_copy(&d[r * 3 + c], &s[c * 3 + r]);
        }
    }
}

void __cdecl sym_mat3_mul_transpose_005b85b0(void* dst, void* a, void* b) {
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    static float* tmp_out[9]{};
    auto* out = (dst == a || dst == b) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            auto* cell = &out[r * 3 + c];
            sym_mul(cell, &ma[r * 3 + 0], &mb[c * 3 + 0]);
            for (int k = 1; k < 3; ++k) {
                sym_mul(&prod, &ma[r * 3 + k], &mb[c * 3 + k]);
                sym_add_inplace(cell, &prod);
            }
            sym_touch_variable_0057cb80(cell);
        }
    }
    if (out != sym_arr(dst))
        sym_mat3_copy_005b8180(dst, out);
}

void __cdecl sym_mat3_transpose_mul_005b86c0(void* dst, void* a, void* b) {
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    static float* tmp_out[9]{};
    auto* out = (dst == a || dst == b) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            auto* cell = &out[r * 3 + c];
            sym_mul(cell, &ma[0 * 3 + r], &mb[0 * 3 + c]);
            for (int k = 1; k < 3; ++k) {
                sym_mul(&prod, &ma[k * 3 + r], &mb[k * 3 + c]);
                sym_add_inplace(cell, &prod);
            }
            sym_touch_variable_0057cb80(cell);
        }
    }
    if (out != sym_arr(dst))
        sym_mat3_copy_005b8180(dst, out);
}

void __cdecl sym_mat3_transpose_mul_vec3_005b87c0(void* dst, void* mat, void* vec) {
    auto* m = sym_arr(mat);
    auto* v = sym_arr(vec);
    static float* tmp_out[3]{};
    auto* out = (dst == vec) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 3; ++r) {
        auto* cell = &out[r];
        sym_mul(cell, &m[0 * 3 + r], &v[0]);
        for (int k = 1; k < 3; ++k) {
            sym_mul(&prod, &m[k * 3 + r], &v[k]);
            sym_add_inplace(cell, &prod);
        }
        sym_touch_variable_0057cb80(cell);
    }
    if (out != sym_arr(dst))
        sym_vec3_copy_005b7d10(dst, out);
}

// Main 005B8880: skew-symmetric cross-product matrix [v]_x.
void __cdecl sym_mat3_skew_005b8880(void* dst, void* vec) {
    auto* m = sym_arr(dst);
    auto* v = sym_arr(vec);
    sym_copy(&m[0], &sym_const_zero_0074fd80);
    sym_copy(&m[7], &v[0]);
    sym_copy(&m[2], &v[1]);
    sym_copy(&m[3], &v[2]);
    sym_copy(&m[4], &sym_const_zero_0074fd80);
    sym_neg(&m[5], &m[7]);
    sym_neg(&m[6], &m[2]);
    sym_neg(&m[1], &m[3]);
    sym_copy(&m[8], &sym_const_zero_0074fd80);
}

// Main 005B8920: unit quaternion (x, y, z, w) -> 3x3 rotation matrix.
void __cdecl sym_mat3_from_quat_005b8920(void* dst, void* quat) {
    auto* m = sym_arr(dst);
    auto* q = sym_arr(quat);
    static float* tw{};
    static float* wx{};
    static float* wy{};
    static float* wz{};
    static float* tx{};
    static float* xy{};
    static float* xz{};
    static float* ty{};
    static float* yz{};
    static float* tz{};

    sym_mul(&tw, &sym_const_two_0074fd8c, &q[3]);
    sym_mul(&wx, &tw, &q[0]);
    sym_mul(&wy, &tw, &q[1]);
    sym_mul(&wz, &tw, &q[2]);
    sym_mul(&tw, &tw, &q[3]); // ww

    sym_mul(&tx, &sym_const_two_0074fd8c, &q[0]);
    sym_mul(&xy, &tx, &q[1]);
    sym_mul(&xz, &tx, &q[2]);
    sym_mul(&tx, &tx, &q[0]); // xx

    sym_mul(&ty, &sym_const_two_0074fd8c, &q[1]);
    sym_mul(&yz, &ty, &q[2]);
    sym_mul(&ty, &ty, &q[1]); // yy

    sym_mul(&tz, &sym_const_two_0074fd8c, &q[2]);
    sym_mul(&tz, &tz, &q[2]); // zz

    sym_add(&m[0], &tw, &tx);
    sym_sub(&m[0], &m[0], &sym_const_one_0074fd84);
    sym_sub(&m[1], &xy, &wz);
    sym_add(&m[2], &xz, &wy);

    sym_add(&m[3], &xy, &wz);
    sym_add(&m[4], &tw, &ty);
    sym_sub(&m[4], &m[4], &sym_const_one_0074fd84);
    sym_sub(&m[5], &yz, &wx);

    sym_sub(&m[6], &xz, &wy);
    sym_add(&m[7], &yz, &wx);
    sym_add(&m[8], &tw, &tz);
    sym_sub(&m[8], &m[8], &sym_const_one_0074fd84);
}

// Main 005B8B50: rotation matrix around coordinate axis 0/1/2 by symbolic angle.
void __cdecl sym_mat3_axis_angle_005b8b50(void* dst, std::int32_t axis, void* angle) {
    auto* m = sym_arr(dst);
    const std::int32_t i = axis;
    const std::int32_t j = (axis + 1) % 3;
    const std::int32_t k = (axis + 2) % 3;

    sym_copy(&m[i * 3 + i], &sym_const_one_0074fd84);
    sym_copy(&m[i * 3 + j], &sym_const_zero_0074fd80);
    sym_copy(&m[i * 3 + k], &sym_const_zero_0074fd80);
    sym_copy(&m[j * 3 + i], &sym_const_zero_0074fd80);
    sym_copy(&m[k * 3 + i], &sym_const_zero_0074fd80);

    sym_cos(&m[j * 3 + j], angle);
    sym_copy(&m[k * 3 + k], &m[j * 3 + j]);
    sym_sin(&m[k * 3 + j], angle);
    sym_neg(&m[j * 3 + k], &m[k * 3 + j]);
}

// Main 005B8C40: constant Z-Y-X Euler angles -> constant 3x3 matrix.
void __cdecl sym_mat3_from_euler_const_005b8c40(void* dst, float yaw, float pitch, float roll) {
    auto* m = sym_arr(dst);
    const float ca = std::cos(yaw);
    const float sa = std::sin(yaw);
    const float cb = std::cos(pitch);
    const float sb = std::sin(pitch);
    const float cc = std::cos(roll);
    const float sc = std::sin(roll);

    sym_set_constant_0057ca60(&m[0], cb * ca);
    sym_set_constant_0057ca60(&m[1], (sc * sb) * ca - cc * sa);
    sym_set_constant_0057ca60(&m[2], (cc * sb) * ca + sc * sa);
    sym_set_constant_0057ca60(&m[3], cb * sa);
    sym_set_constant_0057ca60(&m[4], (sc * sb) * sa + cc * ca);
    sym_set_constant_0057ca60(&m[5], (cc * sb) * sa - sc * ca);
    sym_set_constant_0057ca60(&m[6], -sb);
    sym_set_constant_0057ca60(&m[7], sc * cb);
    sym_set_constant_0057ca60(&m[8], cc * cb);
}

// ---------------------------------------------------------------------------
// Symbolic 6x6 matrix operations (Main 005B8D90..005B9588).
// ---------------------------------------------------------------------------
void __cdecl sym_mat6_copy_005b8d90(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    for (int i = 0; i < 36; ++i)
        sym_copy(&d[i], &s[i]);
}

void __cdecl sym_mat6_add_005b8dd0(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    for (int i = 0; i < 36; ++i)
        sym_add(&d[i], &ma[i], &mb[i]);
}

void __cdecl sym_mat6_sub_005b8e20(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    for (int i = 0; i < 36; ++i)
        sym_sub(&d[i], &ma[i], &mb[i]);
}

void __cdecl sym_mat6_scale_005b8e70(void* dst, void* scalar, void* mat) {
    auto* d = sym_arr(dst);
    auto* m = sym_arr(mat);
    for (int i = 0; i < 36; ++i)
        sym_mul(&d[i], scalar, &m[i]);
}

void __cdecl sym_mat6_mul_005b8ec0(void* dst, void* a, void* b) {
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    static float* tmp_out[36]{};
    auto* out = (dst == a || dst == b) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            auto* cell = &out[r * 6 + c];
            sym_mul(cell, &ma[r * 6 + 0], &mb[0 * 6 + c]);
            for (int k = 1; k < 6; ++k) {
                sym_mul(&prod, &ma[r * 6 + k], &mb[k * 6 + c]);
                sym_add_inplace(cell, &prod);
            }
            sym_touch_variable_0057cb80(cell);
        }
    }
    if (out != sym_arr(dst))
        sym_mat6_copy_005b8d90(dst, out);
}

void __cdecl sym_mat6_mul_vec6_005b8fd0(void* dst, void* mat, void* vec) {
    auto* m = sym_arr(mat);
    auto* v = sym_arr(vec);
    static float* tmp_out[6]{};
    auto* out = (dst == vec) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 6; ++r) {
        auto* cell = &out[r];
        sym_mul(cell, &m[r * 6 + 0], &v[0]);
        for (int k = 1; k < 6; ++k) {
            sym_mul(&prod, &m[r * 6 + k], &v[k]);
            sym_add_inplace(cell, &prod);
        }
        sym_touch_variable_0057cb80(cell);
    }
    if (out != sym_arr(dst))
        sym_vec6_copy_005b7fe0(dst, out);
}

void __cdecl sym_mat6_transpose_005b90a0(void* dst, void* src) {
    auto* d = sym_arr(dst);
    auto* s = sym_arr(src);
    if (d == s) {
        static float* tmp{};
        for (int r = 0; r < 6; ++r) {
            for (int c = r + 1; c < 6; ++c) {
                sym_copy(&tmp, &s[r * 6 + c]);
                sym_copy(&d[r * 6 + c], &s[c * 6 + r]);
                sym_copy(&d[c * 6 + r], &tmp);
            }
        }
    } else {
        for (int r = 0; r < 6; ++r) {
            for (int c = 0; c < 6; ++c)
                sym_copy(&d[r * 6 + c], &s[c * 6 + r]);
        }
    }
}

void __cdecl sym_mat6_mul_transpose_005b9210(void* dst, void* a, void* b) {
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    static float* tmp_out[36]{};
    auto* out = (dst == a || dst == b) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            auto* cell = &out[r * 6 + c];
            sym_mul(cell, &ma[r * 6 + 0], &mb[c * 6 + 0]);
            for (int k = 1; k < 6; ++k) {
                sym_mul(&prod, &ma[r * 6 + k], &mb[c * 6 + k]);
                sym_add_inplace(cell, &prod);
            }
            sym_touch_variable_0057cb80(cell);
        }
    }
    if (out != sym_arr(dst))
        sym_mat6_copy_005b8d90(dst, out);
}

void __cdecl sym_mat6_transpose_mul_005b9320(void* dst, void* a, void* b) {
    auto* ma = sym_arr(a);
    auto* mb = sym_arr(b);
    static float* tmp_out[36]{};
    auto* out = (dst == a || dst == b) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            auto* cell = &out[r * 6 + c];
            sym_mul(cell, &ma[0 * 6 + r], &mb[0 * 6 + c]);
            for (int k = 1; k < 6; ++k) {
                sym_mul(&prod, &ma[k * 6 + r], &mb[k * 6 + c]);
                sym_add_inplace(cell, &prod);
            }
            sym_touch_variable_0057cb80(cell);
        }
    }
    if (out != sym_arr(dst))
        sym_mat6_copy_005b8d90(dst, out);
}

void __cdecl sym_mat6_transpose_mul_vec6_005b9420(void* dst, void* mat, void* vec) {
    auto* m = sym_arr(mat);
    auto* v = sym_arr(vec);
    static float* tmp_out[6]{};
    auto* out = (dst == vec) ? tmp_out : sym_arr(dst);
    static float* prod{};
    for (int r = 0; r < 6; ++r) {
        auto* cell = &out[r];
        sym_mul(cell, &m[0 * 6 + r], &v[0]);
        for (int k = 1; k < 6; ++k) {
            sym_mul(&prod, &m[k * 6 + r], &v[k]);
            sym_add_inplace(cell, &prod);
        }
        sym_touch_variable_0057cb80(cell);
    }
    if (out != sym_arr(dst))
        sym_vec6_copy_005b7fe0(dst, out);
}

void __cdecl sym_mat6_from_blocks_005b94e0(void* dst, void* tl, void* tr, void* bl, void* br) {
    auto* d = sym_arr(dst);
    auto* m_tl = sym_arr(tl);
    auto* m_tr = sym_arr(tr);
    auto* m_bl = sym_arr(bl);
    auto* m_br = sym_arr(br);
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            sym_copy(&d[r * 6 + c], &m_tl[r * 3 + c]);
            sym_copy(&d[r * 6 + (c + 3)], &m_tr[r * 3 + c]);
            sym_copy(&d[(r + 3) * 6 + c], &m_bl[r * 3 + c]);
            sym_copy(&d[(r + 3) * 6 + (c + 3)], &m_br[r * 3 + c]);
        }
    }
}

// ---------------------------------------------------------------------------
// Symbolic quaternion operations (Main 005B9590..005B978D).
// ---------------------------------------------------------------------------
void __cdecl sym_quat_normalize_005b9590(void* quat) {
    auto* q = sym_arr(quat);
    static float* norm_sq{};
    static float* w_sq{};
    sym_vec3_dot_005b7e30(&norm_sq, q, q);
    sym_mul(&w_sq, &q[3], &q[3]);
    sym_add(&norm_sq, &norm_sq, &w_sq);
    sym_sqrt(&norm_sq, &norm_sq);
    sym_recip(&norm_sq, &norm_sq);
    sym_vec3_scale_005b7df0(q, &norm_sq, q);
    sym_mul(&q[3], &norm_sq, &q[3]);
}

void __cdecl sym_quat_add_005b9620(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* qa = sym_arr(a);
    auto* qb = sym_arr(b);
    sym_add(&d[3], &qa[3], &qb[3]);
    sym_vec3_add_005b7d70(d, qa, qb);
}

void __cdecl sym_quat_mul_005b9660(void* dst, void* a, void* b) {
    auto* d = sym_arr(dst);
    auto* qa = sym_arr(a);
    auto* qb = sym_arr(b);
    static float* tmp_w{};
    static float* dot_ab{};
    static float* term1[3]{};
    static float* cross_ab[3]{};

    const bool aliased = (dst == a || dst == b);
    auto* w_target = aliased ? &tmp_w : &d[3];

    sym_mul(w_target, &qa[3], &qb[3]);
    sym_vec3_dot_005b7e30(&dot_ab, qa, qb);
    sym_sub(w_target, w_target, &dot_ab);

    sym_vec3_scale_005b7df0(term1, &qb[3], qa);
    sym_vec3_cross_005b7e90(cross_ab, qa, qb);
    sym_vec3_scale_005b7df0(d, &qa[3], qb);
    sym_vec3_add_005b7d70(d, d, term1);
    sym_vec3_add_005b7d70(d, d, cross_ab);

    if (aliased)
        sym_copy(&d[3], &tmp_w);
}

// ---------------------------------------------------------------------------
// Internal Featherstone ABA & RK2 compiler passes (Main 005B2CD0..005B483C).
// ---------------------------------------------------------------------------
namespace {

// Main 005B2CD0: recursively exports 45-DOF state from tree into 00E847C8 cursor.
void __cdecl export_body_state_005b2cd0(void* body) {
    auto*& cursor = mb_field<float*>(kStateCursorVa);
    const std::uint32_t flags = body_field<std::uint32_t>(body, 0x40u);
    const std::int32_t presc = static_cast<std::int32_t>((flags >> 7u) & 7u) - 1;

    if ((flags & 1u) != 0u || presc == 0) {
        *cursor++ = *body_field<float*>(body, 0x2cdu);
        *cursor++ = *body_field<float*>(body, 0x385u);
    }
    if ((flags & 2u) != 0u || presc == 1) {
        *cursor++ = *body_field<float*>(body, 0x2d1u);
        *cursor++ = *body_field<float*>(body, 0x389u);
    }
    if ((flags & 4u) != 0u || presc == 2) {
        *cursor++ = *body_field<float*>(body, 0x2d5u);
        *cursor++ = *body_field<float*>(body, 0x38du);
    }

    if (presc > 2) {
        *cursor++ = *body_field<float*>(body, 0x35du);
        const std::uint32_t idx = (flags >> 7u) & 7u;
        *cursor++ = *body_field<float*>(body, 0x381u + idx * 4u);
    } else if ((flags & 0x18u) != 0u) {
        *cursor++ = *body_field<float*>(body, 0x35du);
        const std::uint32_t axis = (flags >> 3u) & 3u;
        *cursor++ = *body_field<float*>(body, 0x38du + axis * 4u);
    } else if ((flags & 0x20u) != 0u) {
        *cursor++ = *body_field<float*>(body, 0x35du);
        *cursor++ = *body_field<float*>(body, 0x361u);
        *cursor++ = *body_field<float*>(body, 0x365u);
        *cursor++ = *body_field<float*>(body, 0x369u);
        *cursor++ = *body_field<float*>(body, 0x391u);
        *cursor++ = *body_field<float*>(body, 0x395u);
        *cursor++ = *body_field<float*>(body, 0x399u);
    }
    visit_children_005b2ef0(body, &export_body_state_005b2cd0);
}

// Main 005B2FB0: commits cur_* state back into saved_* and updates saved_momentum = I * v_world.
void __cdecl commit_body_state_005b2fb0(void* body) {
    sym_vec3_copy_005b7d10(body_ptr(body, 0x1e5u), body_ptr(body, 0x2cdu));
    sym_vec3_copy_005b7d10(body_ptr(body, 0x215u), body_ptr(body, 0x2fdu));
    sym_mat3_copy_005b8180(body_ptr(body, 0x221u), body_ptr(body, 0x309u));
    sym_vec3_copy_005b7d10(body_ptr(body, 0x245u), body_ptr(body, 0x32du));
    sym_mat3_copy_005b8180(body_ptr(body, 0x251u), body_ptr(body, 0x339u));
    sym_vec3_copy_005b7d10(body_ptr(body, 0x275u), body_ptr(body, 0x35du));
    sym_copy(body_ptr(body, 0x281u), body_ptr(body, 0x369u));
    sym_mat6_mul_vec6_005b8fd0(body_ptr(body, 0x285u), body_ptr(body, 0x125u), body_ptr(body, 0x3cdu));
    sym_vec6_copy_005b7fe0(body_ptr(body, 0x29du), body_ptr(body, 0x385u));
    sym_vec6_copy_005b7fe0(body_ptr(body, 0x2b5u), body_ptr(body, 0x39du));
    visit_children_005b2ef0(body, &commit_body_state_005b2fb0);
}

// Main 005B32E0: builds 6x6 spatial transform from parent to child at body+0x3E5.
void __cdecl build_spatial_transform_005b32e0(void* body) {
    static float* r_vec[3]{};
    static float* r_skew[9]{};
    static float* r_parent[9]{};
    static float* r_child[9]{};

    sym_mat3_mul_vec3_005b8370(r_vec, body_ptr(body, 0x1c1u), body_ptr(body, 0x2cdu));
    sym_vec3_add_005b7d70(r_vec, r_vec, body_ptr(body, 0x1b5u));
    sym_mat3_skew_005b8880(r_skew, r_vec);
    sym_mat3_mul_005b8260(r_skew, r_skew, body_ptr(body, 0x1c1u));

    void* const parent = body_field<void*>(body, 0x6du);
    sym_mat3_mul_005b8260(r_parent, body_ptr(parent, 0x2d9u), body_ptr(body, 0x1c1u));
    sym_mat3_mul_005b8260(r_child, body_ptr(body, 0x1c1u), body_ptr(body, 0x2d9u));
    sym_mat6_from_blocks_005b94e0(body_ptr(body, 0x3e5u), r_parent, sym_mat3_zero_006f7484, r_skew, r_child);
}

// Main 005B31A0: Featherstone backward pass root.
void __cdecl aba_backward_root_005b31a0(void* body) {
    sym_vec6_copy_005b7fe0(body_ptr(body, 0x39du), sym_vec6_zero_006f746c);
    sym_mat6_copy_005b8d90(body_ptr(body, 0x475u), body_ptr(body, 0x125u));
    visit_children_005b2ef0(body, &aba_backward_child_005b31e0);
}

// Main 005B31E0: Featherstone backward pass child (post-order articulation to parent).
void __cdecl aba_backward_child_005b31e0(void* body) {
    sym_vec6_copy_005b7fe0(body_ptr(body, 0x39du), sym_vec6_zero_006f746c);
    sym_mat6_copy_005b8d90(body_ptr(body, 0x475u), body_ptr(body, 0x125u));
    visit_children_005b2ef0(body, &aba_backward_child_005b31e0);

    build_spatial_transform_005b32e0(body);

    static float* mat_tmp[36]{};
    static float* p_tmp[6]{};
    static float* pv_tmp[6]{};
    static float* ia_parent[36]{};

    void* const mask = body_ptr(body, 0x95u);
    void* const xform = body_ptr(body, 0x3e5u);
    void* const ia = body_ptr(body, 0x475u);

    sym_mat6_mul_005b8ec0(mat_tmp, mask, ia);
    sym_mat6_mul_005b8ec0(mat_tmp, xform, mat_tmp);

    sym_mat6_mul_vec6_005b8fd0(p_tmp, mask, body_ptr(body, 0x36du));
    sym_mat6_mul_vec6_005b8fd0(p_tmp, xform, p_tmp);
    sym_mat6_mul_vec6_005b8fd0(pv_tmp, mat_tmp, body_ptr(body, 0x385u));
    sym_vec6_sub_005b8080(p_tmp, p_tmp, pv_tmp);

    sym_mat6_mul_transpose_005b9210(ia_parent, mat_tmp, xform);

    void* const parent = body_field<void*>(body, 0x6du);
    sym_vec6_add_005b8040(body_ptr(parent, 0x36du), body_ptr(parent, 0x36du), p_tmp);
    sym_mat6_add_005b8dd0(body_ptr(parent, 0x475u), body_ptr(parent, 0x475u), ia_parent);
}

// Main 005B3490: symbolic Doolittle LU decomposition on n x n submatrix indexed by dofs.
void __cdecl sym_lu_decompose_005b3490(void* lu_out, void* mat_in, std::int32_t n, const std::int32_t* dofs) {
    auto* lu = sym_arr(lu_out);
    auto* mat = sym_arr(mat_in);
    static float* sum{};
    static float* prod{};

    for (std::int32_t j = 0; j < n; ++j) {
        const std::int32_t dj = dofs[j];
        for (std::int32_t i = 0; i < j; ++i) {
            const std::int32_t di = dofs[i];
            sym_copy(&sum, &mat[di * 6 + dj]);
            for (std::int32_t k = 0; k < i; ++k) {
                const std::int32_t dk = dofs[k];
                sym_mul(&prod, &lu[di * 6 + dk], &lu[dk * 6 + dj]);
                sym_sub(&sum, &sum, &prod);
            }
            sym_copy(&lu[di * 6 + dj], &sum);
        }
        for (std::int32_t i = j; i < n; ++i) {
            const std::int32_t di = dofs[i];
            sym_copy(&sum, &mat[di * 6 + dj]);
            for (std::int32_t k = 0; k < j; ++k) {
                const std::int32_t dk = dofs[k];
                sym_mul(&prod, &lu[di * 6 + dk], &lu[dk * 6 + dj]);
                sym_sub(&sum, &sum, &prod);
            }
            sym_copy(&lu[di * 6 + dj], &sum);
        }
        if (j != n - 1) {
            sym_recip(&prod, &lu[dj * 6 + dj]);
            for (std::int32_t i = j + 1; i < n; ++i) {
                const std::int32_t di = dofs[i];
                sym_mul(&lu[di * 6 + dj], &lu[di * 6 + dj], &prod);
            }
        }
    }
}

// Main 005B36C0: symbolic LU forward/backward substitution on n x n submatrix.
void __cdecl sym_lu_solve_005b36c0(void* x_out, void* lu_in, void* b_in, std::int32_t n, const std::int32_t* dofs) {
    auto* x = sym_arr(x_out);
    auto* lu = sym_arr(lu_in);
    auto* b = sym_arr(b_in);
    static float* sum{};
    static float* prod{};

    for (std::int32_t i = 0; i < n; ++i) {
        const std::int32_t di = dofs[i];
        sym_copy(&sum, &b[di]);
        for (std::int32_t j = 0; j < i; ++j) {
            const std::int32_t dj = dofs[j];
            sym_mul(&prod, &lu[di * 6 + dj], &x[dj]);
            sym_sub(&sum, &sum, &prod);
        }
        sym_copy(&x[di], &sum);
    }
    for (std::int32_t i = n - 1; i >= 0; --i) {
        const std::int32_t di = dofs[i];
        sym_copy(&sum, &x[di]);
        for (std::int32_t j = i + 1; j < n; ++j) {
            const std::int32_t dj = dofs[j];
            sym_mul(&prod, &lu[di * 6 + dj], &x[dj]);
            sym_sub(&sum, &sum, &prod);
        }
        sym_recip(&prod, &lu[di * 6 + di]);
        sym_mul(&x[di], &prod, &sum);
    }
}

// Main 005B3390: Featherstone forward pass root.
void __cdecl aba_forward_root_005b3390(void* body) {
    const std::int32_t n_dof = body_field<std::int32_t>(body, 0x79u);
    if (n_dof > 0) {
        static float* free_mask[36]{};
        static float* rhs[6]{};
        static float* lhs[36]{};
        sym_mat6_sub_005b8e20(free_mask, sym_mat6_ident_006f74d0, body_ptr(body, 0x95u));
        sym_mat6_mul_vec6_005b8fd0(rhs, free_mask, body_ptr(body, 0x36du));
        sym_mat6_mul_005b8ec0(lhs, free_mask, body_ptr(body, 0x475u));

        const auto* const dofs = reinterpret_cast<const std::int32_t*>(body_ptr(body, 0x7du));
        if (n_dof == 1) {
            const std::int32_t d0 = dofs[0];
            static float* inv_diag{};
            sym_recip(&inv_diag, &lhs[d0 * 7]);
            sym_mul(&sym_arr(body_ptr(body, 0x385u))[d0], &inv_diag, &rhs[d0]);
        } else {
            static float* lu[36]{};
            sym_lu_decompose_005b3490(lu, lhs, n_dof, dofs);
            sym_lu_solve_005b36c0(body_ptr(body, 0x385u), lu, rhs, n_dof, dofs);
        }
        sym_vec6_copy_005b7fe0(body_ptr(body, 0x3cdu), body_ptr(body, 0x385u));
    }
    visit_children_005b2ef0(body, &aba_forward_child_005b3850);
}

// Main 005B3850: Featherstone forward pass child.
void __cdecl aba_forward_child_005b3850(void* body) {
    void* const parent = body_field<void*>(body, 0x6du);
    void* const v_world = body_ptr(body, 0x3cdu);
    sym_mat6_transpose_mul_vec6_005b9420(v_world, body_ptr(body, 0x3e5u), body_ptr(parent, 0x3cdu));

    const std::int32_t n_dof = body_field<std::int32_t>(body, 0x79u);
    if (n_dof > 0) {
        static float* free_mask[36]{};
        static float* rhs[6]{};
        static float* lhs[36]{};
        static float* bias[6]{};
        sym_mat6_sub_005b8e20(free_mask, sym_mat6_ident_006f74d0, body_ptr(body, 0x95u));
        sym_mat6_mul_vec6_005b8fd0(rhs, free_mask, body_ptr(body, 0x36du));
        sym_mat6_mul_005b8ec0(lhs, free_mask, body_ptr(body, 0x475u));
        sym_mat6_mul_vec6_005b8fd0(bias, lhs, v_world);
        sym_vec6_sub_005b8080(rhs, rhs, bias);

        const auto* const dofs = reinterpret_cast<const std::int32_t*>(body_ptr(body, 0x7du));
        if (n_dof == 1) {
            const std::int32_t d0 = dofs[0];
            static float* inv_diag{};
            sym_recip(&inv_diag, &lhs[d0 * 7]);
            sym_mul(&sym_arr(body_ptr(body, 0x385u))[d0], &inv_diag, &rhs[d0]);
        } else {
            static float* lu[36]{};
            sym_lu_decompose_005b3490(lu, lhs, n_dof, dofs);
            sym_lu_solve_005b36c0(body_ptr(body, 0x385u), lu, rhs, n_dof, dofs);
        }
        sym_vec6_add_005b8040(v_world, v_world, body_ptr(body, 0x385u));
    }
    visit_children_005b2ef0(body, &aba_forward_child_005b3850);
}

// Main 005B3180: Featherstone backward + forward velocity solve.
void __cdecl update_kinematics_and_aba_005b3180(void* chassis) {
    aba_backward_root_005b31a0(chassis);
    aba_forward_root_005b3390(chassis);
}

// Main 005B3990: force evaluation entry (tires + all vehicle forces).
void __cdecl eval_all_forces_005b3990() {
    eval_tire_forces_0055f8e0();
    eval_vehicle_forces_00560680();
}

// Main 005B3A90: consumes prescribed translation DOF from 00E84664 if present.
std::int32_t __cdecl read_prescribed_trans_005b3a90(void* body) {
    const std::uint32_t flags = body_field<std::uint32_t>(body, 0x40u);
    const std::int32_t axis = static_cast<std::int32_t>((flags >> 7u) & 7u) - 1;
    if (axis < 0 || axis > 2)
        return 0;
    auto*& cursor = mb_field<float**>(kInputCursorVa);
    float** const src = cursor++;
    sym_copy(body_ptr(body, 0x2cdu + static_cast<std::uint32_t>(axis) * 4u), src);
    return 1;
}

// Main 005B3C60: consumes prescribed rotation DOF from 00E84664 if present.
std::int32_t __cdecl read_prescribed_rot_005b3c60(void* body) {
    const std::uint32_t flags = body_field<std::uint32_t>(body, 0x40u);
    const std::int32_t axis = static_cast<std::int32_t>((flags >> 7u) & 7u) - 1;
    if (axis < 3 || axis > 5)
        return 0;
    auto*& cursor = mb_field<float**>(kInputCursorVa);
    float** const src = cursor++;
    sym_copy(body_ptr(body, 0x35du), src);
    return 1;
}

// Main 005B3AE0: integrates orientation (quaternion or 1-DOF angle) and updates cur_local_rot & cur_world_rot.
void __cdecl step_orient_005b3ae0(void* body, void* vel, void* dt) {
    const std::uint32_t flags = body_field<std::uint32_t>(body, 0x40u);
    const std::int32_t presc = static_cast<std::int32_t>((flags >> 7u) & 7u) - 1;

    if ((flags & 0x18u) == 0u && presc <= 2) {
        if ((flags & 0x20u) != 0u) {
            static float* dq[4]{};
            sym_copy(&dq[3], &sym_const_zero_0074fd80);
            sym_vec3_scale_005b7df0(dq, &sym_const_half_0074fd90, &sym_arr(vel)[3]);
            sym_vec3_scale_005b7df0(dq, dt, dq);
            sym_quat_mul_005b9660(dq, body_ptr(body, 0x275u), dq);
            sym_quat_add_005b9620(body_ptr(body, 0x35du), body_ptr(body, 0x275u), dq);
            sym_quat_normalize_005b9590(body_ptr(body, 0x35du));
            sym_mat3_from_quat_005b8920(body_ptr(body, 0x2d9u), body_ptr(body, 0x35du));
            sym_mat3_mul_005b8260(body_ptr(body, 0x339u), body_ptr(body, 0x309u), body_ptr(body, 0x2d9u));
            return;
        }
        sym_mat3_copy_005b8180(body_ptr(body, 0x2d9u), sym_mat3_ident_006f74a8);
        sym_mat3_copy_005b8180(body_ptr(body, 0x339u), body_ptr(body, 0x309u));
        return;
    }

    std::int32_t rot_axis = 0;
    if (read_prescribed_rot_005b3c60(body) != 0) {
        rot_axis = static_cast<std::int32_t>((flags >> 7u) & 7u) - 4;
    } else {
        rot_axis = static_cast<std::int32_t>((flags >> 3u) & 3u) - 1;
        static float* d_ang{};
        sym_mul(&d_ang, dt, &sym_arr(vel)[3 + rot_axis]);
        sym_add_wrap_pi(body_ptr(body, 0x35du), body_ptr(body, 0x275u), &d_ang);
    }

    if ((flags & 0x40u) != 0u) {
        sym_mat3_copy_005b8180(body_ptr(body, 0x2d9u), sym_mat3_ident_006f74a8);
        sym_mat3_copy_005b8180(body_ptr(body, 0x339u), body_ptr(body, 0x309u));
    } else {
        sym_mat3_axis_angle_005b8b50(body_ptr(body, 0x2d9u), rot_axis, body_ptr(body, 0x35du));
        sym_mat3_mul_005b8260(body_ptr(body, 0x339u), body_ptr(body, 0x309u), body_ptr(body, 0x2d9u));
    }
}

// Main 005B39E0: integrates root body position & orientation.
void __cdecl step_pos_root_005b39e0(void* body, void* vel, void* dt) {
    if (read_prescribed_trans_005b3a90(body) == 0) {
        static float* dp[3]{};
        sym_vec3_scale_005b7df0(dp, dt, vel);
        sym_vec3_add_005b7d70(body_ptr(body, 0x2cdu), body_ptr(body, 0x1e5u), dp);
    }
    sym_mat3_copy_005b8180(body_ptr(body, 0x309u), body_ptr(body, 0x1c1u));
    sym_vec3_copy_005b7d10(body_ptr(body, 0x2fdu), body_ptr(body, 0x1b5u));

    static float* world_disp[3]{};
    sym_mat3_mul_vec3_005b8370(world_disp, body_ptr(body, 0x309u), body_ptr(body, 0x2cdu));
    sym_vec3_add_005b7d70(body_ptr(body, 0x32du), world_disp, body_ptr(body, 0x2fdu));
    step_orient_005b3ae0(body, vel, dt);
}

// Main 005B3D80: integrates child body position & orientation relative to parent.
void __cdecl step_pos_child_005b3d80(void* body, void* vel, void* dt) {
    if (read_prescribed_trans_005b3a90(body) == 0) {
        static float* dp[3]{};
        sym_vec3_scale_005b7df0(dp, dt, vel);
        sym_vec3_add_005b7d70(body_ptr(body, 0x2cdu), body_ptr(body, 0x1e5u), dp);
    }
    void* const parent = body_field<void*>(body, 0x6du);
    sym_mat3_mul_005b8260(body_ptr(body, 0x309u), body_ptr(parent, 0x339u), body_ptr(body, 0x1c1u));

    static float* tmp[3]{};
    sym_mat3_mul_vec3_005b8370(tmp, body_ptr(parent, 0x339u), body_ptr(body, 0x1b5u));
    sym_vec3_add_005b7d70(body_ptr(body, 0x2fdu), tmp, body_ptr(parent, 0x32du));

    sym_mat3_mul_vec3_005b8370(tmp, body_ptr(body, 0x309u), body_ptr(body, 0x2cdu));
    sym_vec3_add_005b7d70(body_ptr(body, 0x32du), tmp, body_ptr(body, 0x2fdu));
    step_orient_005b3ae0(body, vel, dt);
}

// Main 005B3CB0: integrates spatial momentum and rotates into updated body frames.
void __cdecl step_momentum_005b3cb0(void* body, void* force, void* dt) {
    static float* dp[6]{};
    static float* r_delta[9]{};
    sym_vec6_scale_005b80c0(dp, dt, force);
    sym_vec6_add_005b8040(body_ptr(body, 0x36du), body_ptr(body, 0x285u), dp);

    sym_mat3_transpose_mul_005b86c0(r_delta, body_ptr(body, 0x309u), body_ptr(body, 0x221u));
    sym_mat3_mul_vec3_005b8370(body_ptr(body, 0x36du), r_delta, body_ptr(body, 0x36du));

    sym_mat3_transpose_mul_005b86c0(r_delta, body_ptr(body, 0x339u), body_ptr(body, 0x251u));
    sym_mat3_mul_vec3_005b8370(body_ptr(body, 0x379u), r_delta, body_ptr(body, 0x379u));
}

// Main 005B39A0 / 005B3D40: RK2 step 1 (full dt Euler predictor).
void __cdecl step1_child_005b3d40(void* body) {
    step_pos_child_005b3d80(body, body_ptr(body, 0x29du), &sym_const_dt_0074fd9c);
    step_momentum_005b3cb0(body, body_ptr(body, 0x2b5u), &sym_const_dt_0074fd9c);
    visit_children_005b2ef0(body, &step1_child_005b3d40);
}

void __cdecl step1_root_005b39a0(void* chassis) {
    step_pos_root_005b39e0(chassis, body_ptr(chassis, 0x29du), &sym_const_dt_0074fd9c);
    step_momentum_005b3cb0(chassis, body_ptr(chassis, 0x2b5u), &sym_const_dt_0074fd9c);
    visit_children_005b2ef0(chassis, &step1_child_005b3d40);
}

// Main 005B3E50 / 005B3ED0: RK2 step 2 (trapezoidal corrector using dt/2).
void __cdecl step2_child_005b3ed0(void* body) {
    static float* sum_v[6]{};
    sym_vec6_add_005b8040(sum_v, body_ptr(body, 0x29du), body_ptr(body, 0x385u));
    step_pos_child_005b3d80(body, sum_v, &sym_const_half_dt_0074fda4);
    step_momentum_005b3cb0(body, body_ptr(body, 0x2b5u), &sym_const_half_dt_0074fda4);
    sym_vec6_scale_005b80c0(sum_v, &sym_const_half_dt_0074fda4, body_ptr(body, 0x39du));
    sym_vec6_add_005b8040(body_ptr(body, 0x36du), body_ptr(body, 0x36du), sum_v);
    visit_children_005b2ef0(body, &step2_child_005b3ed0);
}

void __cdecl step2_root_005b3e50(void* chassis) {
    static float* sum_v[6]{};
    sym_vec6_add_005b8040(sum_v, body_ptr(chassis, 0x29du), body_ptr(chassis, 0x385u));
    step_pos_root_005b39e0(chassis, sum_v, &sym_const_half_dt_0074fda4);
    step_momentum_005b3cb0(chassis, body_ptr(chassis, 0x2b5u), &sym_const_half_dt_0074fda4);
    sym_vec6_scale_005b80c0(sum_v, &sym_const_half_dt_0074fda4, body_ptr(chassis, 0x39du));
    sym_vec6_add_005b8040(body_ptr(chassis, 0x36du), body_ptr(chassis, 0x36du), sum_v);
    visit_children_005b2ef0(chassis, &step2_child_005b3ed0);
}

// Main 005B3F50 / 005B3FD0: Mode 0 sparsity analysis pass across the whole tree + wheels + forces.
void __cdecl analyze_pass_child_005b3fd0(void* body) {
    sym_vec6_copy_005b7fe0(body_ptr(body, 0x385u), body_ptr(body, 0x29du));
    sym_vec6_copy_005b7fe0(body_ptr(body, 0x2b5u), sym_vec6_zero_006f746c);
    sym_vec6_copy_005b7fe0(body_ptr(body, 0x39du), body_ptr(body, 0x2b5u));
    step_pos_child_005b3d80(body, body_ptr(body, 0x29du), &sym_const_dt_0074fd9c);
    build_spatial_transform_005b32e0(body);

    void* const parent = body_field<void*>(body, 0x6du);
    void* const v_world = body_ptr(body, 0x3cdu);
    sym_mat6_transpose_mul_vec6_005b9420(v_world, body_ptr(body, 0x3e5u), body_ptr(parent, 0x3cdu));
    sym_vec6_add_005b8040(v_world, v_world, body_ptr(body, 0x385u));
    visit_children_005b2ef0(body, &analyze_pass_child_005b3fd0);
}

void __cdecl analyze_pass_root_005b3f50(void* chassis) {
    sym_vec6_copy_005b7fe0(body_ptr(chassis, 0x385u), body_ptr(chassis, 0x29du));
    sym_vec6_copy_005b7fe0(body_ptr(chassis, 0x2b5u), sym_vec6_zero_006f746c);
    sym_vec6_copy_005b7fe0(body_ptr(chassis, 0x39du), body_ptr(chassis, 0x2b5u));
    step_pos_root_005b39e0(chassis, body_ptr(chassis, 0x29du), &sym_const_dt_0074fd9c);
    sym_vec6_copy_005b7fe0(body_ptr(chassis, 0x3cdu), body_ptr(chassis, 0x385u));
    visit_children_005b2ef0(chassis, &analyze_pass_child_005b3fd0);
    for (std::int32_t w = 0; w < 4; ++w)
        eval_wheel_contact_0055d9c0(w);
    eval_all_forces_005b3990();
}

// Main 005B4060: initializes symbolic offsets, local rotations, constraint masks,
// DOF tables, and spatial inertia matrices for every body in the tree.
void __cdecl init_body_symbols_005b4060(void* body) {
    sym_set_constant_0057ca60(body_ptr(body, 0x1b5u), body_field<float>(body, 0x44u));
    sym_set_constant_0057ca60(body_ptr(body, 0x1b9u), body_field<float>(body, 0x48u));
    if (body_field<std::uint8_t>(body, 0x50u) != 0u)
        sym_write_var_0057c990(body_ptr(body, 0x1bdu), body_field<float>(body, 0x4cu));
    else
        sym_set_constant_0057ca60(body_ptr(body, 0x1bdu), body_field<float>(body, 0x4cu));

    sym_mat3_from_euler_const_005b8c40(
        body_ptr(body, 0x1c1u),
        body_field<float>(body, 0x51u) * kDegToRad,
        body_field<float>(body, 0x55u) * kDegToRad,
        body_field<float>(body, 0x59u) * kDegToRad);

    auto* const mask = sym_arr(body_ptr(body, 0x95u));
    for (int i = 0; i < 6; ++i)
        sym_set_constant_0057ca60(&mask[i * 7], 1.0f);

    const std::uint32_t flags = body_field<std::uint32_t>(body, 0x40u);
    const std::int32_t presc = static_cast<std::int32_t>((flags >> 7u) & 7u) - 1;
    auto& n_dof = body_field<std::int32_t>(body, 0x79u);
    auto* const dofs = reinterpret_cast<std::int32_t*>(body_ptr(body, 0x7du));
    n_dof = 0;

    for (std::int32_t axis = 0; axis < 3; ++axis) {
        const std::uint32_t pos_off = 0x1e5u + static_cast<std::uint32_t>(axis) * 4u;
        const std::uint32_t vel_off = 0x29du + static_cast<std::uint32_t>(axis) * 4u;
        if ((flags & (1u << axis)) != 0u) {
            sym_write_var_0057c990(body_ptr(body, pos_off), 0.0f);
            sym_write_var_0057c990(body_ptr(body, vel_off), 0.0f);
            sym_set_constant_0057ca60(&mask[axis * 7], 0.0f);
            dofs[n_dof++] = axis;
        } else if (presc == axis) {
            sym_write_var_0057c990(body_ptr(body, pos_off), 0.0f);
            sym_write_var_0057c990(body_ptr(body, vel_off), 0.0f);
        } else {
            sym_set_constant_0057ca60(body_ptr(body, pos_off), 0.0f);
            sym_set_constant_0057ca60(body_ptr(body, vel_off), 0.0f);
        }
    }

    sym_set_constant_0057ca60(body_ptr(body, 0x275u), 0.0f);
    sym_set_constant_0057ca60(body_ptr(body, 0x279u), 0.0f);
    sym_set_constant_0057ca60(body_ptr(body, 0x27du), 0.0f);
    sym_set_constant_0057ca60(body_ptr(body, 0x281u), 1.0f);
    sym_set_constant_0057ca60(body_ptr(body, 0x2a9u), 0.0f);
    sym_set_constant_0057ca60(body_ptr(body, 0x2adu), 0.0f);
    sym_set_constant_0057ca60(body_ptr(body, 0x2b1u), 0.0f);

    if (presc > 2) {
        sym_write_var_0057c990(body_ptr(body, 0x275u), 0.0f);
        const std::uint32_t idx = (flags >> 7u) & 7u;
        sym_write_var_0057c990(body_ptr(body, 0x299u + idx * 4u), 0.0f);
    } else if ((flags & 0x18u) != 0u) {
        const std::int32_t axis = static_cast<std::int32_t>((flags >> 3u) & 3u) - 1;
        sym_write_var_0057c990(body_ptr(body, 0x275u), 0.0f);
        sym_write_var_0057c990(body_ptr(body, 0x2a9u + static_cast<std::uint32_t>(axis) * 4u), 0.0f);
        sym_set_constant_0057ca60(&mask[(3 + axis) * 7], 0.0f);
        dofs[n_dof++] = 3 + axis;
    } else if ((flags & 0x20u) != 0u) {
        sym_write_var_0057c990(body_ptr(body, 0x275u), 0.0f);
        sym_write_var_0057c990(body_ptr(body, 0x279u), 0.0f);
        sym_write_var_0057c990(body_ptr(body, 0x27du), 0.0f);
        sym_write_var_0057c990(body_ptr(body, 0x281u), 1.0f);
        sym_write_var_0057c990(body_ptr(body, 0x2a9u), 0.0f);
        sym_write_var_0057c990(body_ptr(body, 0x2adu), 0.0f);
        sym_write_var_0057c990(body_ptr(body, 0x2b1u), 0.0f);
        sym_set_constant_0057ca60(&mask[3 * 7], 0.0f);
        sym_set_constant_0057ca60(&mask[4 * 7], 0.0f);
        sym_set_constant_0057ca60(&mask[5 * 7], 0.0f);
        dofs[n_dof++] = 3;
        dofs[n_dof++] = 4;
        dofs[n_dof++] = 5;
    }

    const float mass = body_field<float>(body, 0x5du);
    const float ixx = body_field<float>(body, 0x61u);
    const float iyy = body_field<float>(body, 0x65u);
    const float izz = body_field<float>(body, 0x69u);
    if (mass < 0.0f) {
        sym_write_var_0057c990(body_ptr(body, 0x125u), -mass);
        sym_write_var_0057c990(body_ptr(body, 0x141u), -mass);
        sym_write_var_0057c990(body_ptr(body, 0x15du), -mass);
        sym_write_var_0057c990(body_ptr(body, 0x179u), ixx);
        sym_write_var_0057c990(body_ptr(body, 0x195u), iyy);
        sym_write_var_0057c990(body_ptr(body, 0x1b1u), izz);
    } else {
        sym_set_constant_0057ca60(body_ptr(body, 0x125u), mass);
        sym_set_constant_0057ca60(body_ptr(body, 0x141u), mass);
        sym_set_constant_0057ca60(body_ptr(body, 0x15du), mass);
        sym_set_constant_0057ca60(body_ptr(body, 0x179u), ixx);
        sym_set_constant_0057ca60(body_ptr(body, 0x195u), iyy);
        sym_set_constant_0057ca60(body_ptr(body, 0x1b1u), izz);
    }
    visit_children_005b2ef0(body, &init_body_symbols_005b4060);
}

// Main 005B4560: imports 45-DOF initial state from 00E847C8 into saved_* slots.
void __cdecl import_body_state_005b4560(void* body) {
    auto*& state_cur = mb_field<const float*>(kStateCursorVa);
    auto*& input_cur = mb_field<float**>(kInputCursorVa);
    const std::uint32_t flags = body_field<std::uint32_t>(body, 0x40u);
    const std::int32_t presc = static_cast<std::int32_t>((flags >> 7u) & 7u) - 1;

    for (std::int32_t axis = 0; axis < 3; ++axis) {
        const std::uint32_t pos_off = 0x1e5u + static_cast<std::uint32_t>(axis) * 4u;
        const std::uint32_t vel_off = 0x29du + static_cast<std::uint32_t>(axis) * 4u;
        if ((flags & (1u << axis)) != 0u) {
            *body_field<float*>(body, pos_off) = *state_cur++;
            *body_field<float*>(body, vel_off) = *state_cur++;
        } else if (presc == axis) {
            const float p = *state_cur++;
            *body_field<float*>(body, pos_off) = p;
            **input_cur++ = p;
            *body_field<float*>(body, vel_off) = *state_cur++;
        }
    }

    if (presc > 2) {
        const float ang = *state_cur++;
        *body_field<float*>(body, 0x275u) = ang;
        **input_cur++ = ang;
        const std::uint32_t idx = (flags >> 7u) & 7u;
        *body_field<float*>(body, 0x299u + idx * 4u) = *state_cur++;
    } else if ((flags & 0x18u) != 0u) {
        *body_field<float*>(body, 0x275u) = *state_cur++;
        const std::uint32_t axis = (flags >> 3u) & 3u;
        *body_field<float*>(body, 0x2a5u + axis * 4u) = *state_cur++;
    } else if ((flags & 0x20u) != 0u) {
        *body_field<float*>(body, 0x275u) = *state_cur++;
        *body_field<float*>(body, 0x279u) = *state_cur++;
        *body_field<float*>(body, 0x27du) = *state_cur++;
        *body_field<float*>(body, 0x281u) = *state_cur++;
        *body_field<float*>(body, 0x2a9u) = *state_cur++;
        *body_field<float*>(body, 0x2adu) = *state_cur++;
        *body_field<float*>(body, 0x2b1u) = *state_cur++;
    }
    visit_children_005b2ef0(body, &import_body_state_005b4560);
}

// Main 005B3090: compiles all 9 bytecode VM kernels and populates 00E84498..00E84BDC.
void __cdecl compile_all_kernels_005b3090(void* chassis) {
    mb_field<float**>(kInputCursorVa) = reinterpret_cast<float**>(mb_cell(kPrescribedInputsVa));
    step1_root_005b39a0(chassis);
    mb_field<SymKernelFn>(kKernelStep1Va) = vm_end_kernel_005b9cf0();

    update_kinematics_and_aba_005b3180(chassis);
    zero_wheel_accumulators_0055e410();
    mb_field<SymKernelFn>(kKernelKinematicsVa) = vm_end_kernel_005b9cf0();

    for (std::int32_t w = 0; w < 4; ++w) {
        eval_wheel_contact_0055d9c0(w);
        mb_field<SymKernelFn>(kKernelWheelBaseVa + static_cast<std::uint32_t>(w) * 4u) =
            vm_end_kernel_005b9cf0();
    }

    eval_all_forces_005b3990();
    mb_field<SymKernelFn>(kKernelForcesVa) = vm_end_kernel_005b9cf0();

    mb_field<float**>(kInputCursorVa) = reinterpret_cast<float**>(mb_cell(kPrescribedInputsVa));
    step2_root_005b3e50(chassis);
    mb_field<SymKernelFn>(kKernelStep2Va) = vm_end_kernel_005b9cf0();

    // Warm-up evaluation of kinematics, 4 wheel contacts, and forces (stock 005B310E..005B3164).
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelKinematicsVa));
    auto* const scratch_vec = reinterpret_cast<float*>(mb_cell(0x00e84c8cu));
    auto* const scratch_state = reinterpret_cast<std::uint32_t*>(mb_cell(0x00e84a20u));
    for (std::uint32_t w = 0; w < 4u; ++w) {
        (void)solve_variant_model_0055e1e0(
            scratch_vec, 0x3f800000u, scratch_vec, scratch_vec, scratch_state, w,
            0.0f, 0.0f, 1.0f, 1000000.0f, 0u);
    }
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelForcesVa));

    commit_body_state_005b2fb0(chassis);
    mb_field<SymKernelFn>(kKernelCommitVa) = vm_end_kernel_005b9cf0();
}

} // namespace

// ---------------------------------------------------------------------------
// Public 16-Body Runtime Dispatchers & Compiler Entry (Main 005B2B90..005B4884)
// ---------------------------------------------------------------------------

// Main 005B2B90: loads 9 prescribed inputs from 00BF6360 and runs step1 + kinematics.
void __cdecl multibody_step_phase1_005b2b90(void* /*chassis*/, const float* inputs_00bf6360) {
    auto** const slots = reinterpret_cast<float**>(mb_cell(kPrescribedInputsVa));
    for (int i = 0; i < 9; ++i) {
        if (slots[i] != nullptr)
            *slots[i] = inputs_00bf6360[i];
    }
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelStep1Va));
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelKinematicsVa));
}

// Main 005B2BD0: evaluates all vehicle forces & accelerations.
void __cdecl multibody_eval_forces_005b2bd0() {
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelForcesVa));
}

// Main 005B2BE0: runs RK2 step 2 + kinematics.
void __cdecl multibody_step_phase2_005b2be0() {
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelStep2Va));
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelKinematicsVa));
}

// Main 005B2C00: commits updated state into saved_* buffers.
void __cdecl multibody_commit_state_005b2c00() {
    vm_execute_kernel_005b9d10(mb_field<SymKernelFn>(kKernelCommitVa));
}

// Main 005B2C10: full single-substep RK2 update (used outside split contact pass).
void __cdecl multibody_step_full_005b2c10(void* chassis, const float* inputs_00bf6360) {
    multibody_step_phase1_005b2b90(chassis, inputs_00bf6360);
    multibody_eval_forces_005b2bd0();
    multibody_step_phase2_005b2be0();
    multibody_eval_forces_005b2bd0();
    multibody_commit_state_005b2c00();
}

// Main 005B2CB0: exports 45-DOF live state from chassis tree into 00BF6D40.
void __cdecl multibody_export_state_005b2cb0(float* out_state_00bf6d40, void* chassis) {
    mb_field<float*>(kStateCursorVa) = out_state_00bf6d40;
    export_body_state_005b2cd0(chassis);
}

// Main 005B2F20: full Mode-0 sparsity analysis + Mode-2 kernel compilation pipeline.
void __cdecl multibody_compile_vehicle_005b2f20(void* chassis, const float* init_state_00bf6d40) {
    ensure_symbolic_constants_initialized();
    sym_set_mode_0057dcd0(0u);
    sym_reset_0057c930();
    bind_vehicle_setup_0055e9b0();

    auto** const input_slots = reinterpret_cast<float**>(mb_cell(kPrescribedInputsVa));
    for (int i = 0; i < 9; ++i)
        sym_write_var_0057c990(&input_slots[i], 0.0f);

    init_body_symbols_005b4060(chassis);

    mb_field<float**>(kInputCursorVa) = input_slots;
    mb_field<const float*>(kStateCursorVa) = init_state_00bf6d40;
    import_body_state_005b4560(chassis);

    mb_field<float**>(kInputCursorVa) = input_slots;
    analyze_pass_root_005b3f50(chassis);
    commit_body_state_005b2fb0(chassis);

    vm_reset_and_begin_005b9ce0();
    sym_set_mode_0057dcd0(2u);
    compile_all_kernels_005b3090(chassis);
    sym_set_mode_0057dcd0(1u);
}

// Main 005B4840: updates runtime dynamic mass & inertia diagonal for a body (e.g., fuel).
void __cdecl multibody_set_body_inertia_005b4840(void* body, float mass, float ixx, float iyy, float izz) {
    *body_field<float*>(body, 0x125u) = mass;
    *body_field<float*>(body, 0x141u) = mass;
    *body_field<float*>(body, 0x15du) = mass;
    *body_field<float*>(body, 0x179u) = ixx;
    *body_field<float*>(body, 0x195u) = iyy;
    *body_field<float*>(body, 0x1b1u) = izz;
}

} // namespace nr::physics
