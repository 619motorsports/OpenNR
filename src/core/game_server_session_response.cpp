#include "../platform/msvc_alias.h"
#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error These functions require the extended x87 compiler rule.
#endif
NR_ASSERT_X87_80();
// Five binary32 coefficients at Main 006F6F50..006F6F64 (exclusive).
extern "C" const float coefficients[5] NR_MSVC_ALIAS(
    "?session_engine_polynomial_006f6f50@core@nr2003@@3QBEB") = {
    0x1.318000p9f,   0x1.b7a9fcp4f,   0x1.8c32cap1f,
    -0x1.a5119cp-6f, 0x1.d7dbf4p-11f,
};
#ifdef _WIN32
extern "C" const unsigned char response_scale[] NR_MSVC_ALIAS(
    "?session_engine_response_scale_006f6f78@core@nr2003@@3QBEB");
extern "C" const unsigned char response_drag[] NR_MSVC_ALIAS(
    "?session_engine_response_drag_006f6f74@core@nr2003@@3QBEB");
extern "C" const unsigned char response_bias[] NR_MSVC_ALIAS(
    "?session_engine_response_bias_006ee350@core@nr2003@@3QBEB");
#else
namespace nr2003::core {
extern const unsigned char session_engine_response_scale_006f6f78[];
extern const unsigned char session_engine_response_drag_006f6f74[];
extern const unsigned char session_engine_response_bias_006ee350[];
}
static const auto& response_scale = nr2003::core::session_engine_response_scale_006f6f78;
static const auto& response_drag  = nr2003::core::session_engine_response_drag_006f6f74;
static const auto& response_bias  = nr2003::core::session_engine_response_bias_006ee350;
#endif
namespace nr2003::core {
long double __cdecl random_normal_005f56e0(unsigned) NR_MSVC_ALIAS(
    "?random_normal_005f56e0@core@nr2003@@YAXI@Z");
// Main 005A3BE0, 29 bytes. The legacy symbol returns its extended value
// directly in ST0.
__declspec(noinline) long double __cdecl
session_engine_polynomial_005a3be0(unsigned) NR_MSVC_ALIAS(
    "?session_engine_polynomial_005a3be0@core@nr2003@@YAXI@Z");
long double __cdecl session_engine_polynomial_005a3be0(unsigned) {
  auto *input = reinterpret_cast<const volatile float *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const volatile float *values = coefficients;
  long double value = values[4];
  for (int index = 3; index >= 0; --index) {
    value = value * input[0];
    value = value + values[index];
  }
  return value;
}
// Main 005A3BA0, 54 bytes. The scaled second input overwrites its original
// public word.
__declspec(noinline) long double __cdecl
session_engine_response_005a3ba0(unsigned, unsigned, unsigned) NR_MSVC_ALIAS(
    "?session_engine_response_005a3ba0@core@nr2003@@YAXIII@Z");
long double __cdecl session_engine_response_005a3ba0(unsigned, unsigned,
                                                     unsigned) {
  auto *home = reinterpret_cast<volatile float *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  auto *words = reinterpret_cast<const volatile unsigned *>(home);
  auto *scale = reinterpret_cast<const volatile float *>(response_scale);
  auto *drag = reinterpret_cast<const volatile float *>(response_drag);
  auto *bias = reinterpret_cast<const volatile float *>(response_bias);
  long double value = home[1];
  value = value * scale[0];
  const unsigned input = words[0];
  home[1] = static_cast<float>(value);
  // The opaque call keeps the raw incoming argument used by the polynomial.
  long double(__cdecl *volatile polynomial)(unsigned) =
      session_engine_polynomial_005a3be0;
  value = polynomial(input);
  value = value * home[2];
  value = value * drag[0];
  value = static_cast<long double>(home[1]) - value;
  long double divisor = home[0];
  divisor = divisor + bias[0];
  return value / divisor;
}

// Main 005A4670, 22 bytes. Read scale and mean only after the normal sample.
__declspec(noinline) long double __cdecl session_normal_value_005a4670(
    unsigned, unsigned,
    unsigned) NR_MSVC_ALIAS("?session_normal_value_005a4670@core@nr2003@@YAXIII@Z");
long double __cdecl session_normal_value_005a4670(unsigned, unsigned,
                                                  unsigned) {
  auto *words = reinterpret_cast<const volatile unsigned *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const unsigned index = words[2];
  long double value = random_normal_005f56e0(index);
  auto *values = reinterpret_cast<const volatile float *>(words);
  value = value * values[1];
  return value + values[0];
}
} // namespace nr2003::core
