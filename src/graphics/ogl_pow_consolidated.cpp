#include "ogl_pow.h"
#include "ogl_pow_errors.h"
#include <Windows.h>
#include <cfenv>
#include <cfloat>
#include <cmath>
#include <cstring>

// === src/graphics/ogl_pow_kernel.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10059662..10059834: legacy MSVCRT _CIpow x87 kernel.
// Callers now use std::pow directly.
void __cdecl ogl_x87_power_kernel_10059662() {}

// rend_ogl.dll 10059835: legacy MSVCRT _CIpow x87 parity helper.
void __cdecl ogl_pow_x87_parity_10059835() {}
}

// === src/graphics/ogl_pow_support.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005B3D0: legacy MSVCRT _CIpow binary error-frame helper.
void __cdecl ogl_pow_binary_error_frame_1005b3d0() {}

// rend_ogl.dll 1005B3E7: legacy MSVCRT _CIpow unary error-frame helper.
void __cdecl ogl_pow_unary_error_frame_1005b3e7() {}

// rend_ogl.dll 1005B430: legacy MSVCRT _CIpow x87 exp2 helper.
void __cdecl ogl_pow_exp2_1005b430() {}

// rend_ogl.dll 1005B445: legacy MSVCRT _CIpow x87 precision helper.
void __cdecl ogl_pow_set_precision_1005b445() {}

// rend_ogl.dll 1005B475: legacy MSVCRT _CIpow x87 load helper.
void __cdecl ogl_pow_load_1005b475() {}

// rend_ogl.dll 1005B4CE: legacy MSVCRT _CIpow control-word restore exit.
void __cdecl ogl_pow_control_exit_1005b4ce() {}

// rend_ogl.dll 1005B519: legacy MSVCRT _CIpow result range-check exit.
void __cdecl ogl_pow_result_exit_1005b519() {}
}

