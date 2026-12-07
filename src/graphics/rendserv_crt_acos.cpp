#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include <cmath>
#include <cstdint>

extern "C" {
std::int32_t* __cdecl rendserv_crt_errno_10032ffb();
volatile std::uint32_t rendserv_crt_x87_fast_mode_10042de4 = 0;

long double __cdecl rendserv_crt_acos_10029470(long double input) {
    if (input < -1.0L || input > 1.0L) {
        *rendserv_crt_errno_10032ffb() = 0x21;
    }
    return std::acos(input);
}
}
#else
#include "../core/x87_trig.h"

#include <cfloat>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fpieee.h>
#include <windows.h>

NR_ASSERT_X87_80();

extern "C" {
std::int32_t* __cdecl rendserv_crt_errno_10032ffb();
volatile std::uint32_t rendserv_crt_x87_fast_mode_10042de4 = 0;
}

namespace {
constexpr std::uint16_t default_control = 0x027f;
constexpr std::uint16_t precision_mask = 0x0300;
constexpr std::uint16_t rounding_mask = 0x0c00;
constexpr std::uint16_t invalid_flag = 0x01;
constexpr std::uint16_t inexact_flag = 0x20;
constexpr std::uint64_t one_bits = 0x3ff0000000000000ull;
constexpr std::uint64_t infinity_bits = 0x7ff0000000000000ull;
constexpr std::uint64_t quiet_bit = 0x0008000000000000ull;
constexpr std::uint64_t sign_bit = 0x8000000000000000ull;

enum class AcosStatus { normal = 0, domain = 1, quiet_nan = 7, inexact = 8 };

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

void set_x87_control(std::uint16_t control) {
    unsigned cw = 0;
    if (control & 0x0001u) cw |= _EM_INVALID;
    if (control & 0x0002u) cw |= _EM_DENORMAL;
    if (control & 0x0004u) cw |= _EM_ZERODIVIDE;
    if (control & 0x0008u) cw |= _EM_OVERFLOW;
    if (control & 0x0010u) cw |= _EM_UNDERFLOW;
    if (control & 0x0020u) cw |= _EM_INEXACT;
    switch (control & 0x0300u) {
    case 0x0000u: cw |= _PC_24; break;
    case 0x0200u: cw |= _PC_53; break;
    default: cw |= _PC_64; break;
    }
    switch (control & 0x0c00u) {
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

long double x87_pi() {
    return 3.141592653589793238462643383279502884L;
}

// Get the binary64 classification bits without loading the rounded copy.
std::uint64_t binary64_home(long double value) {
    const double rounded = static_cast<double>(value);
    std::uint64_t bits;
    std::memcpy(&bits, &rounded, sizeof(bits));
    return bits;
}

long double load_binary64(std::uint64_t bits) {
    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return static_cast<long double>(value);
}

std::uint64_t pop_binary64_home(long double value) {
    return binary64_home(value);
}

// 10032F32: raise the masked status without changing the saved result.
void mark_invalid() {
    volatile double zero = 0.0;
    volatile double ignored = zero / zero;
    (void)ignored;
}

void mark_inexact() {
    volatile double ignored = static_cast<double>(x87_pi());
    (void)ignored;
}

struct ExceptionValue {
    std::uint64_t binary64;
    std::uint64_t unused_value;
    std::uint32_t valid_and_format;
    std::uint32_t padding;
};

// Win32 floating-point exception record used at 10032C12.
struct ExceptionRecord {
    std::uint32_t control;
    std::uint32_t cause;
    std::uint32_t enable;
    std::uint32_t status;
    ExceptionValue operand1;
    ExceptionValue operand2;
    ExceptionValue result;
};

NR_ASSERT_LAYOUT_32((sizeof(ExceptionValue) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(ExceptionRecord) == 0x58), "");
NR_ASSERT_LAYOUT_32((offsetof(ExceptionRecord, operand1) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(ExceptionRecord, operand2) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(ExceptionRecord, result) == 0x40), "");
static_assert(_FpCodeAcos == 0x0d && _FpFormatFp64 == 1);
static_assert(_FpPrecisionFull == 0 && _FpPrecision53 == 1 && _FpPrecision24 == 2);

unsigned exception_record_flags(unsigned x87_flags) {
    return ((x87_flags & 0x01) << 4) | ((x87_flags & 0x04) << 1) |
           ((x87_flags & 0x08) >> 1) | ((x87_flags & 0x10) >> 3) |
           ((x87_flags & 0x20) >> 5);
}

unsigned x87_exception_mask(unsigned record_flags) {
    return ((record_flags & 0x10) >> 4) | ((record_flags & 0x08) >> 1) |
           ((record_flags & 0x04) << 1) | ((record_flags & 0x02) << 3) |
           ((record_flags & 0x01) << 5);
}

// 100329FD: only invalid-operation can reach RaiseException from this acos.
std::uint16_t raise_domain(std::uint16_t control, std::uint64_t argument, std::uint64_t& result) {
    const auto status = x87_status();
    unsigned precision = _FpPrecisionFull;
    if ((control & precision_mask) == 0x0200)
        precision = _FpPrecision53;
    else if ((control & precision_mask) == 0)
        precision = _FpPrecision24;

    constexpr unsigned binary64_valid = 1 | (_FpFormatFp64 << 1);
    ExceptionRecord record{};
    record.control = (control >> 10 & 3) | (precision << 2) | (_FpCodeAcos << 5);
    record.cause = exception_record_flags(invalid_flag);
    record.enable = exception_record_flags(~control);
    record.status = exception_record_flags(status);
    record.operand1 = {argument, 0, binary64_valid, 0};
    record.result = {result, 0, binary64_valid, 0};
    _clearfp();
    const ULONG_PTR parameter = reinterpret_cast<ULONG_PTR>(&record);
    RaiseException(EXCEPTION_FLT_INVALID_OPERATION, 0, 1, &parameter);

    control &= ~x87_exception_mask(record.enable);
    control = (control & ~rounding_mask) | ((record.control & 3) << 10);
    precision = (record.control >> 2) & 7;
    if (precision <= _FpPrecision24) {
        const auto bits = precision == _FpPrecisionFull ? 0x300u :
                          precision == _FpPrecision53 ? 0x200u : 0u;
        // This path clears rounding bits again, not the precision bits.
        control = (control & ~rounding_mask) | bits;
    }
    // The native handler reloads and stores its result as binary64 before FLDCW.
    result = pop_binary64_home(load_binary64(record.result.binary64));
    return control;
}

// 1002AD07, 10030AA0, 10032CB0 and 10032EC7: unary acos cases only.
long double report_acos(AcosStatus status, std::uint16_t saved_control,
                        std::uint64_t argument, long double value) {
    auto result = pop_binary64_home(value);
    auto report_control = saved_control;
    if (status == AcosStatus::domain) {
        if ((saved_control & invalid_flag) != 0)
            mark_invalid();
        else
            report_control = raise_domain(saved_control, argument, result);
    } else if (status == AcosStatus::inexact) {
        mark_inexact();
    }

    set_x87_control(report_control);
    // 10032EEF returns zero. Neither of the legacy math-error branches handles acos.
    if (status == AcosStatus::domain || status == AcosStatus::quiet_nan)
        *rendserv_crt_errno_10032ffb() = 0x21;
    const auto rounded = load_binary64(result);
    if (saved_control != default_control)
        set_x87_control(saved_control);
    return rounded;
}

// 1002948D: classify the home, but use the original ST(0) value for the math.
long double acos_body(std::uint64_t argument, long double input) {
    const auto magnitude = argument & ~sign_bit;
    const auto control = x87_control();
    auto status = AcosStatus::normal;
    long double value;
    if (magnitude > infinity_bits) {
        if ((magnitude & quiet_bit) != 0) {
            value = input;
            status = AcosStatus::quiet_nan;
        } else {
            value = input + 1.0L;  // 1002AD89
            status = AcosStatus::domain;
        }
    } else {
        if (magnitude < infinity_bits && control != default_control)
            set_x87_control((control & precision_mask) | 0x007f);
        if (magnitude < one_bits) {
            const auto sum = 1.0L + input;
            const auto difference = 1.0L - input;
            value = nr2003::core::binding_atan(__builtin_elementwise_sqrt(difference * sum), input);
        } else if (magnitude == one_bits) {
            value = (argument & sign_bit) != 0 ? x87_pi() : 0.0L;
        } else {
            value = -__builtin_nanl("");  // x87 indefinite at 1003EDF0
            status = AcosStatus::domain;
        }
    }

    if (rendserv_crt_x87_fast_mode_10042de4 == 0) {
        if (status != AcosStatus::normal)
            return report_acos(status, control, argument, value);
        if (control != default_control && (control & inexact_flag) != 0 &&
            (x87_status() & inexact_flag) != 0)
            return report_acos(AcosStatus::inexact, control, argument, value);
    }
    if (control != default_control)
        set_x87_control(control);
    return value;
}
}

// 10029470: C++ extended argument and return, not the private x87 stack ABI.
extern "C" long double __cdecl rendserv_crt_acos_10029470(long double input) {
    const auto argument = binary64_home(input);
    return acos_body(argument, input);
}
#endif
