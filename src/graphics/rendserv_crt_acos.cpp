#include "../core/x87_trig.h"

#include <cstddef>
#include <cstdint>
#include <fpieee.h>
#include <windows.h>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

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
    std::uint16_t control;
    __asm__ volatile("fstcw %0" : "=m"(control));
    return control;
}

void set_x87_control(std::uint16_t control) {
    __asm__ volatile("fldcw %0" : : "m"(control) : "memory");
}

std::uint16_t x87_status() {
    std::uint16_t status;
    __asm__ volatile("fstsw %%ax" : "=a"(status));
    return status;
}

long double x87_pi() {
    long double value;
    __asm__ volatile("fldpi" : "=t"(value));
    return value;
}

// Get the binary64 classification bits without loading the rounded copy.
std::uint64_t binary64_home(long double value) {
    std::uint64_t bits;
    __asm__ volatile("fstl %0" : "=m"(bits) : "t"(value));
    return bits;
}

long double load_binary64(std::uint64_t bits) {
    long double value;
    __asm__ volatile("fldl %1" : "=t"(value) : "m"(bits));
    return value;
}

std::uint64_t pop_binary64_home(long double value) {
    std::uint64_t bits;
    __asm__ volatile("fstpl %0" : "=m"(bits) : "t"(value) : "st");
    return bits;
}

// 10032F32: raise the masked status without changing the saved result.
void mark_invalid() {
    constexpr long double outside_int32_1004174c = 0x1p1041L;
    std::int32_t ignored;
    __asm__ volatile("fistpl %0; fwait" : "=m"(ignored) : "t"(outside_int32_1004174c) : "st");
}

void mark_inexact() {
    double ignored;
    __asm__ volatile("fstpl %0; fwait" : "=m"(ignored) : "t"(x87_pi()) : "st");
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

static_assert(sizeof(ExceptionValue) == 0x18);
static_assert(sizeof(ExceptionRecord) == 0x58);
static_assert(offsetof(ExceptionRecord, operand1) == 0x10);
static_assert(offsetof(ExceptionRecord, operand2) == 0x28);
static_assert(offsetof(ExceptionRecord, result) == 0x40);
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
    __asm__ volatile("fnclex" : : : "memory");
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