// === src/graphics/ogl_pow_special.cpp ===
namespace nr::graphics {

namespace {

inline double load_pow_double(const std::uint32_t words[2]) {
    double value = 0.0;
    std::memcpy(&value, words, sizeof(value));
    return value;
}

}

// rend_ogl.dll 1005B5BC..1005B6EB.
std::int32_t __cdecl ogl_pow_special_1005b5bc(double base, double exponent, double* out) {
    const double abs_base = (base < ogl_float_zero_10067440) ? -base : base;
    std::uint32_t base_words[2]{};
    std::uint32_t exp_words[2]{};
    std::memcpy(base_words, &base, sizeof(base_words));
    std::memcpy(exp_words, &exponent, sizeof(exp_words));

    const double pos_inf = load_pow_double(ogl_pow_infinity_10072c90);
    const double special_nan = load_pow_double(ogl_pow_special_nan_10072c98);
    const double neg_zero = load_pow_double(ogl_pow_negative_zero_10072cb0);

    if (exp_words[1] == 0x7ff00000u && exp_words[0] == 0u) {
        if (abs_base > ogl_divide_threshold_10067400) {
            *out = pos_inf;
            return 0;
        }
        if (abs_base < ogl_divide_threshold_10067400) {
            *out = 0.0;
            return 0;
        }
        *out = special_nan;
        return 1;
    }

    if (exp_words[1] == 0xfff00000u && exp_words[0] == 0u) {
        if (abs_base > ogl_divide_threshold_10067400) {
            *out = 0.0;
            return 0;
        }
        if (abs_base < ogl_divide_threshold_10067400) {
            *out = pos_inf;
            return 0;
        }
        *out = special_nan;
        return 1;
    }

    if (base_words[1] == 0x7ff00000u && base_words[0] == 0u) {
        if (exponent > ogl_float_zero_10067440) {
            *out = pos_inf;
        } else if (exponent < ogl_float_zero_10067440) {
            *out = 0.0;
        } else {
            *out = 1.0;
        }
        return 0;
    }

    if (base_words[1] == 0xfff00000u && base_words[0] == 0u) {
        const std::int32_t parity = ogl_pow_special_parity_1005b6ec(exponent);
        if (exponent > ogl_float_zero_10067440) {
            *out = (parity == 1) ? -pos_inf : pos_inf;
        } else if (exponent < ogl_float_zero_10067440) {
            *out = (parity == 1) ? neg_zero : 0.0;
        } else {
            *out = 1.0;
        }
        return 0;
    }

    return 0;
}

// rend_ogl.dll 1005B6EC..1005B750.
std::int32_t __cdecl ogl_pow_special_parity_1005b6ec(double value) {
    if ((ogl_pow_classify_10061c50(value) & 0x90u) != 0u) {
        return 0;
    }
    if (ogl_pow_round_1005da78(value) != value) {
        return 0;
    }
    const double half = value / load_pow_double(ogl_pow_two_100674e8);
    return (ogl_pow_round_1005da78(half) == half) ? 2 : 1;
}

// rend_ogl.dll 1005DA78..1005DA89.
double __cdecl ogl_pow_round_1005da78(double value) {
    return std::rint(value);
}

// rend_ogl.dll 1005DAB3..1005DB0C.
std::uint32_t __cdecl ogl_pow_special_type_1005dab3(double value) {
    std::uint32_t words[2]{};
    std::memcpy(words, &value, sizeof(words));

    if (words[1] == 0x7ff00000u && words[0] == 0u) {
        return 1;
    }
    if (words[1] == 0xfff00000u && words[0] == 0u) {
        return 2;
    }
    const auto top = static_cast<std::uint16_t>(words[1] >> 16);
    if ((top & 0x7ff8u) == 0x7ff8u) {
        return 3;
    }
    if ((top & 0x7ff0u) == 0x7ff0u && ((words[1] & 0x7ffffu) != 0u || words[0] != 0u)) {
        return 4;
    }
    return 0;
}

// rend_ogl.dll 10061C50..10061CE1.
std::uint32_t __cdecl ogl_pow_classify_10061c50(double value) {
    std::uint32_t words[2]{};
    std::memcpy(words, &value, sizeof(words));
    const auto top = static_cast<std::uint16_t>(words[1] >> 16);

    if ((top & 0x7ff0u) == 0x7ff0u) {
        switch (ogl_pow_special_type_1005dab3(value)) {
        case 1: return 0x200u;
        case 2: return 0x004u;
        case 3: return 0x002u;
        default: return 0x001u;
        }
    }

    const bool negative = (top & 0x8000u) != 0u;
    if ((top & 0x7ff0u) == 0u && ((words[1] & 0xfffffu) != 0u || words[0] != 0u)) {
        return negative ? 0x010u : 0x080u;
    }
    if (value == ogl_float_zero_10067440) {
        return negative ? 0x020u : 0x040u;
    }
    return negative ? 0x008u : 0x100u;
}
}

// === src/graphics/ogl_pow_data.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100724C8, complete 4-byte writable payload.
alignas(4) char ogl_pow_name_100724c8[4] = "pow";
// rend_ogl.dll 10072810, complete 10-byte writable payload.
alignas(4) std::uint8_t ogl_pow_pole_10072810[10] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xff, 0x7f};
// rend_ogl.dll 10072870, complete 10-byte writable payload.
alignas(4) std::uint8_t ogl_pow_nan_10072870[10] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xff, 0xff};
// rend_ogl.dll 100724C0, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_half_100724c0[2] = {0x00000000, 0x3fe00000};
// rend_ogl.dll 100674CC, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_upshift_100674cc[2] = {0x00000000, 0x40980000};
// rend_ogl.dll 100674BC, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_minimum_100674bc[2] = {0x00000000, 0x00100000};
// rend_ogl.dll 100674DC, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_underflow_100674dc[2] = {0x00000000, 0x00000000};
// rend_ogl.dll 100674C4, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_downshift_100674c4[2] = {0x00000000, 0xc0980000};
// rend_ogl.dll 100674B4, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_maximum_100674b4[2] = {0xffffffff, 0x7fefffff};
// rend_ogl.dll 100674D4, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_overflow_100674d4[2] = {0x00000000, 0x7ff00000};
// rend_ogl.dll 10072C98, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_special_nan_10072c98[2] = {0x00000000, 0xfff80000};
// rend_ogl.dll 10072C90, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_infinity_10072c90[2] = {0x00000000, 0x7ff00000};
// rend_ogl.dll 10072CB0, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_negative_zero_10072cb0[2] = {0x00000000, 0x80000000};
// rend_ogl.dll 100674E8, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_two_100674e8[2] = {0x00000000, 0x40000000};
}

