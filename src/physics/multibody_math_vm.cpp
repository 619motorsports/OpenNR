#include "../platform/msvc_alias.h"
#include "multibody_math_vm.h"

#include <cmath>
#include <cstddef>
#include <cstring>

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

struct CallbackDispatchCursors {
    std::uint8_t* volatile cursor;
    std::uint8_t* volatile head;
};
extern CallbackDispatchCursors callback_dispatch_cursors;

std::uint32_t __cdecl reset_callback_dispatch_0057c930();
std::uint32_t __cdecl already_registered_0057c890(const void* handle);
std::uint8_t* __cdecl find_record_0057c860(const void* handle);
std::uintptr_t __cdecl registrar_0057c9b0(void* handle);
std::uint8_t* __cdecl write_record_0057c990(void* handle, std::uint32_t value_bits);
std::uint8_t* __cdecl reserve_callback_record_0057ca30(void* handle);
std::uint8_t* __cdecl write_reserved_callback_record_0057ca10(void* handle, std::uint32_t value_bits);
} // namespace nr2003::core

namespace nr::physics {

namespace {

constexpr std::uint32_t kZeroBase = 0x00761000u;
constexpr std::uint32_t kConstPoolOriginVa = 0x00d3b030u;
constexpr std::uint32_t kConstPoolLimitVa = 0x00d3fe50u;
constexpr std::uint32_t kDispatchSlotsVa = 0x00d3fe50u;
constexpr std::uint32_t kCallArgBufVa = 0x00d47ce8u;
constexpr std::uint32_t kConstCountVa = 0x00d47d60u;
constexpr std::uint32_t kZeroValueVa = 0x00d47d64u;
constexpr std::uint32_t kScratchValueVa = 0x00d47d68u;
constexpr std::uint32_t kModeVa = 0x00d47d6cu;
constexpr std::uint32_t kVmConstOriginVa = 0x00ebf610u;
constexpr std::uint32_t kVmConstCursorVa = 0x00ec02c4u;

constexpr float kNegPi = -3.1415927410125732f; // Main 006F4A48
constexpr float kPosPi = 3.1415927410125732f;  // Main 006F4A4C
constexpr float kTwoPi = 6.2831854820251465f;  // Main 006EE484

inline std::uint32_t float_to_bits(float v) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

inline float bits_to_float(std::uint32_t bits) {
    float v = 0.0f;
    std::memcpy(&v, &bits, sizeof(v));
    return v;
}

inline float* read_slot_ptr(const void* handle) {
    return *reinterpret_cast<float* const*>(handle);
}

inline void write_slot_ptr(void* handle, float* ptr) {
    *reinterpret_cast<float**>(handle) = ptr;
}

inline float read_sym_value(const void* handle) {
    const float* p = read_slot_ptr(handle);
    return p ? *p : 0.0f;
}

inline float wrap_pi(float v) {
    if (!std::isfinite(v))
        return 0.0f;
    if (v < kNegPi || v >= kPosPi) {
        v = std::remainder(v, kTwoPi);
        if (v >= kPosPi)
            v -= kTwoPi;
        else if (v < kNegPi)
            v += kTwoPi;
    }
    return v;
}

// ---------------------------------------------------------------------------
// Flat bytecode VM storage (DEP-safe replacement for 00EAD280 x86 JIT buffer).
// ---------------------------------------------------------------------------
struct VmInstruction {
    MbVmOp op;
    float* dst;
    float* src1;
    union {
        float* src2;
        const void* aux_ptr; // SymCallbackFn for CallC, LookupTable1D* for TableLookup
    };
};
NR_ASSERT_LAYOUT_32((sizeof(VmInstruction) == 16), "");

constexpr std::size_t kMaxVmKernels = 32;
constexpr std::size_t kMaxVmInstrs = 131072; // 131072 * 16 bytes = 2.0 MB static pool (zero atexit/CRT)
VmInstruction g_vm_pool[kMaxVmInstrs]{};
std::size_t g_vm_pool_used = 0;
std::size_t g_vm_kernel_begin[kMaxVmKernels]{};
std::size_t g_vm_kernel_len[kMaxVmKernels]{};
std::size_t g_vm_kernel_count = 0;
std::size_t g_vm_active_kernel = 0;
bool g_vm_recording = false;

__forceinline float eval_table_1d_inline(const void* table_ptr, float x) {
    const auto* const tbl = static_cast<const LookupTable1D*>(table_ptr);
    const float scaled = (x - tbl->x_min) * tbl->inv_step;
    std::int32_t idx = static_cast<std::int32_t>(std::floor(scaled));
    float base_idx = 0.0f;
    if (idx < 0) {
        idx = 0;
        base_idx = 0.0f;
    } else if (idx > tbl->max_index) {
        idx = tbl->max_index;
        base_idx = static_cast<float>(tbl->max_index);
    } else {
        base_idx = static_cast<float>(idx);
    }
    const float frac = scaled - base_idx;
    const float y0 = tbl->values[idx];
    const float y1 = tbl->values[idx + 1];
    return y0 + (y1 - y0) * frac;
}

void vm_execute_kernel_slot(std::size_t slot) {
    if (slot >= g_vm_kernel_count)
        return;

    auto* const arg_base_bytes = mb_cell(kCallArgBufVa);
    auto* const arg_base = reinterpret_cast<std::uint32_t*>(arg_base_bytes);
    auto* arg_cursor = arg_base;

    const VmInstruction* ins = &g_vm_pool[g_vm_kernel_begin[slot]];
    const VmInstruction* const end_ptr = ins + g_vm_kernel_len[slot];
    for (; ins != end_ptr; ++ins) {
        switch (ins->op) {
        case MbVmOp::Add:
            *ins->dst = *ins->src1 + *ins->src2;
            break;
        case MbVmOp::AddWrapPi:
            *ins->dst = wrap_pi(*ins->src1 + *ins->src2);
            break;
        case MbVmOp::Sub:
            *ins->dst = *ins->src1 - *ins->src2;
            break;
        case MbVmOp::Mul:
            *ins->dst = *ins->src1 * *ins->src2;
            break;
        case MbVmOp::Copy:
            *ins->dst = *ins->src1;
            break;
        case MbVmOp::Neg:
            *ins->dst = -(*ins->src1);
            break;
        case MbVmOp::Recip:
            *ins->dst = (*ins->src1 == 0.0f) ? 1.0f : (1.0f / *ins->src1);
            break;
        case MbVmOp::Sqrt:
            *ins->dst = std::sqrt(*ins->src1);
            break;
        case MbVmOp::Sin:
            *ins->dst = std::sin(*ins->src1);
            break;
        case MbVmOp::Cos:
            *ins->dst = std::cos(*ins->src1);
            break;
        case MbVmOp::ClampPos:
            // Stock 0057D240/0057D4B0/0057DC10/005B9BB0: zeroes positive values
            // (keeps x <= 0.0f, i.e. min(x, 0.0f)) for negative tire/rim penetration.
            *ins->dst = (*ins->src1 <= 0.0f) ? *ins->src1 : 0.0f;
            break;
        case MbVmOp::Abs:
            *ins->dst = std::fabs(*ins->src1);
            break;
        case MbVmOp::PushOutPtr:
            *arg_cursor++ = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(ins->dst));
            break;
        case MbVmOp::PushInVal: {
            std::uint32_t bits = 0;
            std::memcpy(&bits, ins->dst, sizeof(bits));
            *arg_cursor++ = bits;
            break;
        }
        case MbVmOp::CallC:
            nr2003::core::callback_dispatch_cursors.head = arg_base_bytes;
            arg_cursor = arg_base;
            if (ins->aux_ptr != nullptr) {
                reinterpret_cast<SymCallbackFn>(const_cast<void*>(ins->aux_ptr))(arg_base);
            }
            nr2003::core::callback_dispatch_cursors.head = arg_base_bytes;
            arg_cursor = arg_base;
            break;
        case MbVmOp::TableLookup:
            *ins->dst = eval_table_1d_inline(ins->aux_ptr, *ins->src1);
            break;
        case MbVmOp::BeginKernel:
        case MbVmOp::EndKernel:
            break;
        }
    }
}

template <std::size_t Slot>
void __cdecl vm_kernel_trampoline() {
    vm_execute_kernel_slot(Slot);
}

constexpr SymKernelFn kVmTrampolines[kMaxVmKernels] = {
    &vm_kernel_trampoline<0>,  &vm_kernel_trampoline<1>,  &vm_kernel_trampoline<2>,
    &vm_kernel_trampoline<3>,  &vm_kernel_trampoline<4>,  &vm_kernel_trampoline<5>,
    &vm_kernel_trampoline<6>,  &vm_kernel_trampoline<7>,  &vm_kernel_trampoline<8>,
    &vm_kernel_trampoline<9>,  &vm_kernel_trampoline<10>, &vm_kernel_trampoline<11>,
    &vm_kernel_trampoline<12>, &vm_kernel_trampoline<13>, &vm_kernel_trampoline<14>,
    &vm_kernel_trampoline<15>, &vm_kernel_trampoline<16>, &vm_kernel_trampoline<17>,
    &vm_kernel_trampoline<18>, &vm_kernel_trampoline<19>, &vm_kernel_trampoline<20>,
    &vm_kernel_trampoline<21>, &vm_kernel_trampoline<22>, &vm_kernel_trampoline<23>,
    &vm_kernel_trampoline<24>, &vm_kernel_trampoline<25>, &vm_kernel_trampoline<26>,
    &vm_kernel_trampoline<27>, &vm_kernel_trampoline<28>, &vm_kernel_trampoline<29>,
    &vm_kernel_trampoline<30>, &vm_kernel_trampoline<31>,
};

// ---------------------------------------------------------------------------
// Mode 0: Symbolic sparsity & constant-folding backend (Main 0057CCC0..0057D2C5)
// ---------------------------------------------------------------------------
void __cdecl mode0_copy_0057d040(void* dst, void* src) {
    const float val = read_sym_value(src);
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_neg_0057d070(void* dst, void* src) {
    const float val = -read_sym_value(src);
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_recip_0057d0b0(void* dst, void* src) {
    const float s = read_sym_value(src);
    const float val = (s == 0.0f) ? 1.0f : (1.0f / s);
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_sqrt_0057d110(void* dst, void* src) {
    const float val = std::sqrt(read_sym_value(src));
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_sin_0057d150(void* dst, void* src) {
    const float val = std::sin(read_sym_value(src));
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_cos_0057d190(void* dst, void* src) {
    const float val = std::cos(read_sym_value(src));
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_add_0057ccc0(void* dst, void* a, void* b) {
    if (sym_is_registered_0057c890(a)) {
        if (sym_is_zero_0057c8d0(b)) {
            mode0_copy_0057d040(dst, a);
            return;
        }
        sym_write_var_0057c990(dst, read_sym_value(a) + read_sym_value(b));
        return;
    }
    if (sym_is_registered_0057c890(b)) {
        if (sym_is_zero_0057c8d0(a)) {
            mode0_copy_0057d040(dst, b);
            return;
        }
        sym_write_var_0057c990(dst, read_sym_value(a) + read_sym_value(b));
        return;
    }
    sym_set_constant_0057ca60(dst, read_sym_value(a) + read_sym_value(b));
}

void __cdecl mode0_add_wrap_pi_0057cd70(void* dst, void* a, void* b) {
    if (sym_is_registered_0057c890(a)) {
        if (sym_is_zero_0057c8d0(b)) {
            mode0_copy_0057d040(dst, a);
            return;
        }
        sym_write_var_0057c990(dst, wrap_pi(read_sym_value(a) + read_sym_value(b)));
        return;
    }
    if (sym_is_registered_0057c890(b)) {
        if (sym_is_zero_0057c8d0(a)) {
            mode0_copy_0057d040(dst, b);
            return;
        }
        sym_write_var_0057c990(dst, wrap_pi(read_sym_value(a) + read_sym_value(b)));
        return;
    }
    sym_set_constant_0057ca60(dst, wrap_pi(read_sym_value(a) + read_sym_value(b)));
}

void __cdecl mode0_sub_0057cea0(void* dst, void* a, void* b) {
    if (sym_is_registered_0057c890(a)) {
        if (sym_is_zero_0057c8d0(b)) {
            mode0_copy_0057d040(dst, a);
            return;
        }
        sym_write_var_0057c990(dst, read_sym_value(a) - read_sym_value(b));
        return;
    }
    if (sym_is_registered_0057c890(b)) {
        if (sym_is_zero_0057c8d0(a)) {
            mode0_neg_0057d070(dst, b);
            return;
        }
        sym_write_var_0057c990(dst, read_sym_value(a) - read_sym_value(b));
        return;
    }
    sym_set_constant_0057ca60(dst, read_sym_value(a) - read_sym_value(b));
}

void __cdecl mode0_mul_0057cf50(void* dst, void* a, void* b) {
    if (sym_is_zero_0057c8d0(a) || sym_is_zero_0057c8d0(b)) {
        sym_set_constant_0057ca60(dst, 0.0f);
        return;
    }
    if (sym_is_one_0057c900(a)) {
        mode0_copy_0057d040(dst, b);
        return;
    }
    if (sym_is_one_0057c900(b)) {
        mode0_copy_0057d040(dst, a);
        return;
    }
    const float val = read_sym_value(a) * read_sym_value(b);
    if (sym_is_registered_0057c890(a) || sym_is_registered_0057c890(b))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_add_inplace_0057d1d0(void* dst, void* src) {
    if (sym_is_zero_0057c8d0(dst)) {
        mode0_copy_0057d040(dst, src);
        return;
    }
    if (sym_is_zero_0057c8d0(src))
        return;
    mode0_add_0057ccc0(dst, dst, src);
}

void __cdecl mode0_clamp_pos_0057d240(void* dst, void* src) {
    float val = read_sym_value(src);
    if (val > 0.0f)
        val = 0.0f;
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

void __cdecl mode0_abs_0057d290(void* dst, void* src) {
    const float val = std::fabs(read_sym_value(src));
    if (sym_is_registered_0057c890(src))
        sym_write_var_0057c990(dst, val);
    else
        sym_set_constant_0057ca60(dst, val);
}

// ---------------------------------------------------------------------------
// Mode 1: Direct immediate evaluation backend (Main 0057D2D0..0057D4F3)
// ---------------------------------------------------------------------------
void __cdecl mode1_add_0057d2d0(void* dst, void* a, void* b) {
    *read_slot_ptr(dst) = *read_slot_ptr(a) + *read_slot_ptr(b);
}

void __cdecl mode1_add_wrap_pi_0057d2f0(void* dst, void* a, void* b) {
    *read_slot_ptr(dst) = wrap_pi(*read_slot_ptr(a) + *read_slot_ptr(b));
}

void __cdecl mode1_sub_0057d370(void* dst, void* a, void* b) {
    *read_slot_ptr(dst) = *read_slot_ptr(a) - *read_slot_ptr(b);
}

void __cdecl mode1_mul_0057d390(void* dst, void* a, void* b) {
    *read_slot_ptr(dst) = *read_slot_ptr(a) * *read_slot_ptr(b);
}

void __cdecl mode1_copy_0057d3b0(void* dst, void* src) {
    *read_slot_ptr(dst) = *read_slot_ptr(src);
}

void __cdecl mode1_neg_0057d3d0(void* dst, void* src) {
    *read_slot_ptr(dst) = -(*read_slot_ptr(src));
}

void __cdecl mode1_recip_0057d3f0(void* dst, void* src) {
    const float s = *read_slot_ptr(src);
    *read_slot_ptr(dst) = (s == 0.0f) ? 1.0f : (1.0f / s);
}

void __cdecl mode1_sqrt_0057d430(void* dst, void* src) {
    *read_slot_ptr(dst) = std::sqrt(*read_slot_ptr(src));
}

void __cdecl mode1_sin_0057d450(void* dst, void* src) {
    *read_slot_ptr(dst) = std::sin(*read_slot_ptr(src));
}

void __cdecl mode1_cos_0057d470(void* dst, void* src) {
    *read_slot_ptr(dst) = std::cos(*read_slot_ptr(src));
}

void __cdecl mode1_add_inplace_0057d490(void* dst, void* src) {
    *read_slot_ptr(dst) += *read_slot_ptr(src);
}

void __cdecl mode1_clamp_pos_0057d4b0(void* dst, void* src) {
    const float s = *read_slot_ptr(src);
    *read_slot_ptr(dst) = (s <= 0.0f) ? s : 0.0f;
}

void __cdecl mode1_abs_0057d4e0(void* dst, void* src) {
    *read_slot_ptr(dst) = std::fabs(*read_slot_ptr(src));
}

// ---------------------------------------------------------------------------
// Mode 2: Bytecode VM compiler backend (Main 0057D500..0057DCB7)
// Preserves aliasing safety when dst == a or dst == b by snapshotting operand
// float* slots prior to sym_write_var_0057c990(dst, ...).
// ---------------------------------------------------------------------------
void __cdecl mode2_copy_0057d9a0(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    const float val = saved_src ? *saved_src : 0.0f;
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_copy_005b9af0(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_neg_0057d9f0(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    const float val = -(saved_src ? *saved_src : 0.0f);
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_neg_005b9b10(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_recip_0057da40(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    const float s = saved_src ? *saved_src : 0.0f;
    const float val = (s == 0.0f) ? 1.0f : (1.0f / s);
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_recip_005b9b30(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_sqrt_0057dab0(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    const float val = std::sqrt(saved_src ? *saved_src : 0.0f);
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_sqrt_005b9b50(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_sin_0057db00(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    const float val = std::sin(saved_src ? *saved_src : 0.0f);
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_sin_005b9b70(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_cos_0057db50(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    const float val = std::cos(saved_src ? *saved_src : 0.0f);
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_cos_005b9b90(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_add_0057d500(void* dst, void* a, void* b) {
    float* saved_a = read_slot_ptr(a);
    float* saved_b = read_slot_ptr(b);
    const float va = saved_a ? *saved_a : 0.0f;
    const float vb = saved_b ? *saved_b : 0.0f;
    if (sym_is_registered_0057c890(a)) {
        if (sym_is_zero_0057c8d0(b)) {
            mode2_copy_0057d9a0(dst, a);
            return;
        }
        sym_write_var_0057c990(dst, va + vb);
        vm_emit_add_005b9a70(dst, &saved_a, &saved_b);
        return;
    }
    if (sym_is_registered_0057c890(b)) {
        if (sym_is_zero_0057c8d0(a)) {
            mode2_copy_0057d9a0(dst, b);
            return;
        }
        sym_write_var_0057c990(dst, va + vb);
        vm_emit_add_005b9a70(dst, &saved_a, &saved_b);
        return;
    }
    sym_set_constant_0057ca60(dst, va + vb);
}

void __cdecl mode2_add_wrap_pi_0057d610(void* dst, void* a, void* b) {
    float* saved_a = read_slot_ptr(a);
    float* saved_b = read_slot_ptr(b);
    const float va = saved_a ? *saved_a : 0.0f;
    const float vb = saved_b ? *saved_b : 0.0f;
    if (sym_is_registered_0057c890(a)) {
        if (sym_is_zero_0057c8d0(b)) {
            mode2_copy_0057d9a0(dst, a);
            return;
        }
        sym_write_var_0057c990(dst, wrap_pi(va + vb));
        vm_emit_add_wrap_pi_005b9a90(dst, &saved_a, &saved_b);
        return;
    }
    if (sym_is_registered_0057c890(b)) {
        if (sym_is_zero_0057c8d0(a)) {
            mode2_copy_0057d9a0(dst, b);
            return;
        }
        sym_write_var_0057c990(dst, wrap_pi(va + vb));
        vm_emit_add_wrap_pi_005b9a90(dst, &saved_a, &saved_b);
        return;
    }
    sym_set_constant_0057ca60(dst, wrap_pi(va + vb));
}

void __cdecl mode2_sub_0057d740(void* dst, void* a, void* b) {
    float* saved_a = read_slot_ptr(a);
    float* saved_b = read_slot_ptr(b);
    const float va = saved_a ? *saved_a : 0.0f;
    const float vb = saved_b ? *saved_b : 0.0f;
    if (sym_is_registered_0057c890(a)) {
        if (sym_is_zero_0057c8d0(b)) {
            mode2_copy_0057d9a0(dst, a);
            return;
        }
        sym_write_var_0057c990(dst, va - vb);
        vm_emit_sub_005b9ab0(dst, &saved_a, &saved_b);
        return;
    }
    if (sym_is_registered_0057c890(b)) {
        if (sym_is_zero_0057c8d0(a)) {
            mode2_neg_0057d9f0(dst, b);
            return;
        }
        sym_write_var_0057c990(dst, va - vb);
        vm_emit_sub_005b9ab0(dst, &saved_a, &saved_b);
        return;
    }
    sym_set_constant_0057ca60(dst, va - vb);
}

void __cdecl mode2_mul_0057d850(void* dst, void* a, void* b) {
    if (sym_is_zero_0057c8d0(a) || sym_is_zero_0057c8d0(b)) {
        sym_set_constant_0057ca60(dst, 0.0f);
        return;
    }
    if (sym_is_one_0057c900(a)) {
        mode2_copy_0057d9a0(dst, b);
        return;
    }
    if (sym_is_one_0057c900(b)) {
        mode2_copy_0057d9a0(dst, a);
        return;
    }
    float* saved_a = read_slot_ptr(a);
    float* saved_b = read_slot_ptr(b);
    const float val = (saved_a ? *saved_a : 0.0f) * (saved_b ? *saved_b : 0.0f);
    if (sym_is_registered_0057c890(a) || sym_is_registered_0057c890(b)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_mul_005b9ad0(dst, &saved_a, &saved_b);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_add_inplace_0057dba0(void* dst, void* src) {
    if (sym_is_zero_0057c8d0(dst)) {
        mode2_copy_0057d9a0(dst, src);
        return;
    }
    if (sym_is_zero_0057c8d0(src))
        return;
    mode2_add_0057d500(dst, dst, src);
}

void __cdecl mode2_clamp_pos_0057dc10(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    float val = saved_src ? *saved_src : 0.0f;
    if (val > 0.0f)
        val = 0.0f;
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_clamp_pos_005b9bb0(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

void __cdecl mode2_abs_0057dc70(void* dst, void* src) {
    float* saved_src = read_slot_ptr(src);
    const float val = std::fabs(saved_src ? *saved_src : 0.0f);
    if (sym_is_registered_0057c890(src)) {
        sym_write_var_0057c990(dst, val);
        vm_emit_abs_005b9bd0(dst, &saved_src);
    } else {
        sym_set_constant_0057ca60(dst, val);
    }
}

const SymBinaryOps kMode0Bin{&mode0_add_0057ccc0, &mode0_add_wrap_pi_0057cd70, &mode0_sub_0057cea0,
                             &mode0_mul_0057cf50};
const SymUnaryOps kMode0Un{&mode0_copy_0057d040,   &mode0_neg_0057d070,
                           &mode0_recip_0057d0b0,  &mode0_sqrt_0057d110,
                           &mode0_sin_0057d150,    &mode0_cos_0057d190,
                           &mode0_add_inplace_0057d1d0, &mode0_clamp_pos_0057d240,
                           &mode0_abs_0057d290};

const SymBinaryOps kMode1Bin{&mode1_add_0057d2d0, &mode1_add_wrap_pi_0057d2f0, &mode1_sub_0057d370,
                             &mode1_mul_0057d390};
const SymUnaryOps kMode1Un{&mode1_copy_0057d3b0,   &mode1_neg_0057d3d0,
                           &mode1_recip_0057d3f0,  &mode1_sqrt_0057d430,
                           &mode1_sin_0057d450,    &mode1_cos_0057d470,
                           &mode1_add_inplace_0057d490, &mode1_clamp_pos_0057d4b0,
                           &mode1_abs_0057d4e0};

const SymBinaryOps kMode2Bin{&mode2_add_0057d500, &mode2_add_wrap_pi_0057d610, &mode2_sub_0057d740,
                             &mode2_mul_0057d850};
const SymUnaryOps kMode2Un{&mode2_copy_0057d9a0,   &mode2_neg_0057d9f0,
                           &mode2_recip_0057da40,  &mode2_sqrt_0057dab0,
                           &mode2_sin_0057db00,    &mode2_cos_0057db50,
                           &mode2_add_inplace_0057dba0, &mode2_clamp_pos_0057dc10,
                           &mode2_abs_0057dc70};

} // namespace

// ---------------------------------------------------------------------------
// Global state & canonical constants (Main 0074FD5C..0074FE4C).
// ---------------------------------------------------------------------------
std::uint8_t* mb_cell(std::uint32_t va) {
    return nr2003::core::main_zero_state_00761000 + (va - kZeroBase);
}

const SymBinaryOps* sym_binary_ops_0074fe48 = &kMode0Bin;
const SymUnaryOps* sym_unary_ops_0074fe4c = &kMode0Un;

float sym_val_one_0074fd5c = 1.0f;
float sym_val_neg_one_0074fd60 = -1.0f;
float sym_val_two_0074fd64 = 2.0f;
float sym_val_half_0074fd68 = 0.5f;
float sym_val_pi_0074fd6c = 3.1415927410125732f;    // 0x40490fdb
float sym_val_two_pi_0074fd70 = 6.2831854820251465f; // 0x40c90fdb
float sym_val_dt_0074fd74 = 0.0034722222480922937f;  // 0x3b638e39 (1/288)
float sym_val_inv_dt_0074fd78 = 288.0f;              // 0x43900000
float sym_val_half_dt_0074fd7c = 0.0017361111240461469f; // 0x3ae38e39 (1/576)

float* sym_const_zero_0074fd80 = reinterpret_cast<float*>(nr2003::core::main_zero_state_00761000 + (kZeroValueVa - kZeroBase));
float* sym_const_one_0074fd84 = &sym_val_one_0074fd5c;
float* sym_const_neg_one_0074fd88 = &sym_val_neg_one_0074fd60;
float* sym_const_two_0074fd8c = &sym_val_two_0074fd64;
float* sym_const_half_0074fd90 = &sym_val_half_0074fd68;
float* sym_const_pi_0074fd94 = &sym_val_pi_0074fd6c;
float* sym_const_two_pi_0074fd98 = &sym_val_two_pi_0074fd70;
float* sym_const_dt_0074fd9c = &sym_val_dt_0074fd74;
float* sym_const_inv_dt_0074fda0 = &sym_val_inv_dt_0074fd78;
float* sym_const_half_dt_0074fda4 = &sym_val_half_dt_0074fd7c;
float* sym_scratch_0074fda8 = reinterpret_cast<float*>(nr2003::core::main_zero_state_00761000 + (kScratchValueVa - kZeroBase));

// ---------------------------------------------------------------------------
// Symbolic variable & constant management (Main 0057C860..0057DD22).
// ---------------------------------------------------------------------------
std::uint8_t* __cdecl sym_find_record_0057c860(const void* handle) {
    return nr2003::core::find_record_0057c860(handle);
}

std::uint32_t __cdecl sym_is_registered_0057c890(const void* handle) {
    return nr2003::core::already_registered_0057c890(handle);
}

// Main 0057C8B0: true when handle is NOT a registered dynamic variable.
std::uint32_t __cdecl sym_is_constant_0057c8b0(const void* handle) {
    return sym_is_registered_0057c890(handle) == 0u ? 1u : 0u;
}

// Main 0057C8D0: true when handle is a constant equal to 0.0f.
std::uint32_t __cdecl sym_is_zero_0057c8d0(const void* handle) {
    if (!sym_is_constant_0057c8b0(handle))
        return 0u;
    const float* p = read_slot_ptr(handle);
    return (p != nullptr && *p == 0.0f) ? 1u : 0u;
}

// Main 0057C900: true when handle is a constant equal to 1.0f.
std::uint32_t __cdecl sym_is_one_0057c900(const void* handle) {
    if (!sym_is_constant_0057c8b0(handle))
        return 0u;
    const float* p = read_slot_ptr(handle);
    return (p != nullptr && *p == 1.0f) ? 1u : 0u;
}

std::uint32_t __cdecl sym_reset_0057c930() {
    mb_field<float>(kZeroValueVa) = 0.0f;
    mb_field<float>(kScratchValueVa) = 0.0f;
    return nr2003::core::reset_callback_dispatch_0057c930();
}

std::uint8_t* __cdecl sym_write_var_0057c990(void* handle, float value) {
    return nr2003::core::write_record_0057c990(handle, float_to_bits(value));
}

std::uintptr_t __cdecl sym_register_var_0057c9b0(void* handle) {
    return nr2003::core::registrar_0057c9b0(handle);
}

std::uint8_t* __cdecl sym_write_reserved_0057ca10(void* handle, float value) {
    return nr2003::core::write_reserved_callback_record_0057ca10(handle, float_to_bits(value));
}

std::uint8_t* __cdecl sym_reserve_var_0057ca30(void* handle) {
    return nr2003::core::reserve_callback_record_0057ca30(handle);
}

// Main 0057CB30: allocates a constant slot in 00D3B030..00D3FE50 and preserves
// any prior dynamic record in the parallel shadow table 00D3FE50.
void __cdecl sym_alloc_constant_slot_0057cb30(void* handle) {
    auto& count = mb_field<std::uint32_t>(kConstCountVa);
    const std::uint32_t idx = count;
    if (idx >= 0x1388u) {
        write_slot_ptr(handle, sym_scratch_0074fda8);
        return;
    }
    std::uint8_t* prev_record = nullptr;
    if (sym_is_registered_0057c890(handle)) {
        prev_record = reinterpret_cast<std::uint8_t*>(read_slot_ptr(handle));
    } else {
        prev_record = sym_find_record_0057c860(handle);
    }
    if (prev_record != nullptr) {
        reinterpret_cast<std::uint8_t**>(mb_cell(kDispatchSlotsVa))[idx] = prev_record;
    }
    float* const slot = reinterpret_cast<float*>(mb_cell(kConstPoolOriginVa) + idx * 4u);
    write_slot_ptr(handle, slot);
    count = idx + 1u;
}

// Main 0057CA60: binds handle to a constant float value (folding 0.0f / 1.0f to
// canonical pointers when no prior dynamic slot exists).
void __cdecl sym_set_constant_0057ca60(void* handle, float value) {
    if (handle == &sym_scratch_0074fda8) {
        *read_slot_ptr(handle) = value;
        return;
    }
    const float* cur = read_slot_ptr(handle);
    if (cur != nullptr) {
        const auto cur_addr = reinterpret_cast<std::uintptr_t>(cur);
        const auto pool_end = reinterpret_cast<std::uintptr_t>(
            mb_cell(kConstPoolOriginVa) + mb_field<std::uint32_t>(kConstCountVa) * 4u);
        const auto pool_lim = reinterpret_cast<std::uintptr_t>(mb_cell(kConstPoolLimitVa));
        if ((cur_addr < pool_end || cur_addr >= pool_lim) &&
            sym_is_constant_0057c8b0(handle) && *cur == value) {
            return;
        }
    }
    if (value == 0.0f && !sym_is_registered_0057c890(handle) &&
        sym_find_record_0057c860(handle) == nullptr) {
        write_slot_ptr(handle, sym_const_zero_0074fd80);
        return;
    }
    if (value == 1.0f && !sym_is_registered_0057c890(handle) &&
        sym_find_record_0057c860(handle) == nullptr) {
        write_slot_ptr(handle, sym_const_one_0074fd84);
        return;
    }
    sym_alloc_constant_slot_0057cb30(handle);
    *read_slot_ptr(handle) = value;
}

// Main 0057CB80: promotes a handle through binary add with scratch sink.
void __cdecl sym_touch_variable_0057cb80(void* handle) {
    sym_binary_ops_0074fe48->add(handle, handle, &sym_scratch_0074fda8);
    mb_field<float>(kScratchValueVa) = 0.0f;
}

// Main 0057CBA0: pushes float input value into 00D47CE8 and emits PushInVal in Mode 2.
void __cdecl sym_push_in_value_0057cba0(void* handle) {
    auto* head = nr2003::core::callback_dispatch_cursors.head;
    const float val = read_sym_value(handle);
    *reinterpret_cast<std::uint32_t*>(head) = float_to_bits(val);
    nr2003::core::callback_dispatch_cursors.head = head + 4;
    if (mb_field<std::uint32_t>(kModeVa) == 2u) {
        vm_emit_push_in_val_005b9c10(handle);
    }
}

// Main 0057CBD0: registers output variable, pushes its float* into 00D47CE8,
// and emits PushOutPtr in Mode 2.
void __cdecl sym_push_out_ptr_0057cbd0(void* handle) {
    sym_write_var_0057c990(handle, 0.0f);
    auto* head = nr2003::core::callback_dispatch_cursors.head;
    *reinterpret_cast<float**>(head) = read_slot_ptr(handle);
    nr2003::core::callback_dispatch_cursors.head = head + 4;
    if (mb_field<std::uint32_t>(kModeVa) == 2u) {
        vm_emit_push_out_ptr_005b9bf0(handle);
    }
}

// Main 0057CC10: invokes C callback fn(00D47CE8), resets arg cursor, and emits CallC in Mode 2.
void __cdecl sym_emit_call_0057cc10(SymCallbackFn fn) {
    if (fn != nullptr)
        fn(mb_cell(kCallArgBufVa));
    nr2003::core::callback_dispatch_cursors.head = mb_cell(kCallArgBufVa);
    if (mb_field<std::uint32_t>(kModeVa) == 2u) {
        vm_emit_call_c_005b9c30(fn);
    }
}

// Main 005677D1: 1D uniform-grid linear interpolation table evaluator.
float __cdecl eval_table_1d_005677d1(const void* table_ptr, float x) {
    return eval_table_1d_inline(table_ptr, x);
}

// Main 0057CC40: evaluates 1D lookup table and emits TableLookup op in Mode 2.
void __cdecl sym_table_lookup_0057cc40(void* dst, const void* table, void* x) {
    float* saved_x = read_slot_ptr(x);
    const float xv = saved_x ? *saved_x : 0.0f;
    const float y = eval_table_1d_005677d1(table, xv);
    if (sym_is_registered_0057c890(x)) {
        sym_write_var_0057c990(dst, y);
        if (mb_field<std::uint32_t>(kModeVa) == 2u) {
            vm_emit_table_005b9c50(dst, table, &saved_x);
        }
    } else {
        sym_set_constant_0057ca60(dst, y);
    }
}

// Main 0057DCC0 / 0057DCD0: get/set symbolic math engine mode (0/1/2).
std::uint32_t __cdecl sym_get_mode_0057dcc0() {
    return mb_field<std::uint32_t>(kModeVa);
}

void __cdecl sym_set_mode_0057dcd0(std::uint32_t mode) {
    mb_field<std::uint32_t>(kModeVa) = mode;
    if (mode == 0u) {
        sym_binary_ops_0074fe48 = &kMode0Bin;
        sym_unary_ops_0074fe4c = &kMode0Un;
    } else if (mode == 1u) {
        sym_binary_ops_0074fe48 = &kMode1Bin;
        sym_unary_ops_0074fe4c = &kMode1Un;
    } else if (mode == 2u) {
        sym_binary_ops_0074fe48 = &kMode2Bin;
        sym_unary_ops_0074fe4c = &kMode2Un;
    }
}

// ---------------------------------------------------------------------------
// Flat bytecode VM backend (Main 005B9970..005B9D10).
// ---------------------------------------------------------------------------

// Main 005B9970: interns a float constant into 00EBF610..00EC02C4 pool.
float* __cdecl vm_intern_constant_005b9970(float value) {
    auto*& cursor = mb_field<std::uint8_t*>(kVmConstCursorVa);
    auto* const origin = mb_cell(kVmConstOriginVa);
    if (cursor < origin)
        cursor = origin;

    for (auto* scan = cursor - 4; scan > origin; scan -= 4) {
        if (*reinterpret_cast<const float*>(scan) == value)
            return reinterpret_cast<float*>(scan);
    }
    cursor += 4;
    auto* const out = reinterpret_cast<float*>(cursor);
    *out = value;
    return out;
}

// Main 005B99C0: resolves a symbolic handle to a stable runtime float*.
float* __cdecl vm_resolve_operand_005b99c0(const void* handle) {
    float* const ptr = read_slot_ptr(handle);
    if (sym_is_constant_0057c8b0(handle)) {
        return vm_intern_constant_005b9970(ptr ? *ptr : 0.0f);
    }
    return ptr;
}

// Main 005B99F0 (replaces 005BCE40 x86 JIT with DEP-safe bytecode tape).
void __cdecl vm_emit_op_005b99f0(std::uint32_t opcode, void* a, void* b, void* c) {
    const auto op = static_cast<MbVmOp>(opcode);
    if (op == MbVmOp::BeginKernel) {
        if (g_vm_kernel_count < kMaxVmKernels) {
            g_vm_active_kernel = g_vm_kernel_count;
            g_vm_kernel_begin[g_vm_active_kernel] = g_vm_pool_used;
            g_vm_kernel_len[g_vm_active_kernel] = 0;
            g_vm_recording = true;
        }
        return;
    }
    if (op == MbVmOp::EndKernel) {
        g_vm_recording = false;
        return;
    }
    if (!g_vm_recording || g_vm_active_kernel >= kMaxVmKernels)
        return;

    VmInstruction ins{};
    ins.op = op;
    switch (op) {
    case MbVmOp::Add:
    case MbVmOp::AddWrapPi:
    case MbVmOp::Sub:
    case MbVmOp::Mul:
        ins.dst = static_cast<float*>(a);
        ins.src1 = static_cast<float*>(b);
        ins.src2 = static_cast<float*>(c);
        break;
    case MbVmOp::Copy:
    case MbVmOp::Neg:
    case MbVmOp::Recip:
    case MbVmOp::Sqrt:
    case MbVmOp::Sin:
    case MbVmOp::Cos:
    case MbVmOp::ClampPos:
    case MbVmOp::Abs:
        ins.dst = static_cast<float*>(a);
        ins.src1 = static_cast<float*>(b);
        break;
    case MbVmOp::PushOutPtr:
    case MbVmOp::PushInVal:
        ins.dst = static_cast<float*>(a);
        break;
    case MbVmOp::CallC:
        ins.aux_ptr = a;
        break;
    case MbVmOp::TableLookup:
        ins.dst = static_cast<float*>(a);
        ins.aux_ptr = b;
        ins.src1 = static_cast<float*>(c);
        break;
    default:
        return;
    }
    if (g_vm_pool_used < kMaxVmInstrs) {
        g_vm_pool[g_vm_pool_used++] = ins;
        ++g_vm_kernel_len[g_vm_active_kernel];
    }
}

// Main 005B9A00 / 005B9A40 helpers -> 005B9A70..005B9C50 wrappers.
void __cdecl vm_emit_add_005b9a70(void* dst, void* a, void* b) {
    vm_emit_op_005b99f0(0x00u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(a), vm_resolve_operand_005b99c0(b));
}

void __cdecl vm_emit_add_wrap_pi_005b9a90(void* dst, void* a, void* b) {
    vm_emit_op_005b99f0(0x01u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(a), vm_resolve_operand_005b99c0(b));
}

void __cdecl vm_emit_sub_005b9ab0(void* dst, void* a, void* b) {
    vm_emit_op_005b99f0(0x02u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(a), vm_resolve_operand_005b99c0(b));
}

void __cdecl vm_emit_mul_005b9ad0(void* dst, void* a, void* b) {
    vm_emit_op_005b99f0(0x03u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(a), vm_resolve_operand_005b99c0(b));
}

void __cdecl vm_emit_copy_005b9af0(void* dst, void* src) {
    vm_emit_op_005b99f0(0x04u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_neg_005b9b10(void* dst, void* src) {
    vm_emit_op_005b99f0(0x05u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_recip_005b9b30(void* dst, void* src) {
    vm_emit_op_005b99f0(0x06u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_sqrt_005b9b50(void* dst, void* src) {
    vm_emit_op_005b99f0(0x07u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_sin_005b9b70(void* dst, void* src) {
    vm_emit_op_005b99f0(0x08u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_cos_005b9b90(void* dst, void* src) {
    vm_emit_op_005b99f0(0x09u, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_clamp_pos_005b9bb0(void* dst, void* src) {
    vm_emit_op_005b99f0(0x0Au, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_abs_005b9bd0(void* dst, void* src) {
    vm_emit_op_005b99f0(0x0Bu, vm_resolve_operand_005b99c0(dst),
                        vm_resolve_operand_005b99c0(src), nullptr);
}

void __cdecl vm_emit_push_out_ptr_005b9bf0(void* handle) {
    vm_emit_op_005b99f0(0x0Cu, vm_resolve_operand_005b99c0(handle), nullptr, nullptr);
}

void __cdecl vm_emit_push_in_val_005b9c10(void* handle) {
    vm_emit_op_005b99f0(0x0Du, vm_resolve_operand_005b99c0(handle), nullptr, nullptr);
}

void __cdecl vm_emit_call_c_005b9c30(SymCallbackFn fn) {
    vm_emit_op_005b99f0(0x0Eu, reinterpret_cast<void*>(fn), nullptr, nullptr);
}

void __cdecl vm_emit_table_005b9c50(void* dst, const void* table, void* x) {
    vm_emit_op_005b99f0(0x0Fu, vm_resolve_operand_005b99c0(dst),
                        const_cast<void*>(table), vm_resolve_operand_005b99c0(x));
}

// Main 005B9CC0..005B9D10: kernel pool lifecycle & execution.
void __cdecl vm_reset_buffer_005b9cc0() {
    g_vm_pool_used = 0;
    for (std::size_t i = 0; i < kMaxVmKernels; ++i) {
        g_vm_kernel_begin[i] = 0;
        g_vm_kernel_len[i] = 0;
    }
    g_vm_kernel_count = 0;
    g_vm_active_kernel = 0;
    g_vm_recording = false;
}

void __cdecl vm_begin_kernel_005b9cd0() {
    vm_emit_op_005b99f0(0x10u, nullptr, nullptr, nullptr);
}

void __cdecl vm_reset_and_begin_005b9ce0() {
    vm_reset_buffer_005b9cc0();
    vm_begin_kernel_005b9cd0();
}

SymKernelFn __cdecl vm_end_kernel_005b9cf0() {
    vm_emit_op_005b99f0(0x11u, nullptr, nullptr, nullptr);
    if (g_vm_kernel_count >= kMaxVmKernels)
        return nullptr;
    const std::size_t finished = g_vm_kernel_count++;
    vm_begin_kernel_005b9cd0();
    return kVmTrampolines[finished];
}

void __cdecl vm_execute_kernel_005b9d10(SymKernelFn kernel) {
    if (kernel != nullptr)
        kernel();
}

} // namespace nr::physics
