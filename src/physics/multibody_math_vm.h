#pragma once

#include <cstdint>

namespace nr::physics {

// ---------------------------------------------------------------------------
// Stock NR2003.exe 16-body dynamics symbolic math engine (0057C860..0057DD22)
// and DEP-safe flat bytecode VM backend (005B9950..005B9D10).
//
// A symbolic variable handle is a `float**` (pointer to a slot holding `float*`):
//   - Dynamic runtime variables point into the 00EBBF60..00EBF610 float array
//     inside main_zero_state_00761000.
//   - Compile-time constants point into 00D3B030..00D3FE50 or the canonical
//     constant cells (0074FD5C..0074FD7C, 00D47D64).
// ---------------------------------------------------------------------------

using SymKernelFn = void(__cdecl*)();
using SymCallbackFn = void(__cdecl*)(void*);

// Direct accessors into main_zero_state_00761000 by stock Main VA.
std::uint8_t* mb_cell(std::uint32_t va);

template <typename T>
inline T& mb_field(std::uint32_t va) {
    return *reinterpret_cast<T*>(mb_cell(va));
}

// 1D linear-interpolated lookup table layout (Main 005677D1).
struct LookupTable1D {
    float x_min;            // +0x00
    float inv_step;         // +0x04
    std::int32_t max_index; // +0x08
    float values[1];        // +0x0C (max_index + 2 entries)
};

// Binary operation vtable (Main 0074FE48 -> 0074FDAC / 0074FDE0 / 0074FE14).
struct SymBinaryOps {
    void(__cdecl* add)(void* dst, void* a, void* b);         // +0x00
    void(__cdecl* add_wrap_pi)(void* dst, void* a, void* b); // +0x04
    void(__cdecl* sub)(void* dst, void* a, void* b);         // +0x08
    void(__cdecl* mul)(void* dst, void* a, void* b);         // +0x0C
};

// Unary operation vtable (Main 0074FE4C -> 0074FDBC / 0074FDF0 / 0074FE24).
struct SymUnaryOps {
    void(__cdecl* copy)(void* dst, void* src);        // +0x00
    void(__cdecl* neg)(void* dst, void* src);         // +0x04
    void(__cdecl* recip)(void* dst, void* src);       // +0x08
    void(__cdecl* sqrt_op)(void* dst, void* src);     // +0x0C
    void(__cdecl* sin_op)(void* dst, void* src);      // +0x10
    void(__cdecl* cos_op)(void* dst, void* src);      // +0x14
    void(__cdecl* add_inplace)(void* dst, void* src); // +0x18
    void(__cdecl* clamp_pos)(void* dst, void* src);   // +0x1C
    void(__cdecl* abs_op)(void* dst, void* src);      // +0x20
};

// Active mode vtables (Main 0074FE48 / 0074FE4C).
extern const SymBinaryOps* sym_binary_ops_0074fe48;
extern const SymUnaryOps* sym_unary_ops_0074fe4c;

// Canonical constant values (Main 0074FD5C..0074FD7C) and handles (0074FD80..0074FDA8).
extern float sym_val_one_0074fd5c;
extern float sym_val_neg_one_0074fd60;
extern float sym_val_two_0074fd64;
extern float sym_val_half_0074fd68;
extern float sym_val_pi_0074fd6c;
extern float sym_val_two_pi_0074fd70;
extern float sym_val_dt_0074fd74;
extern float sym_val_inv_dt_0074fd78;
extern float sym_val_half_dt_0074fd7c;

extern float* sym_const_zero_0074fd80;    // -> 00D47D64 (0.0f)
extern float* sym_const_one_0074fd84;     // -> 1.0f
extern float* sym_const_neg_one_0074fd88; // -> -1.0f
extern float* sym_const_two_0074fd8c;     // -> 2.0f
extern float* sym_const_half_0074fd90;    // -> 0.5f
extern float* sym_const_pi_0074fd94;      // -> pi
extern float* sym_const_two_pi_0074fd98;  // -> 2*pi
extern float* sym_const_dt_0074fd9c;      // -> 1/288 s
extern float* sym_const_inv_dt_0074fda0;  // -> 288 Hz
extern float* sym_const_half_dt_0074fda4; // -> 1/576 s
extern float* sym_scratch_0074fda8;       // -> 00D47D68 (scratch sink)

// Inline dispatch helpers through active vtables (0074FE48 / 0074FE4C).
inline void sym_add(void* dst, void* a, void* b) { sym_binary_ops_0074fe48->add(dst, a, b); }
inline void sym_add_wrap_pi(void* dst, void* a, void* b) { sym_binary_ops_0074fe48->add_wrap_pi(dst, a, b); }
inline void sym_sub(void* dst, void* a, void* b) { sym_binary_ops_0074fe48->sub(dst, a, b); }
inline void sym_mul(void* dst, void* a, void* b) { sym_binary_ops_0074fe48->mul(dst, a, b); }

inline void sym_copy(void* dst, void* src) { sym_unary_ops_0074fe4c->copy(dst, src); }
inline void sym_neg(void* dst, void* src) { sym_unary_ops_0074fe4c->neg(dst, src); }
inline void sym_recip(void* dst, void* src) { sym_unary_ops_0074fe4c->recip(dst, src); }
inline void sym_sqrt(void* dst, void* src) { sym_unary_ops_0074fe4c->sqrt_op(dst, src); }
inline void sym_sin(void* dst, void* src) { sym_unary_ops_0074fe4c->sin_op(dst, src); }
inline void sym_cos(void* dst, void* src) { sym_unary_ops_0074fe4c->cos_op(dst, src); }
inline void sym_add_inplace(void* dst, void* src) { sym_unary_ops_0074fe4c->add_inplace(dst, src); }
inline void sym_clamp_pos(void* dst, void* src) { sym_unary_ops_0074fe4c->clamp_pos(dst, src); }
inline void sym_abs(void* dst, void* src) { sym_unary_ops_0074fe4c->abs_op(dst, src); }

// ---------------------------------------------------------------------------
// Symbolic variable & constant management (Main 0057C860..0057DD22).
// ---------------------------------------------------------------------------
std::uint8_t* __cdecl sym_find_record_0057c860(const void* handle);
std::uint32_t __cdecl sym_is_registered_0057c890(const void* handle);
std::uint32_t __cdecl sym_is_constant_0057c8b0(const void* handle);
std::uint32_t __cdecl sym_is_zero_0057c8d0(const void* handle);
std::uint32_t __cdecl sym_is_one_0057c900(const void* handle);
std::uint32_t __cdecl sym_reset_0057c930();
std::uint8_t* __cdecl sym_write_var_0057c990(void* handle, float value);
std::uintptr_t __cdecl sym_register_var_0057c9b0(void* handle);
std::uint8_t* __cdecl sym_write_reserved_0057ca10(void* handle, float value);
std::uint8_t* __cdecl sym_reserve_var_0057ca30(void* handle);
void __cdecl sym_set_constant_0057ca60(void* handle, float value);
void __cdecl sym_alloc_constant_slot_0057cb30(void* handle);
void __cdecl sym_touch_variable_0057cb80(void* handle);

// C-callback argument marshalling & 1D lookup table op (Main 0057CBA0..0057CCB4).
void __cdecl sym_push_in_value_0057cba0(void* handle);
void __cdecl sym_push_out_ptr_0057cbd0(void* handle);
void __cdecl sym_emit_call_0057cc10(SymCallbackFn fn);
void __cdecl sym_table_lookup_0057cc40(void* dst, const void* table, void* x);
float __cdecl eval_table_1d_005677d1(const void* table, float x);

// Mode switch: 0 = sparsity/constant-folding, 1 = immediate eval, 2 = bytecode VM compile.
std::uint32_t __cdecl sym_get_mode_0057dcc0();
void __cdecl sym_set_mode_0057dcd0(std::uint32_t mode);

// ---------------------------------------------------------------------------
// Flat bytecode VM backend (Main 005B9950..005B9D10, opcodes 0x00..0x11).
// Each compiled kernel returns a genuine C `SymKernelFn` trampoline pointer
// that can be invoked directly or via `vm_execute_kernel_005b9d10`.
// ---------------------------------------------------------------------------
enum class MbVmOp : std::uint8_t {
    Add = 0x00,
    AddWrapPi = 0x01,
    Sub = 0x02,
    Mul = 0x03,
    Copy = 0x04,
    Neg = 0x05,
    Recip = 0x06,
    Sqrt = 0x07,
    Sin = 0x08,
    Cos = 0x09,
    ClampPos = 0x0A,
    Abs = 0x0B,
    PushOutPtr = 0x0C,
    PushInVal = 0x0D,
    CallC = 0x0E,
    TableLookup = 0x0F,
    BeginKernel = 0x10,
    EndKernel = 0x11,
};

float* __cdecl vm_intern_constant_005b9970(float value);
float* __cdecl vm_resolve_operand_005b99c0(const void* handle);
void __cdecl vm_emit_op_005b99f0(std::uint32_t opcode, void* a, void* b, void* c);

void __cdecl vm_emit_add_005b9a70(void* dst, void* a, void* b);
void __cdecl vm_emit_add_wrap_pi_005b9a90(void* dst, void* a, void* b);
void __cdecl vm_emit_sub_005b9ab0(void* dst, void* a, void* b);
void __cdecl vm_emit_mul_005b9ad0(void* dst, void* a, void* b);
void __cdecl vm_emit_copy_005b9af0(void* dst, void* src);
void __cdecl vm_emit_neg_005b9b10(void* dst, void* src);
void __cdecl vm_emit_recip_005b9b30(void* dst, void* src);
void __cdecl vm_emit_sqrt_005b9b50(void* dst, void* src);
void __cdecl vm_emit_sin_005b9b70(void* dst, void* src);
void __cdecl vm_emit_cos_005b9b90(void* dst, void* src);
void __cdecl vm_emit_clamp_pos_005b9bb0(void* dst, void* src);
void __cdecl vm_emit_abs_005b9bd0(void* dst, void* src);
void __cdecl vm_emit_push_out_ptr_005b9bf0(void* handle);
void __cdecl vm_emit_push_in_val_005b9c10(void* handle);
void __cdecl vm_emit_call_c_005b9c30(SymCallbackFn fn);
void __cdecl vm_emit_table_005b9c50(void* dst, const void* table, void* x);

void __cdecl vm_reset_buffer_005b9cc0();
void __cdecl vm_begin_kernel_005b9cd0();
void __cdecl vm_reset_and_begin_005b9ce0();
SymKernelFn __cdecl vm_end_kernel_005b9cf0();
void __cdecl vm_execute_kernel_005b9d10(SymKernelFn kernel);

} // namespace nr::physics