// === src/graphics/ogl_pow_errors.cpp ===
namespace nr::graphics {

namespace {

struct OglMathErrRecord {
    std::int32_t type;
    const char* name;
    double arg1;
    double arg2;
    double retval;
};

}

// rend_ogl.dll 10061B80..10061C4F.
void __cdecl ogl_pow_error_dispatch_10061b80(std::uint32_t op_code, void* exc_ptr, std::uint16_t* cw_ptr) {
    auto* exc = static_cast<OglMathErrRecord*>(exc_ptr);
    std::uint32_t cw = *cw_ptr;
    std::uint32_t flags = 0;
    bool run_handler = true;

    switch (exc->type) {
    case 1:
    case 5:
        flags = 0x08u;
        break;
    case 2:
        flags = 0x04u;
        break;
    case 3:
        flags = 0x11u;
        break;
    case 4:
        flags = 0x12u;
        break;
    case 7:
        exc->type = 1;
        run_handler = false;
        break;
    case 8:
        flags = 0x10u;
        break;
    default:
        run_handler = false;
        break;
    }

    if (run_handler && ogl_pow_handle_masked_1005d75f(flags, &exc->retval, cw) == 0u) {
        std::uint8_t fp_record[0x58]{};
        auto& op2_flags = *reinterpret_cast<std::uint32_t*>(fp_record + 0x38);
        if (op_code == 0x10u || op_code == 0x16u || op_code == 0x1du) {
            *reinterpret_cast<double*>(fp_record + 0x28) = exc->arg2;
            op2_flags = (op2_flags & ~0x1cu) | 0x03u;
        } else {
            op2_flags &= ~0x01u;
        }
        ogl_pow_raise_record_1005d4ac(fp_record, &cw, flags, op_code, &exc->arg1, &exc->retval);
    }

    ogl_pow_control_1005dbeb(cw, 0xffffu);
    if (exc->type == 8 ||
        ogl_pow_matherr_selector_100750a8 != 0u ||
        ogl_pow_default_matherr_100626c7(exc) == 0) {
        ogl_pow_set_errno_1005d9fe(exc->type);
    }
}

// rend_ogl.dll 1005D9FE..1005DA25.
void __cdecl ogl_pow_set_errno_1005d9fe(std::int32_t error_type) {
    if (error_type == 1) {
        *static_cast<std::int32_t*>(ogl_error_pointer_100626b5()) = 0x21;
    } else if (error_type > 1 && error_type <= 3) {
        *static_cast<std::int32_t*>(ogl_error_pointer_100626b5()) = 0x22;
    }
}

// rend_ogl.dll 100626C7..100626C9.
std::int32_t __cdecl ogl_pow_default_matherr_100626c7(void*) {
    return 0;
}
}

