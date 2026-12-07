#include "../platform/msvc_alias.h"
#include "../core/x87_trig.h"

#if defined(NR2003_SERVER_CRT_POWER)
#include "../core/crt_curve_math.h"
#endif

#include <cfloat>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

#if defined(NR2003_SERVER_CRT_POWER)
namespace nr2003::server {

std::int32_t *__cdecl crt_errno_006d0096();
volatile std::int32_t crt_fast_math_00f9e23c;
std::uint8_t crt_x87_nan_0075c610[10] = {0, 0, 0, 0, 0, 0, 0, 0xc0, 0xff, 0xff};
extern volatile std::uint32_t crt_fdiv_flag_00f9e240;
volatile std::int32_t crt_matherr_selector_0075f4e0 = 0x2694;
volatile std::uint32_t crt_floor_control_0075bc20 = 0x173f;
volatile std::uint32_t crt_ceil_control_0075bc24 = 0x1b3f;

// Server 006C49C2 exchanges its private mode word.
std::int32_t __cdecl set_crt_fast_math_006c49c2(std::int32_t value) {
  const auto previous = crt_fast_math_00f9e23c;
  crt_fast_math_00f9e23c = value;
  return previous;
}

#else
namespace nr::graphics {

void *__cdecl dxg_crt_get_thread_data_1008c7ef();

// 100C7D08: zero-filled in the DLL; the native fast exits read this cell.
volatile std::int32_t dxg_crt_fast_math_100c7d08;
#endif

namespace {

__forceinline bool fast_math() {
#if defined(NR2003_SERVER_CRT_POWER)
  return crt_fast_math_00f9e23c != 0;
#else
  return dxg_crt_fast_math_100c7d08 != 0;
#endif
}

__forceinline void set_math_errno(std::int32_t value) {
#if defined(NR2003_SERVER_CRT_POWER)
  *crt_errno_006d0096() = value;
#else
  auto *thread =
      static_cast<unsigned char *>(dxg_crt_get_thread_data_1008c7ef());
  *reinterpret_cast<volatile std::int32_t *>(thread + 8) = value;
#endif
}

using Home = std::uint64_t;
constexpr Home sign = 0x8000000000000000ull;
constexpr Home fraction = 0x000fffffffffffffull;
constexpr Home infinity = 0x7ff0000000000000ull;
constexpr Home quiet_bit = 0x0008000000000000ull;
constexpr Home indefinite = 0xfff8000000000000ull;
constexpr Home maximum = 0x7fefffffffffffffull;
constexpr Home minimum = 0x0010000000000000ull;
constexpr Home one = 0x3ff0000000000000ull;
constexpr Home half = 0x3fe0000000000000ull;
constexpr std::uint16_t default_power_control = 0x027f;
constexpr std::uint16_t inexact_mask = 0x20;
constexpr unsigned less = 0x0100, equal = 0x4000;

struct ArgumentHomes {
  Home base;
  Home exponent;
};

struct Extended {
  std::uint64_t significand;
  std::uint16_t sign_exponent;
};
NR_ASSERT_LAYOUT_32((offsetof(Extended, sign_exponent) == 8), "");

long double load_extended(const Extended &bits) {
  long double value = 0.0L;
  std::memcpy(&value, &bits, 10);
  return value;
}

long double load_double(const Home &bits) {
  double value;
  std::memcpy(&value, &bits, sizeof(value));
  return static_cast<long double>(value);
}

// 10089035: the nonfinite construction preserves signaling/payload bits.
long double load_base(Home bits) {
  if ((bits & infinity) != infinity)
    return load_double(bits);
  return load_extended(
      {bits << 11, static_cast<std::uint16_t>((bits >> 48) | 0x7fff)});
}

Home double_home(long double value) {
  const double rounded = static_cast<double>(value);
  Home bits;
  std::memcpy(&bits, &rounded, sizeof(bits));
  return bits;
}

std::uint16_t read_control() {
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

void set_control(std::uint16_t control) {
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

long double restore_control(std::uint16_t control, long double result) {
  if (control != default_power_control)
    set_control(control);
  return result;
}

unsigned status_word() {
  const unsigned sw = _status87();
  unsigned word = 0;
  if (sw & _SW_INVALID) word |= 0x0001u;
  if (sw & _SW_DENORMAL) word |= 0x0002u;
  if (sw & _SW_ZERODIVIDE) word |= 0x0004u;
  if (sw & _SW_OVERFLOW) word |= 0x0008u;
  if (sw & _SW_UNDERFLOW) word |= 0x0010u;
  if (sw & _SW_INEXACT) word |= 0x0020u;
  return word;
}

unsigned compare(long double value, const Home &rhs) {
  const long double bound = load_double(rhs);
  if (value > bound) return 0x0000u;
  if (value < bound) return 0x0100u;
  if (value == bound) return 0x4000u;
  return 0x4500u;
}

// 10085F05. Like the native SAHF/JNE, test C3 rather than ordered equality.
bool already_rounded(long double value) {
  return std::isnan(static_cast<double>(value)) ||
         static_cast<long double>(std::nearbyint(static_cast<double>(value))) == value;
}

enum class Parity { fractional, odd, even };

Parity parity(long double value) {
  if (!already_rounded(value))
    return Parity::fractional;
  value *= load_double(half);
  return already_rounded(value) ? Parity::even : Parity::odd;
}

long double scale(long double value, const Home &adjustment) {
  return static_cast<long double>(
      std::ldexp(static_cast<double>(value), static_cast<int>(load_double(adjustment))));
}

long double multiply(long double value, const Home &factor) {
  return value * load_double(factor);
}

long double add_for_nan(long double base, long double exponent) {
  return base + exponent;
}

long double positive_power(long double base, long double exponent) {
  return nr2003::core::binding_exp2(
      exponent * static_cast<long double>(std::log2(static_cast<double>(base))));
}

// 1008917C / 100892AC run in the initialized environment from FNSAVE.
[[gnu::noinline]] bool infinity_case(Home base, Home exponent, Home &result) {
  const auto magnitude = base & ~sign;
  if ((exponent & ~sign) == infinity) {
    const bool domain_error = magnitude == one;
    result =
        domain_error
            ? indefinite
            : ((magnitude > one) != ((exponent & sign) != 0) ? infinity : 0);
    return domain_error;
  }
  // A binary80 exponent may stop rounding to infinity after the control change.
  // This helper leaves the native result home unwritten if neither operand is
  // infinite.
  if (magnitude != infinity)
    return false;
  if ((exponent & ~sign) == 0) {
    result = one;
  } else {
    const bool odd = base == (sign | infinity) && (exponent & infinity) != 0 &&
                     parity(load_double(exponent)) == Parity::odd;
    result = ((exponent & sign) != 0 ? 0 : infinity) | (odd ? sign : 0);
  }
  return false;
}

long double save_around_infinity(long double base, long double exponent,
                                 bool &domain_error) {
  const auto base_operand = double_home(base);
  const auto exponent_operand = double_home(exponent);
  Home result = 0;
  const auto saved = read_control();
  set_control(0x037fu);
  domain_error = infinity_case(base_operand, exponent_operand, result);
  set_control(saved);
  return load_double(result);
}

enum class PowerError {
  domain = 1,
  pole = 2,
  overflow = 3,
  underflow = 4,
  quiet_nan = 7,
  inexact = 8
};
enum class MathOperation : unsigned {
  square_root = 5,
  arc_cosine = 0x0d,
  arc_sine = 0x0e,
  cosine = 0x12,
  remainder = 0x16,
  power = 0x1d,
  sine = 0x1e
};

enum : unsigned {
  cause_overflow = 1,
  cause_underflow = 2,
  cause_pole = 4,
  cause_domain = 8,
  cause_inexact = 16
};

// 1008B030 generates sticky flags while the working control word masks them.
void flag_invalid_or_overflow(bool invalid) {
  if (invalid) {
    volatile double zero = 0.0;
    volatile double sink = zero / zero;
    (void)sink;
  } else {
    volatile double huge = 1e308;
    volatile double sink = huge * huge;
    (void)sink;
  }
}

void flag_pole() {
  volatile double one_val = 1.0, zero = 0.0;
  volatile double sink = one_val / zero;
  (void)sink;
}

void flag_tiny_inexact() {
  volatile double tiny = 1e-308;
  volatile double sink = tiny * tiny;
  (void)sink;
}

void flag_inexact() {
  volatile double sink = static_cast<double>(3.141592653589793238462643383279502884L);
  (void)sink;
}

Home rounded_overflow(Home scaled, unsigned control) {
  const bool positive = (compare(load_double(scaled), 0) & (less | equal)) == 0;
  const auto rounding = control & 0x0c00;
  const bool to_infinity =
      rounding == 0 || rounding == (positive ? 0x0800u : 0x0400u);
  return (to_infinity ? infinity : maximum) | (positive ? 0 : sign);
}

// 1008ACBB..1008AD73. Reassemble the scaled return value without rounding its
// integer shift.
void masked_underflow(Home &value) {
  const auto magnitude = value & ~sign;
  if (magnitude != 0) {
    auto significand = (value & fraction) | (Home{1} << 52);
    const int exponent = static_cast<int>(magnitude >> 52) - 1022 - 1536;
    if (exponent < -1074) {
      value = 0;
    } else {
      if (exponent < -1021)
        significand >>= -1021 - exponent;
      value = (value & sign) | significand;
      // Native sign application and store also load a possible binary64
      // subnormal.
      value = double_home(load_double(value));
    }
  }
  flag_tiny_inexact();
}

// 1008A8CE. Win32 _FPIEEE_RECORD layout with FP64 operands.
struct ExceptionOperand {
  Home value;
  std::uint32_t reserved[2];
  std::uint32_t valid_format;
  std::uint32_t padding;
};
struct MathExceptionRecord {
  std::uint32_t operation;
  std::uint32_t cause;
  std::uint32_t enabled;
  std::uint32_t status;
  ExceptionOperand base;
  ExceptionOperand exponent;
  ExceptionOperand result;
};
NR_ASSERT_LAYOUT_32((sizeof(MathExceptionRecord) == 0x58), "");
NR_ASSERT_LAYOUT_32((offsetof(MathExceptionRecord, exponent) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(MathExceptionRecord, result) == 0x40), "");

constexpr unsigned ieee_flags(unsigned x87) {
  return ((x87 & 0x01) << 4) | ((x87 & 0x04) << 1) | ((x87 & 0x08) >> 1) |
         ((x87 & 0x10) >> 3) | ((x87 & 0x20) >> 5);
}

unsigned raise_math_exception(MathOperation operation, unsigned control,
                              unsigned cause, const ArgumentHomes &arguments,
                              Home &result) {
  DWORD exception = EXCEPTION_FLT_INEXACT_RESULT;
  if ((cause & cause_underflow) != 0)
    exception = EXCEPTION_FLT_UNDERFLOW;
  if ((cause & cause_overflow) != 0)
    exception = EXCEPTION_FLT_OVERFLOW;
  if ((cause & cause_pole) != 0)
    exception = EXCEPTION_FLT_DIVIDE_BY_ZERO;
  if ((cause & cause_domain) != 0)
    exception = EXCEPTION_FLT_INVALID_OPERATION;

  const auto precision = control & 0x0300;
  MathExceptionRecord record{};
  record.operation = (static_cast<unsigned>(operation) << 5) |
                     ((control >> 10) & 3) |
                     (precision == 0        ? 8u
                      : precision == 0x0200 ? 4u
                                            : 0u);
  record.cause = ((cause & 1) << 2) | (cause & 2) | ((cause & 4) << 1) |
                 ((cause & 8) << 1) | ((cause & 16) >> 4);
  record.enabled = ieee_flags(~control);
  record.status = ieee_flags(status_word());
  record.base.value = double_home(load_double(arguments.base));
  if (operation == MathOperation::power ||
      operation == MathOperation::remainder) {
    record.exponent.value = double_home(load_double(arguments.exponent));
    record.exponent.valid_format = 3;
  }
  record.result.value = double_home(load_double(result));
  record.base.valid_format = record.result.valid_format = 3;
  _clearfp();
  const ULONG_PTR address = reinterpret_cast<ULONG_PTR>(&record);
  RaiseException(exception, 0, 1, &address);

  // The dispatcher uses the handler's updated control until the binary frame
  // returns.
  const auto enabled = record.enabled;
  control &= ~(((enabled & 0x10) >> 4) | ((enabled & 0x08) >> 1) |
               ((enabled & 0x04) << 1) | ((enabled & 0x02) << 3) |
               ((enabled & 0x01) << 5));
  control = (control & ~0x0c00u) | ((record.operation & 3) << 10);
  switch ((record.operation >> 2) & 7) {
  case 0:
    control = (control & ~0x0c00u) | 0x0300;
    break;
  case 1:
    control = (control & ~0x0c00u) | 0x0200;
    break;
  case 2:
    control &= ~0x0c00u;
    break;
  }
  result = double_home(load_double(record.result.value));
  return control;
}

// 10088F90 / 100914BE. Use the original homes even when the live exponent
// differs.
long double finish_error(PowerError error, const ArgumentHomes &arguments,
                         std::uint16_t original, long double value,
                         MathOperation operation = MathOperation::power) {
  auto result = double_home(value);
  unsigned control = original;
  unsigned causes = 0;
  switch (error) {
  case PowerError::domain:
    causes = cause_domain;
    break;
  case PowerError::pole:
    causes = cause_pole;
    break;
  case PowerError::overflow:
    causes = cause_overflow | cause_inexact;
    break;
  case PowerError::underflow:
    causes = cause_underflow | cause_inexact;
    break;
  case PowerError::inexact:
    causes = cause_inexact;
    break;
  case PowerError::quiet_nan:
    error = PowerError::domain;
    break;
  }
  auto pending = causes;
  if ((causes & cause_domain) != 0 && (control & 1) != 0) {
    flag_invalid_or_overflow(true);
    pending &= ~cause_domain;
  } else if ((causes & cause_pole) != 0 && (control & 4) != 0) {
    flag_pole();
    pending &= ~cause_pole;
  } else if ((causes & cause_overflow) != 0 && (control & 8) != 0) {
    flag_invalid_or_overflow(false);
    result = rounded_overflow(result, control);
    pending &= ~cause_overflow;
  } else if ((causes & cause_underflow) != 0 && (control & 16) != 0) {
    masked_underflow(result);
    pending &= ~cause_underflow;
  }
  if ((causes & cause_inexact) != 0 && (control & inexact_mask) != 0) {
    flag_inexact();
    pending &= ~cause_inexact;
  }
  if (pending != 0)
    control =
        raise_math_exception(operation, control, causes, arguments, result);
  set_control(static_cast<std::uint16_t>(control));

  // Each CRT uses its own thread errno after the default matherr returns zero.
  if (error == PowerError::domain || error == PowerError::pole ||
      error == PowerError::overflow)
    set_math_errno(error == PowerError::domain ? 33 : 34);
  return restore_control(original, load_double(result));
}

long double exceptional(PowerError error, const ArgumentHomes &arguments,
                        std::uint16_t control, long double value) {
  if (fast_math())
    return restore_control(control, value);
  return finish_error(error, arguments, control, value);
}

// 100890D9. The binary64 probe classifies the result without replacing a normal
// ST0.
long double finish_numeric(const ArgumentHomes &arguments,
                           std::uint16_t control, long double value) {
  if (fast_math())
    return restore_control(control, value);
  const Home probe = double_home(value);
  const auto exponent = probe & infinity;
  if (exponent == 0) {
    constexpr Home upshift = 0x4098000000000000ull;
    value = scale(value, upshift);
    if ((compare(__builtin_fabsl(value), minimum) & less) != 0)
      value = multiply(value, 0);
    return finish_error(PowerError::underflow, arguments, control, value);
  }
  if (exponent == infinity) {
    constexpr Home downshift = 0xc098000000000000ull;
    value = scale(value, downshift);
    if ((compare(__builtin_fabsl(value), maximum) & (less | equal)) == 0)
      value = multiply(value, infinity);
    return finish_error(PowerError::overflow, arguments, control, value);
  }
  if (control != default_power_control && (control & inexact_mask) == 0 &&
      (status_word() & inexact_mask) != 0)
    return finish_error(PowerError::inexact, arguments, control, value);
  return restore_control(control, value);
}

#if defined(NR2003_SERVER_CRT_POWER)
std::uint16_t saved_control() {
  return read_control();
}

template <class Source>
__forceinline void stage_round_operand(const Source &source,
                                       double &destination) {
  std::uint32_t words[2];
  const auto *volatile_words = reinterpret_cast<const volatile std::uint32_t *>(&source);
  words[0] = volatile_words[0];
  words[1] = volatile_words[1];
  std::memcpy(&destination, words, sizeof(destination));
}

void finish_round_error(const double &input, double &result,
                        std::uint32_t control, bool domain) {
  const bool use_matherr = crt_matherr_selector_0075f4e0 == 0;
  if (domain && use_matherr) {
    // Server's default matherr returns zero for both floor and ceil.
    (void)input;
    (void)result;
    nr2003::core::crt_x87_control_006cd762(control, 0xffff);
    set_math_errno(33);
    return;
  }
  if (domain)
    set_math_errno(33);
  nr2003::core::crt_x87_control_006cd762(control, 0xffff);
}

void dispatch_round_error(unsigned operation, unsigned cause,
                          const double &input, double &result,
                          std::uint32_t control) {
  const bool domain = cause == cause_domain;
  if ((control & (domain ? 1u : inexact_mask)) != 0) {
    if (domain)
      flag_invalid_or_overflow(true);
    else
      flag_inexact();
  } else {
    alignas(4) std::uint8_t record[0x58]{};
    // Server 006CC992 clears only the second operand's valid bit.
    std::uint32_t flags = 0;
    std::memcpy(&flags, record + 0x38, sizeof(flags));
    flags &= ~1u;
    std::memcpy(record + 0x38, &flags, sizeof(flags));
    nr2003::core::crt_x87_raise_record_006ccfbf(record, &control, cause,
                                                operation, &input, &result);
  }
  finish_round_error(input, result, control, domain);
}

Extended remainder_bits(const long double &value) {
  Extended bits;
  __builtin_memcpy(&bits, &value, 10);
  return bits;
}

long double remainder_step(long double value, long double divisor,
                           std::uint16_t &status) {
  status = 0;
  return static_cast<long double>(
      std::fmod(static_cast<double>(value), static_cast<double>(divisor)));
}

// 006CDF36: protect the affected Pentium divisor buckets.
long double pentium_remainder(long double value, long double divisor,
                              std::uint16_t &status) {
  auto divisor_bits = remainder_bits(divisor);
  const auto leading = divisor_bits.significand >> 48;
  const auto bucket = (leading >> 11) & 15;
  const auto divisor_exponent = divisor_bits.sign_exponent & 0x7fff;
  const auto divisor_sign = divisor_bits.sign_exponent & 0x8000;
  if ((leading & 0x700u) != 0x700u || !(0x2492u & (1u << bucket)) ||
      (remainder_bits(value).significand >> 63) == 0 ||
      (leading & 0x8000u) == 0)
    return remainder_step(value, divisor, status);

  for (;;) {
    const auto word = remainder_bits(value).sign_exponent;
    const auto exponent = word & 0x7fff;
    const int distance = exponent - divisor_exponent;
    if (distance < 10)
      return remainder_step(value, divisor, status);
    if (distance <= 63) {
      divisor_bits.sign_exponent = static_cast<std::uint16_t>(
          divisor_sign | (exponent - ((distance & 7) | 4)));
      value = remainder_step(value, load_extended(divisor_bits), status);
      continue;
    }

    const auto control = saved_control();
    set_control(static_cast<std::uint16_t>(control | 0x033fu));
    divisor_bits.sign_exponent = static_cast<std::uint16_t>(exponent);
    auto modulus = load_extended(divisor_bits);
    auto result = __builtin_fabsl(value);
    for (auto steps = ((distance & 63) | 32) + 1; steps; --steps) {
      if (result >= modulus)
        result -= modulus;
      modulus *= 0.5L;
    }
    status = 0x0400; // The caller continues the partial reduction.
    set_control(control);
    return word & 0x8000u ? -result : result;
  }
}

enum class RemainderCase : std::uint8_t {
  finite,
  zero,
  domain,
  numerator_nan,
  divisor_nan,
  both_nan
};

RemainderCase classify_remainder(long double value, long double divisor) {
  const auto category = [](long double operand) -> unsigned {
    const double d = static_cast<double>(operand);
    if (std::isnan(d)) return 2u;
    if (std::isinf(d)) return 3u;
    if (d == 0.0 || std::fpclassify(d) == FP_SUBNORMAL) return 1u;
    return 0u;
  };
  using Case = RemainderCase;
  // The native descriptor indexes the numerator class first.
  constexpr Case paths[]{
      Case::finite,        Case::domain,   Case::divisor_nan,
      Case::domain,        Case::zero,     Case::domain,
      Case::divisor_nan,   Case::domain,   Case::numerator_nan,
      Case::numerator_nan, Case::both_nan, Case::numerator_nan,
      Case::domain,        Case::domain,   Case::divisor_nan,
      Case::domain,
  };
  const auto divisor_kind = category(divisor);
  return paths[4 * category(value) + divisor_kind];
}

Home probe_double(long double value) {
  return double_home(value);
}

long double binary_remainder(long double value, long double divisor) {
  const auto control = saved_control();
  ArgumentHomes arguments{};
  if (crt_matherr_selector_0075f4e0 == 0) {
    arguments.base = probe_double(value);
    arguments.exponent = probe_double(divisor);
  }
  set_control(0x133f);
  auto error = static_cast<PowerError>(0);
  long double result;
  const auto kind = classify_remainder(value, divisor);
  switch (kind) {
  case RemainderCase::finite: {
    std::uint16_t status;
    result = value;
    do {
      const bool fdiv_bug = crt_fdiv_flag_00f9e240 == 1;
      result = fdiv_bug ? pentium_remainder(result, divisor, status)
                        : remainder_step(result, divisor, status);
    } while (status & 0x0400u);
    break;
  }
  case RemainderCase::zero:
    result = 0.0L;
    break;
  case RemainderCase::domain:
    result = load_extended({0xc000000000000000ull, 0xffff});
    error = PowerError::domain;
    break;
  default: {
    constexpr std::uint64_t quiet = 0x4000000000000000ull;
    const auto numerator_quiet =
        (remainder_bits(value).significand & quiet) != 0;
    const auto divisor_quiet =
        (remainder_bits(divisor).significand & quiet) != 0;
    switch (kind) {
    case RemainderCase::numerator_nan:
      error = numerator_quiet ? PowerError::quiet_nan : PowerError::domain;
      result = add_for_nan(value, divisor);
      break;
    case RemainderCase::divisor_nan:
      error = divisor_quiet ? PowerError::quiet_nan : PowerError::domain;
      result = add_for_nan(divisor, value);
      break;
    default:
      error = numerator_quiet && divisor_quiet ? PowerError::quiet_nan
                                               : PowerError::domain;
      result = divisor_quiet ? add_for_nan(value, divisor)
                             : add_for_nan(divisor, value);
      break;
    }
    break;
  }
  }
  if (!fast_math()) {
    (void)probe_double(result);
    if (static_cast<unsigned>(error) == 0 && !(control & inexact_mask) &&
        (status_word() & inexact_mask))
      error = PowerError::inexact;
    if (static_cast<unsigned>(error) != 0) {
      result = finish_error(error, arguments, control, result,
                            MathOperation::remainder);
    }
  }
  set_control(control);
  return result;
}
#endif

template <MathOperation operation>
long double trig_instruction(long double value, std::uint16_t &status) {
  if constexpr (operation == MathOperation::sine) {
    value = static_cast<long double>(std::sin(static_cast<double>(value)));
  } else {
    value = static_cast<long double>(std::cos(static_cast<double>(value)));
  }
  status = static_cast<std::uint16_t>(status_word());
  return value;
}

long double domain_nan() {
#if defined(NR2003_SERVER_CRT_POWER)
  long double value = 0.0L;
  std::memcpy(&value, crt_x87_nan_0075c610, 10);
  return value;
#else
  return load_extended({0xc000000000000000ull, 0xffff});
#endif
}

long double reduce_trig_argument(long double value) {
  // Server 006FEF8A / DXG 1009FE6A. Reduce into the hardware trig range.
  constexpr Extended divisor{0xc90fdaa22168c235ull, 0x403e};
  return static_cast<long double>(
      std::remainder(static_cast<double>(value), static_cast<double>(load_extended(divisor))));
}

template <MathOperation operation> long double unary_trig(long double value) {
  constexpr unsigned incomplete = 0x0400;
  ArgumentHomes arguments{};
  arguments.base = double_home(value);
  const std::uint16_t control = read_control();
  if ((arguments.base & infinity) == infinity) {
    auto error = PowerError::domain;
    if ((arguments.base & fraction) == 0) {
      value = domain_nan();
    } else if ((arguments.base & quiet_bit) != 0) {
      error = PowerError::quiet_nan;
    } else {
      value += 1.0L;
    }
    if (fast_math())
      return restore_control(control, value);
    return finish_error(error, arguments, control, value, operation);
  }
  if (control != default_power_control)
    set_control(default_power_control);
  std::uint16_t status;
  value = trig_instruction<operation>(value, status);
  if ((status & incomplete) != 0) {
    value = trig_instruction<operation>(reduce_trig_argument(value), status);
  }
  if (!fast_math() && control != default_power_control &&
      (control & inexact_mask) != 0 && (status & inexact_mask) != 0) {
    return finish_error(PowerError::inexact, arguments, control, value,
                        operation);
  }
  return restore_control(control, value);
}

long double square_root(long double value) {
  constexpr auto operation = MathOperation::square_root;
  ArgumentHomes arguments{};
  arguments.base = double_home(value);
  const std::uint16_t control = read_control();
  const Home magnitude = arguments.base & ~sign;
  const bool negative = (arguments.base & sign) != 0;
  if (magnitude > infinity || (magnitude == infinity && negative)) {
    auto error = PowerError::domain;
    if (magnitude == infinity) {
      value = domain_nan();
    } else if ((arguments.base & quiet_bit) != 0) {
      error = PowerError::quiet_nan;
    } else {
      value += 1.0L;
    }
    return fast_math()
               ? restore_control(control, value)
               : finish_error(error, arguments, control, value, operation);
  }
  if (magnitude < infinity) {
    if (control != default_power_control)
      set_control(static_cast<std::uint16_t>((control & 0x0300u) | 0x7fu));
    if (negative && magnitude != 0) {
      value = domain_nan();
      return fast_math() ? restore_control(control, value)
                         : finish_error(PowerError::domain, arguments, control,
                                        value, operation);
    }
    if (!negative)
      value = __builtin_sqrtl(value);
  }
#if !defined(NR2003_SERVER_CRT_POWER)
  else {
    return value;
  }
#endif
  if (!fast_math() && control != default_power_control &&
      (control & inexact_mask) != 0 && (status_word() & inexact_mask) != 0)
    return finish_error(PowerError::inexact, arguments, control, value,
                        operation);
  return restore_control(control, value);
}
#if defined(NR2003_SERVER_CRT_POWER)
// Server floor and ceil differ only in the control cell and math operation.
struct [[gnu::packed, gnu::may_alias]] RoundHome {
  std::uint32_t low, high;
};

template <volatile std::uint32_t &rounding_control, unsigned operation>
__forceinline double round_to_integer(const volatile RoundHome &value) {
  using namespace nr2003::core;
  const auto control = static_cast<std::uint32_t>(
      crt_x87_control_006cd762(rounding_control, 0xffff));
  double normalized;
  stage_round_operand(value, normalized);
  if ((value.high & 0x7ff00000u) == 0x7ff00000u) {
    const int type = crt_special_type_006cd62a(normalized);
    if (type == 1 || type == 2) {
      crt_x87_control_006cd762(control, 0xffff);
      double result;
      stage_round_operand(value, result);
      return result;
    }
    if (type == 3) {
      stage_round_operand(value, normalized);
      finish_round_error(normalized, normalized, control, true);
      return normalized;
    }

    double input_copy;
    stage_round_operand(value, input_copy);
    double result = input_copy + 1.0;
    stage_round_operand(value, normalized);
    dispatch_round_error(operation, cause_domain, normalized, result, control);
    return result;
  }

  const double rounded = crt_round_x87_006cd58b(normalized);
  double input_copy;
  stage_round_operand(value, input_copy);
  if (rounded == input_copy || (control & inexact_mask) != 0) {
    crt_x87_control_006cd762(control, 0xffff);
    return rounded;
  }

  double result;
  stage_round_operand(rounded, result);
  stage_round_operand(value, normalized);
  dispatch_round_error(operation, cause_inexact, normalized, result, control);
  return result;
}
#endif
} // namespace

#if defined(NR2003_SERVER_CRT_POWER)
double __declspec(noinline) __cdecl crt_floor_006c4b4f(double) {
  const auto *home =
      static_cast<const unsigned char *>(__builtin_frame_address(0)) + 8;
  return round_to_integer<crt_floor_control_0075bc20, 11>(
      *reinterpret_cast<const volatile RoundHome *>(home));
}

double __declspec(noinline) __cdecl crt_ceil_006c4c1e(double) {
  const auto *home =
      static_cast<const unsigned char *>(__builtin_frame_address(0)) + 8;
  return round_to_integer<crt_ceil_control_0075bc24, 12>(
      *reinterpret_cast<const volatile RoundHome *>(home));
}

// 006C4D3A enters the binary intrinsic dispatcher with the remainder
// descriptor.
long double __cdecl crt_remainder_006c4d3a(long double value,
                                           long double divisor) {
  return binary_remainder(value, divisor);
}

long double __cdecl finish_asin_error_006d6d19(unsigned error,
                                               std::uint64_t argument,
                                               std::uint16_t control,
                                               long double value) {
  return finish_error(static_cast<PowerError>(error), {argument, 0}, control,
                      value, MathOperation::arc_sine);
}

// Server 006C6850 / 006C6900 / 006C69B0. C++ callers pass the full x87 value.
long double __cdecl crt_sine_006c6850(long double value) {
  return unary_trig<MathOperation::sine>(value);
}

long double __cdecl crt_cosine_006c6900(long double value) {
  return unary_trig<MathOperation::cosine>(value);
}

long double __cdecl crt_square_root_006c69b0(long double value) {
  return square_root(value);
}
#endif

#if !defined(NR2003_SERVER_CRT_POWER)
// 100914BE receives the operation, raw argument homes, and original control
// word.
long double __cdecl finish_dxg_position_math_error(
    unsigned op, unsigned error, std::uint64_t first_bits,
    std::uint64_t second_bits, std::uint16_t original_control,
    long double value) {
  return finish_error(static_cast<PowerError>(error), {first_bits, second_bits},
                      original_control, value, static_cast<MathOperation>(op));
}

long double __cdecl dxg_crt_sine_10086260(long double value) {
  return unary_trig<MathOperation::sine>(value);
}

long double __cdecl dxg_crt_cosine_10086310(long double value) {
  return unary_trig<MathOperation::cosine>(value);
}

// 100863C0. Classify the binary64 copy but take the root of the extended value.
long double __cdecl dxg_crt_square_root_100863c0(long double value) {
  return square_root(value);
}

// 10085F30 classifies a binary64 copy. The kernel uses the original x87 value.
long double __cdecl dxg_acos_10085f30(long double value) {
  constexpr auto operation = MathOperation::arc_cosine;
  ArgumentHomes arguments{};
  arguments.base = double_home(value);
  const std::uint16_t control = read_control();
  const auto magnitude = arguments.base & ~sign;
  if (magnitude < infinity && control != default_power_control)
    set_control(static_cast<std::uint16_t>((control & 0x0300u) | 0x007fu));

  if (magnitude < one) {
    const auto sum = 1.0L + value;
    const auto difference = 1.0L - value;
    const auto root = __builtin_elementwise_sqrt(difference * sum);
    value = nr2003::core::binding_atan(root, value);
  } else if (magnitude == one) {
    if ((arguments.base & sign) != 0)
      value = 3.141592653589793238462643383279502884L;
    else
      value = 0.0L;
  } else {
    auto error = PowerError::domain;
    if (magnitude <= infinity) {
      value = load_extended({0xc000000000000000ull, 0xffff});
    } else if ((arguments.base & quiet_bit) != 0) {
      error = PowerError::quiet_nan;
    } else {
      value += 1.0L;
    }
    if (fast_math())
      return restore_control(control, value);
    return finish_error(error, arguments, control, value, operation);
  }

  if (!fast_math() && control != default_power_control &&
      (control & inexact_mask) != 0 && (status_word() & inexact_mask) != 0)
    return finish_error(PowerError::inexact, arguments, control, value,
                        operation);
  return restore_control(control, value);
}

#endif

// DXG 10085D10 and Server 006C5750. The native entry spills base, but keeps the
// extended exponent.
#if defined(NR2003_SERVER_CRT_POWER)
long double __cdecl crt_power_006c5750(long double base, long double exponent) {
#else
long double __cdecl dxg_crt_power_10085d10(long double base,
                                           long double exponent) {
#endif
  ArgumentHomes arguments{double_home(base), double_home(exponent)};
  const std::uint16_t control = read_control();
  if (control != default_power_control)
    set_control(static_cast<std::uint16_t>((control & 0x0300) | 0x007f));

  const auto exponent_field = arguments.exponent & infinity;
  const auto exponent_fraction = arguments.exponent & fraction;
  base = load_base(arguments.base);
  if (exponent_field == infinity || (arguments.base & infinity) == infinity) {
    if (exponent_field == infinity && (exponent_fraction & quiet_bit) != 0)
      return exceptional(PowerError::domain, arguments, control,
                         add_for_nan(base, exponent));
    if ((arguments.base & infinity) == infinity &&
        (arguments.base & fraction) != 0) {
      const auto kind = (arguments.base & quiet_bit) != 0
                            ? PowerError::quiet_nan
                            : PowerError::domain;
      return exceptional(kind, arguments, control, add_for_nan(base, exponent));
    }
    if (exponent_field == infinity && exponent_fraction != 0)
      return exceptional(PowerError::quiet_nan, arguments, control,
                         add_for_nan(base, exponent));
    bool domain_error;
    const auto result = save_around_infinity(base, exponent, domain_error);
    return domain_error
               ? exceptional(PowerError::domain, arguments, control, result)
               : restore_control(control, result);
  }

  const bool negative = (arguments.base & sign) != 0;
  if ((arguments.base & ~sign) == 0) {
    if (exponent_field == 0)
      return restore_control(control, exponent_fraction == 0 ? 1.0L : 0.0L);
    const bool negate = parity(exponent) == Parity::odd && negative;
    if ((arguments.exponent & sign) != 0) {
      const auto pole =
          load_extended({0x8000000000000000ull, 0x7fff}); // 100B1DD0
      return exceptional(PowerError::pole, arguments, control,
                         negate ? -pole : pole);
    }
    return restore_control(control, negate ? -0.0L : 0.0L);
  }
  auto exponent_parity = Parity::even;
  if (negative) {
    exponent_parity = parity(exponent);
    if (exponent_parity == Parity::fractional) {
      const auto nan =
          load_extended({0xc000000000000000ull, 0xffff}); // 100B1E30
      return exceptional(PowerError::domain, arguments, control, nan);
    }
    base = -base;
  }
  const auto result = positive_power(base, exponent);
  return finish_numeric(arguments, control,
                        exponent_parity == Parity::odd ? -result : result);
}

#if defined(NR2003_SERVER_CRT_POWER)
// The Server applies the direction curve before storing the float gain.
float __cdecl spatial_direction_gain_004f3185(const volatile float *factor,
                                              float alignment) {
  const auto power =
      crt_power_006c5750(alignment, static_cast<long double>(*factor) * 30.0L);
  return static_cast<float>(power * 0x1.fd70a4p-1L + 0x1.47ae14p-8L);
}
#else
// 100882FE. Only the remainder spills to binary64 before comparison.
std::int32_t __cdecl dxg_crt_probe_fdiv_100882fe() {
  const volatile double numerator = 4195835.0;
  const volatile double denominator = 3145727.0;
  const auto quotient = static_cast<long double>(numerator) / denominator;
  const auto product = quotient * denominator;
  const volatile double error =
      static_cast<double>(static_cast<long double>(numerator) - product);
  return error > 1.0;
}
#endif
}
