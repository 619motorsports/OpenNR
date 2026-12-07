#include "../platform/msvc_alias.h"
#include "../core/x87_trig.h"

#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <fpieee.h>
#include <windows.h>

NR_ASSERT_X87_80();

namespace nr2003::menus::config {
std::uint32_t* __cdecl crt_errno_00426303();
extern std::uint32_t volatile crt_x87_fast_mode_00446cec;

namespace {
constexpr double angle_limit_0042f2f8 = 0x1.921fb54441c5fp+2;
constexpr double chord_tolerance_0042f330 = 0x1.1df46a2529155p-7;

std::uint16_t x87_control() {
    const unsigned cw = _control87(0u, 0u);
    std::uint16_t word = 0;
    if (cw & _EM_INVALID) word |= 0x0001u;
    if (cw & _EM_DENORMAL) word |= 0x0002u;
    if (cw & _EM_ZERODIVIDE) word |= 0x0004u;
    if (cw & _EM_OVERFLOW) word |= 0x0008u;
    if (cw & _EM_UNDERFLOW) word |= 0x0010u;
    if (cw & _EM_INEXACT) word |= 0x0020u;
    switch (cw & _MCW_PC) {
    case _PC_24: break;
    case _PC_53: word |= 0x0200u; break;
    default: word |= 0x0300u; break;
    }
    switch (cw & _MCW_RC) {
    case _RC_DOWN: word |= 0x0400u; break;
    case _RC_UP: word |= 0x0800u; break;
    case _RC_CHOP: word |= 0x0c00u; break;
    default: break;
    }
    return word;
}

void set_x87_control(std::uint16_t word) {
    unsigned cw = 0;
    if (word & 0x0001u) cw |= _EM_INVALID;
    if (word & 0x0002u) cw |= _EM_DENORMAL;
    if (word & 0x0004u) cw |= _EM_ZERODIVIDE;
    if (word & 0x0008u) cw |= _EM_OVERFLOW;
    if (word & 0x0010u) cw |= _EM_UNDERFLOW;
    if (word & 0x0020u) cw |= _EM_INEXACT;
    switch (word & 0x0300u) {
    case 0x0000u: cw |= _PC_24; break;
    case 0x0200u: cw |= _PC_53; break;
    default: cw |= _PC_64; break;
    }
    switch (word & 0x0c00u) {
    case 0x0400u: cw |= _RC_DOWN; break;
    case 0x0800u: cw |= _RC_UP; break;
    case 0x0c00u: cw |= _RC_CHOP; break;
    default: cw |= _RC_NEAR; break;
    }
    _control87(cw, _MCW_EM | _MCW_PC | _MCW_RC);
}

std::uint16_t x87_status() {
    const unsigned sw = _status87();
    std::uint16_t word = 0;
    if (sw & _SW_INVALID) word |= 0x0001u;
    if (sw & _SW_DENORMAL) word |= 0x0002u;
    if (sw & _SW_ZERODIVIDE) word |= 0x0004u;
    if (sw & _SW_OVERFLOW) word |= 0x0008u;
    if (sw & _SW_UNDERFLOW) word |= 0x0010u;
    if (sw & _SW_INEXACT) word |= 0x0020u;
    return word;
}

std::uint16_t x87_compare(long double value, const double& bound) {
    const long double rhs = static_cast<long double>(bound);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

long double x87_pi() {
    return 3.141592653589793238462643383279502884L;
}

long double x87_sqrt(long double value) {
    return __builtin_sqrtl(value);
}

// Config's 32-bit record passed to RaiseException.
struct X87ExceptionValue {
    double binary64;
    std::uint32_t value_tail[2];
    unsigned valid : 1;
    unsigned format : 4;
    std::uint32_t padding;
};

struct X87ExceptionRecord {
    unsigned rounding_mode : 2;
    unsigned precision : 3;
    unsigned operation : 12;
    _FPIEEE_EXCEPTION_FLAGS cause;
    _FPIEEE_EXCEPTION_FLAGS enable;
    _FPIEEE_EXCEPTION_FLAGS status;
    X87ExceptionValue operand1;
    X87ExceptionValue operand2;
    X87ExceptionValue result;
};

NR_ASSERT_LAYOUT_32((sizeof(X87ExceptionRecord) == 0x58), "");
NR_ASSERT_LAYOUT_32((offsetof(X87ExceptionRecord, cause) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(X87ExceptionRecord, operand1) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(X87ExceptionRecord, result) == 0x40), "");

_FPIEEE_EXCEPTION_FLAGS exception_flags(unsigned bits) {
    return {(bits & 0x20) != 0, (bits & 0x10) != 0, (bits & 8) != 0,
            (bits & 4) != 0, (bits & 1) != 0};
}

// Config 00428080: the unary invalid-operation path used by acos.
std::uint16_t raise_acos_domain(std::uint16_t control, double argument, double& result) {
    const auto status = x87_status();
    X87ExceptionRecord record{};
    record.rounding_mode = (control >> 10) & 3;
    const auto precision = control & 0x300;
    if (precision != 0x100)
        record.precision = precision == 0x300 ? _FpPrecisionFull :
                           precision == 0x200 ? _FpPrecision53 : _FpPrecision24;
    record.operation = _FpCodeAcos;
    record.cause.InvalidOperation = 1;
    record.enable = exception_flags(~control);
    record.status = exception_flags(status);
    record.operand1.valid = 1;
    record.operand1.format = _FpFormatFp64;
    record.result.valid = 1;
    record.result.format = _FpFormatFp64;
    record.operand1.binary64 = argument;
    record.result.binary64 = result;
    _clearfp();
    const ULONG_PTR parameter = reinterpret_cast<ULONG_PTR>(&record);
    RaiseException(EXCEPTION_FLT_INVALID_OPERATION, 0, 1, &parameter);

    const auto& enable = record.enable;
    if (enable.InvalidOperation) control &= ~1u;
    if (enable.ZeroDivide) control &= ~4u;
    if (enable.Overflow) control &= ~8u;
    if (enable.Underflow) control &= ~0x10u;
    if (enable.Inexact) control &= ~0x20u;
    control = (control & ~0xc00u) | (record.rounding_mode << 10);
    if (record.precision <= _FpPrecision24) {
        const auto bits = record.precision == _FpPrecisionFull ? 0x300u :
                          record.precision == _FpPrecision53 ? 0x200u : 0u;
        control = (control & ~0xc00u) | bits;
    }
    result = record.result.binary64;
    return control;
}

enum class AcosStatus { normal, domain, quiet_nan, inexact };

// Config 0042BCF0, 00428333, and 004285B2: the acos status cases.
long double report_acos(AcosStatus status, std::uint16_t control, double argument, long double value) {
    double rounded = static_cast<double>(value);
    if (status == AcosStatus::inexact) {
        volatile double inexact = static_cast<double>(x87_pi());
        (void)inexact;
    } else if (status == AcosStatus::domain) {
        if ((control & 1u) != 0) {
            volatile double invalid = 0.0;
            invalid = invalid / invalid;
            (void)invalid;
        } else {
            control = raise_acos_domain(control, argument, rounded);
        }
    }
    set_x87_control(control);
    if (status != AcosStatus::inexact)
        *crt_errno_00426303() = 0x21;
    return rounded;
}

// Config 00425010. Classify the rounded copy but use the extended input for math.
[[gnu::noinline]] long double crt_x87_acos_00425010(long double input) {
    volatile double argument_home = static_cast<double>(input);
    const double argument = argument_home;
    const auto bits = __builtin_bit_cast(std::uint64_t, argument);
    const auto magnitude = bits & 0x7fffffffffffffffull;
    const auto control = x87_control();
    constexpr std::uint64_t one = 0x3ff0000000000000ull;
    constexpr std::uint64_t infinity = 0x7ff0000000000000ull;
    constexpr std::uint64_t quiet = 0x8000000000000ull;
    AcosStatus status = AcosStatus::normal;
    long double answer;
    if (magnitude > infinity) {
        if ((magnitude & quiet) == 0) {
            answer = input + 1.0L;
            status = AcosStatus::domain;
        } else {
            answer = input;
            status = AcosStatus::quiet_nan;
        }
    } else {
        if (magnitude < infinity && control != 0x027f)
            set_x87_control((control & 0x0300) | 0x007f);
        if (magnitude < one) {
            const auto sum = 1.0L + input;
            const auto difference = 1.0L - input;
            answer = core::binding_atan(x87_sqrt(difference * sum), input);
        } else if (magnitude == one) {
            answer = (bits >> 63) != 0 ? x87_pi() : 0.0L;
        } else {
            answer = -__builtin_nanl("");
            status = AcosStatus::domain;
        }
    }

    if (crt_x87_fast_mode_00446cec == 0) {
        if (status == AcosStatus::normal && control != 0x027f &&
            (control & 0x20) != 0 && (x87_status() & 0x20) != 0)
            status = AcosStatus::inexact;
        if (status != AcosStatus::normal)
            return report_acos(status, control, argument, answer);
    }
    if (control != 0x027f)
        set_x87_control(control);
    return answer;
}

double segment_double(const void* object, std::size_t offset) {
    double value;
    __builtin_memcpy(&value, static_cast<const unsigned char*>(object) + offset, sizeof(value));
    return value;
}

template<class T>
T native_pointer(const void* object, std::size_t offset) {
    T value;
    __builtin_memcpy(&value, static_cast<const unsigned char*>(object) + offset, sizeof(value));
    return value;
}

// Config 00423B50. A short vector uses the positive X axis.
void normalize_vertex_00423b50(volatile float* vector) {
    constexpr double minimum_length_0042f8d0 = 0x1.79ca1p-67;
    const auto x = static_cast<long double>(vector[0]);
    const auto y = static_cast<long double>(vector[1]);
    const auto z = static_cast<long double>(vector[2]);
    const auto length = x87_sqrt(x * x + y * y + z * z);
    if ((x87_compare(length, minimum_length_0042f8d0) & 0x4100) == 0x100) {
        vector[0] = 1.0f;
        vector[1] = 0.0f;
        vector[2] = 0.0f;
        return;
    }
    const auto inverse = 1.0L / length;
    vector[0] = static_cast<float>(inverse * vector[0]);
    vector[1] = static_cast<float>(inverse * vector[1]);
    vector[2] = static_cast<float>(inverse * vector[2]);
}
}

// Config 00407B1D. Unordered angles fail both bounds.
bool __fastcall segment_angle_in_range_00407b1d(const void* angle) {
    if ((x87_compare(segment_double(angle, 0), 0.0) & 0x100) != 0)
        return false;
    const auto bounds = x87_compare(segment_double(angle, 0), angle_limit_0042f2f8) & 0x4100;
    return bounds == 0x100 || bounds == 0x4000;
}

// Config 00407BB9. The normalized chord components round to double before either dot product.
bool __fastcall segment_chord_aligned_00407bb9(const void* object) {
    const auto dx = static_cast<long double>(segment_double(object, 0x28)) - segment_double(object, 0x10);
    const auto dy = static_cast<long double>(segment_double(object, 0x30)) - segment_double(object, 0x18);
    const auto dy_squared = dy * dy;
    const auto dx_squared = dx * dx;
    const auto inverse_length = 1.0L / x87_sqrt(dx_squared + dy_squared);
    volatile double x = static_cast<double>(inverse_length * dx);
    volatile double y = static_cast<double>(inverse_length * dy);
    for (std::size_t offset = 0x20; offset <= 0x38; offset += 0x18) {
        const auto sine_component = core::binding_sin(segment_double(object, offset)) * y;
        const auto cosine_component = core::binding_cos(segment_double(object, offset)) * x;
        const auto angle = crt_x87_acos_00425010(cosine_component + sine_component);
        if ((x87_compare(angle, chord_tolerance_0042f330) & 0x4100) == 0)
            return false;
    }
    return true;
}

// Config 0040DAD0. Keep the native single-precision spills inside the triangle normal.
void __fastcall remap_plain_vertex_0040dad0(void* visitor, void*, std::uint32_t target,
    std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    const auto* object = native_pointer<const void*>(visitor, 8);
    const auto* x = native_pointer<const double*>(object, 0x74);
    const auto* y = native_pointer<const double*>(object, 0x78);
    const auto* z = native_pointer<const double*>(object, 0x7c);
    volatile float first_x = static_cast<float>(x[first]);
    volatile float first_y = static_cast<float>(y[first]);
    volatile float first_z = static_cast<float>(z[first]);
    const auto second_x = static_cast<long double>(x[second]);
    const auto second_y = static_cast<long double>(y[second]);
    volatile float second_z = static_cast<float>(z[second]);
    const auto third_x = static_cast<long double>(x[third]);
    volatile float third_y = static_cast<float>(y[third]);
    volatile float third_z = static_cast<float>(z[third]);

    volatile float edge_x = static_cast<float>(second_x - first_x);
    volatile float edge_y = static_cast<float>(second_y - first_y);
    volatile float edge_z = static_cast<float>(static_cast<long double>(second_z) - first_z);
    volatile float next_x = static_cast<float>(third_x - second_x);
    const auto next_y = static_cast<long double>(third_y) - second_y;
    const auto next_z = static_cast<long double>(third_z) - second_z;
    volatile float normal[3];
    normal[2] = static_cast<float>(static_cast<long double>(edge_y) * next_x - next_y * edge_x);
    normal[0] = static_cast<float>(next_y * edge_z - next_z * edge_y);
    normal[1] = static_cast<float>(next_z * edge_x - static_cast<long double>(edge_z) * next_x);
    normalize_vertex_00423b50(normal);

    native_pointer<double*>(native_pointer<void*>(visitor, 4), 0x74)[target] = first_x;
    native_pointer<double*>(native_pointer<void*>(visitor, 4), 0x78)[target] = first_y;
    native_pointer<double*>(native_pointer<void*>(visitor, 4), 0x7c)[target] = first_z;
    native_pointer<double*>(native_pointer<void*>(visitor, 4), 0x84)[target] = normal[0];
    native_pointer<double*>(native_pointer<void*>(visitor, 4), 0x88)[target] = normal[1];
    native_pointer<double*>(native_pointer<void*>(visitor, 4), 0x8c)[target] = normal[2];
}
}