// === src/graphics/ogl_pow_exception.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005D4AC..1005D75E.
void __cdecl ogl_pow_raise_record_1005d4ac(
    void* record_ptr,
    std::uint32_t* cw_ptr,
    std::uint32_t flags,
    std::uint32_t op_code,
    const double* arg1,
    double* retval) {
    auto* rec = static_cast<std::uint8_t*>(record_ptr);
    auto& header = *reinterpret_cast<std::uint32_t*>(rec + 0x00);
    auto& cause = *reinterpret_cast<std::uint32_t*>(rec + 0x04);
    auto& enable = *reinterpret_cast<std::uint32_t*>(rec + 0x08);
    auto& status = *reinterpret_cast<std::uint32_t*>(rec + 0x0C);

    cause = 0;
    enable = 0;
    status = 0;

    DWORD exception_code = flags;
    if ((flags & 0x10u) != 0u) {
        exception_code = STATUS_FLOAT_INEXACT_RESULT;
        cause |= 0x01u;
    }
    if ((flags & 0x02u) != 0u) {
        exception_code = STATUS_FLOAT_UNDERFLOW;
        cause |= 0x02u;
    }
    if ((flags & 0x01u) != 0u) {
        exception_code = STATUS_FLOAT_OVERFLOW;
        cause |= 0x04u;
    }
    if ((flags & 0x04u) != 0u) {
        exception_code = STATUS_FLOAT_DIVIDE_BY_ZERO;
        cause |= 0x08u;
    }
    if ((flags & 0x08u) != 0u) {
        exception_code = STATUS_FLOAT_INVALID_OPERATION;
        cause |= 0x10u;
    }

    const std::uint32_t inv_cw = ~(*cw_ptr);
    enable = (enable & ~0x10u) | ((inv_cw & 0x01u) << 4);
    enable = (enable & ~0x08u) | ((inv_cw & 0x04u) << 1);
    enable = (enable & ~0x04u) | ((inv_cw >> 1) & 0x04u);
    enable = (enable & ~0x02u) | ((inv_cw >> 3) & 0x02u);
    enable = (enable & ~0x01u) | ((inv_cw >> 5) & 0x01u);

    const std::uint32_t sw = static_cast<std::uint32_t>(ogl_pow_status_1005dbce());
    if ((sw & 0x01u) != 0u) status |= 0x10u;
    if ((sw & 0x04u) != 0u) status |= 0x08u;
    if ((sw & 0x08u) != 0u) status |= 0x04u;
    if ((sw & 0x10u) != 0u) status |= 0x02u;
    if ((sw & 0x20u) != 0u) status |= 0x01u;

    switch (*cw_ptr & 0x0c00u) {
    case 0x0000u:
        header &= ~0x03u;
        break;
    case 0x0400u:
        header = (header & ~0x02u) | 0x01u;
        break;
    case 0x0800u:
        header = (header & ~0x01u) | 0x02u;
        break;
    case 0x0c00u:
        header |= 0x03u;
        break;
    }

    switch (*cw_ptr & 0x0300u) {
    case 0x0000u:
        header = (header & ~0x14u) | 0x08u;
        break;
    case 0x0200u:
        header = (header & ~0x18u) | 0x04u;
        break;
    case 0x0300u:
        header &= ~0x1cu;
        break;
    }

    header = (header & 0xfffe001fu) | ((op_code & 0x0fffu) << 5);

    auto& op1_flags = *reinterpret_cast<std::uint32_t*>(rec + 0x20);
    op1_flags |= 0x01u;
    op1_flags = (op1_flags & ~0x1cu) | 0x02u;
    *reinterpret_cast<double*>(rec + 0x10) = *arg1;

    auto& res_flags = *reinterpret_cast<std::uint32_t*>(rec + 0x50);
    res_flags |= 0x01u;
    res_flags = (res_flags & ~0x1cu) | 0x02u;
    *reinterpret_cast<double*>(rec + 0x40) = *retval;

    ogl_pow_clear_status_1005dbdc();
    const ULONG_PTR exc_arg = reinterpret_cast<ULONG_PTR>(record_ptr);
    RaiseException(exception_code, 0, 1, &exc_arg);

    if ((enable & 0x10u) != 0u) *cw_ptr &= ~0x01u;
    if ((enable & 0x08u) != 0u) *cw_ptr &= ~0x04u;
    if ((enable & 0x04u) != 0u) *cw_ptr &= ~0x08u;
    if ((enable & 0x02u) != 0u) *cw_ptr &= ~0x10u;
    if ((enable & 0x01u) != 0u) *cw_ptr &= ~0x20u;

    switch (header & 0x03u) {
    case 0:
        *cw_ptr &= 0xfffff3ffu;
        break;
    case 1:
        *cw_ptr = (*cw_ptr & ~0x0800u) | 0x0400u;
        break;
    case 2:
        *cw_ptr = (*cw_ptr & ~0x0400u) | 0x0800u;
        break;
    case 3:
        *cw_ptr |= 0x0c00u;
        break;
    }

    switch ((header >> 2) & 0x07u) {
    case 0:
        *cw_ptr = (*cw_ptr & 0xfffff3ffu) | 0x0300u;
        break;
    case 1:
        *cw_ptr = (*cw_ptr & 0xfffff3ffu) | 0x0200u;
        break;
    case 2:
        *cw_ptr &= 0xfffff3ffu;
        break;
    }

    *retval = *reinterpret_cast<const double*>(rec + 0x40);
}
}

// === src/graphics/ogl_pow_exception_math.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005D75F..1005D975.
std::uint32_t __cdecl ogl_pow_handle_masked_1005d75f(std::uint32_t flags, double* retval, std::uint32_t cw) {
    std::uint32_t remaining = flags & 0x1fu;

    if ((flags & 0x08u) != 0u && (cw & 0x01u) != 0u) {
        ogl_pow_raise_flags_1005dc0e(0x01u);
        remaining &= ~0x08u;
    } else if ((flags & 0x04u) != 0u && (cw & 0x04u) != 0u) {
        ogl_pow_raise_flags_1005dc0e(0x04u);
        remaining &= ~0x04u;
    } else if ((flags & 0x01u) != 0u && (cw & 0x08u) != 0u) {
        ogl_pow_raise_flags_1005dc0e(0x08u);
        double max_finite = 0.0;
        double pos_inf = 0.0;
        std::memcpy(&max_finite, ogl_pow_exception_maximum_10072ca0, sizeof(max_finite));
        std::memcpy(&pos_inf, ogl_pow_infinity_10072c90, sizeof(pos_inf));
        const bool positive = *retval > ogl_float_zero_10067440;
        switch (cw & 0x0c00u) {
        case 0x0000u:
            *retval = positive ? pos_inf : -pos_inf;
            break;
        case 0x0400u:
            *retval = positive ? max_finite : -pos_inf;
            break;
        case 0x0800u:
            *retval = positive ? pos_inf : -max_finite;
            break;
        case 0x0c00u:
            *retval = positive ? max_finite : -max_finite;
            break;
        }
        remaining &= ~0x01u;
    } else if ((flags & 0x02u) != 0u && (cw & 0x10u) != 0u) {
        bool inexact = (flags & 0x10u) != 0u;
        double value = *retval;
        if (value == ogl_float_zero_10067440) {
            inexact = true;
        } else {
            std::int32_t exp = 0;
            value = ogl_pow_decompose_1005db0d(value, &exp);
            const std::int32_t shifted_exp = exp - 0x600;
            if (shifted_exp < -0x432) {
                value = 0.0;
                inexact = true;
            } else {
                const bool negative = value < ogl_float_zero_10067440;
                std::uint32_t words[2]{};
                std::memcpy(words, &value, sizeof(words));
                words[1] = (words[1] & 0x000fffffu) | 0x00100000u;
                if (shifted_exp < -0x3fd) {
                    const std::int32_t shift_count = -0x3fd - shifted_exp;
                    for (std::int32_t i = 0; i < shift_count; ++i) {
                        if ((words[0] & 1u) != 0u) {
                            inexact = true;
                        }
                        words[0] = (words[0] >> 1) | ((words[1] & 1u) << 31);
                        words[1] >>= 1;
                    }
                }
                std::memcpy(&value, words, sizeof(value));
                if (negative) {
                    value = -value;
                }
            }
            *retval = value;
        }
        if (inexact) {
            ogl_pow_raise_flags_1005dc0e(0x10u);
        }
        remaining &= ~0x02u;
    }

    if ((flags & 0x10u) != 0u && (cw & 0x20u) != 0u) {
        ogl_pow_raise_flags_1005dc0e(0x20u);
        remaining &= ~0x10u;
    }
    return remaining == 0u ? 1u : 0u;
}

namespace {

std::uint16_t x87_cw_from_crt(unsigned int crt_cw) {
    std::uint16_t cw = 0x0040u;
    if ((crt_cw & _EM_INVALID) != 0u) cw |= 0x0001u;
    if ((crt_cw & _EM_DENORMAL) != 0u) cw |= 0x0002u;
    if ((crt_cw & _EM_ZERODIVIDE) != 0u) cw |= 0x0004u;
    if ((crt_cw & _EM_OVERFLOW) != 0u) cw |= 0x0008u;
    if ((crt_cw & _EM_UNDERFLOW) != 0u) cw |= 0x0010u;
    if ((crt_cw & _EM_INEXACT) != 0u) cw |= 0x0020u;

    switch (crt_cw & _MCW_PC) {
    case _PC_24: break;
    case _PC_53: cw |= 0x0200u; break;
    case _PC_64: cw |= 0x0300u; break;
    default: cw |= 0x0200u; break;
    }

    switch (crt_cw & _MCW_RC) {
    case _RC_NEAR: break;
    case _RC_DOWN: cw |= 0x0400u; break;
    case _RC_UP:   cw |= 0x0800u; break;
    case _RC_CHOP: cw |= 0x0c00u; break;
    default: break;
    }

    if ((crt_cw & _MCW_IC) == _IC_AFFINE) cw |= 0x1000u;
    return cw;
}

std::uint16_t x87_sw_from_crt(unsigned int crt_sw) {
    std::uint16_t sw = 0u;
    if ((crt_sw & _SW_INVALID) != 0u) sw |= 0x0001u;
    if ((crt_sw & _SW_DENORMAL) != 0u) sw |= 0x0002u;
    if ((crt_sw & _SW_ZERODIVIDE) != 0u) sw |= 0x0004u;
    if ((crt_sw & _SW_OVERFLOW) != 0u) sw |= 0x0008u;
    if ((crt_sw & _SW_UNDERFLOW) != 0u) sw |= 0x0010u;
    if ((crt_sw & _SW_INEXACT) != 0u) sw |= 0x0020u;
    return sw;
}

}

// rend_ogl.dll 1005DBEB..1005DC0D: read and update x87 control word bits via _control87.
std::int32_t __cdecl ogl_pow_control_1005dbeb(std::uint32_t new_cw, std::uint32_t mask) {
    const std::uint16_t old_cw = x87_cw_from_crt(_control87(0u, 0u));
    const std::uint16_t merged =
        static_cast<std::uint16_t>((old_cw & ~mask) | (new_cw & mask));

    unsigned int crt_val = 0u;
    unsigned int crt_mask = 0u;

    if ((mask & 0x0001u) != 0u) { crt_mask |= _EM_INVALID;    if ((merged & 0x0001u) != 0u) crt_val |= _EM_INVALID; }
    if ((mask & 0x0002u) != 0u) { crt_mask |= _EM_DENORMAL;   if ((merged & 0x0002u) != 0u) crt_val |= _EM_DENORMAL; }
    if ((mask & 0x0004u) != 0u) { crt_mask |= _EM_ZERODIVIDE; if ((merged & 0x0004u) != 0u) crt_val |= _EM_ZERODIVIDE; }
    if ((mask & 0x0008u) != 0u) { crt_mask |= _EM_OVERFLOW;   if ((merged & 0x0008u) != 0u) crt_val |= _EM_OVERFLOW; }
    if ((mask & 0x0010u) != 0u) { crt_mask |= _EM_UNDERFLOW;  if ((merged & 0x0010u) != 0u) crt_val |= _EM_UNDERFLOW; }
    if ((mask & 0x0020u) != 0u) { crt_mask |= _EM_INEXACT;    if ((merged & 0x0020u) != 0u) crt_val |= _EM_INEXACT; }

    if ((mask & 0x0300u) != 0u) {
        crt_mask |= _MCW_PC;
        switch (merged & 0x0300u) {
        case 0x0000u: crt_val |= _PC_24; break;
        case 0x0200u: crt_val |= _PC_53; break;
        default:      crt_val |= _PC_64; break;
        }
    }

    if ((mask & 0x0c00u) != 0u) {
        crt_mask |= _MCW_RC;
        switch (merged & 0x0c00u) {
        case 0x0000u: crt_val |= _RC_NEAR; break;
        case 0x0400u: crt_val |= _RC_DOWN; break;
        case 0x0800u: crt_val |= _RC_UP;   break;
        default:      crt_val |= _RC_CHOP; break;
        }
    }

    if ((mask & 0x1000u) != 0u) {
        crt_mask |= _MCW_IC;
        crt_val |= ((merged & 0x1000u) != 0u) ? _IC_AFFINE : _IC_PROJECTIVE;
    }

    if (crt_mask != 0u) {
        _control87(crt_val, crt_mask);
    }
    return static_cast<std::int32_t>(static_cast<std::int16_t>(old_cw));
}

// rend_ogl.dll 1005DBCE..1005DBDB: read x87 status word bits via _status87.
std::int32_t __cdecl ogl_pow_status_1005dbce() {
    return static_cast<std::int32_t>(static_cast<std::int16_t>(x87_sw_from_crt(_status87())));
}

// rend_ogl.dll 1005DBDC..1005DBEA: read and clear x87 status word via _clear87.
std::int32_t __cdecl ogl_pow_clear_status_1005dbdc() {
    return static_cast<std::int32_t>(static_cast<std::int16_t>(x87_sw_from_crt(_clear87())));
}

// rend_ogl.dll 1005DB0D..1005DBCD.
double __cdecl ogl_pow_decompose_1005db0d(double value, std::int32_t* out_exp) {
    if (value == ogl_float_zero_10067440) {
        *out_exp = 0;
        return 0.0;
    }

    std::uint32_t words[2]{};
    std::memcpy(words, &value, sizeof(words));
    const auto top = static_cast<std::uint16_t>(words[1] >> 16);

    if ((top & 0x7ff0u) == 0u && ((words[1] & 0xfffffu) != 0u || words[0] != 0u)) {
        const bool negative = value < ogl_float_zero_10067440;
        std::int32_t exp = -0x3fd;
        while ((words[1] & 0x00100000u) == 0u) {
            words[1] = (words[1] << 1) | (words[0] >> 31);
            words[0] <<= 1;
            --exp;
        }
        words[1] &= ~0x00100000u;
        if (negative) {
            words[1] |= 0x80000000u;
        }
        std::memcpy(&value, words, sizeof(value));
        *out_exp = exp;
        return ogl_pow_set_exponent_1005da8a(value, 0);
    }

    const double result = ogl_pow_set_exponent_1005da8a(value, 0);
    *out_exp = static_cast<std::int32_t>((top >> 4) & 0x7ffu) - 0x3fe;
    return result;
}

// rend_ogl.dll 1005DC0E..1005DC63: raise IEEE-754 floating-point exception flags.
void __cdecl ogl_pow_raise_flags_1005dc0e(std::uint32_t flags) {
    int excepts = 0;
    if ((flags & 0x01u) != 0u) excepts |= FE_INVALID;
    if ((flags & 0x04u) != 0u) excepts |= FE_DIVBYZERO;
    if ((flags & 0x08u) != 0u) excepts |= FE_OVERFLOW;
    if ((flags & 0x10u) != 0u) excepts |= FE_UNDERFLOW;
    if ((flags & 0x20u) != 0u) excepts |= FE_INEXACT;
    if (excepts != 0) {
        std::feraiseexcept(excepts);
    }
}

// rend_ogl.dll 1005DA8A..1005DAB2.
double __cdecl ogl_pow_set_exponent_1005da8a(double value, std::int32_t exponent) {
    std::uint32_t words[2]{};
    std::memcpy(words, &value, sizeof(words));
    const std::uint16_t top = static_cast<std::uint16_t>(words[1] >> 16);
    const std::uint16_t new_top = static_cast<std::uint16_t>(
        (top & 0x800fu) | ((static_cast<std::uint32_t>(exponent + 0x3fe) << 4) & 0x7ff0u));
    words[1] = (words[1] & 0x0000ffffu) | (static_cast<std::uint32_t>(new_top) << 16);
    std::memcpy(&value, words, sizeof(value));
    return value;
}
}

// === src/graphics/ogl_pow_errors_data.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10072CA0, the largest finite binary64 value.
alignas(4) std::uint32_t ogl_pow_exception_maximum_10072ca0[2] = {0xffffffff, 0x7fefffff};
// rend_ogl.dll 10072CB8, complete writable 10-byte payload.
alignas(4) std::uint8_t ogl_pow_exception_large_10072cb8[10] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x10, 0x44};
// rend_ogl.dll 10072CC4, complete writable 10-byte payload.
alignas(4) std::uint8_t ogl_pow_exception_tiny_10072cc4[10] = {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x30};
// rend_ogl.dll 100750A8, complete writable 4-byte payload.
alignas(4) volatile std::uint32_t ogl_pow_matherr_selector_100750a8 = 0x00002694;
}
