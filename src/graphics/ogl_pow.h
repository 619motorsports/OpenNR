#pragma once
#include "ogl_gamma_control.h"
#include "ogl_float_conversion.h"
#include "ogl_fp_startup.h"

namespace nr::graphics {
// Genuine module state view; no enclosing storage extent is inferred.
extern std::uint8_t ogl_pow_fast_mode_1017a978[];
// Genuine unresolved renderer CRT error dispatcher; no Main or host substitution.
void __cdecl ogl_pow_error_dispatch_10061b80(std::uint32_t, void*, std::uint16_t*);
extern char ogl_pow_name_100724c8[4];
extern std::uint8_t ogl_pow_pole_10072810[10];
extern std::uint8_t ogl_pow_nan_10072870[10];
extern std::uint32_t ogl_pow_half_100724c0[2];
extern const std::uint32_t ogl_pow_upshift_100674cc[2];
extern const std::uint32_t ogl_pow_minimum_100674bc[2];
extern const std::uint32_t ogl_pow_underflow_100674dc[2];
extern const std::uint32_t ogl_pow_downshift_100674c4[2];
extern const std::uint32_t ogl_pow_maximum_100674b4[2];
extern const std::uint32_t ogl_pow_overflow_100674d4[2];
extern std::uint32_t ogl_pow_special_nan_10072c98[2];
extern std::uint32_t ogl_pow_infinity_10072c90[2];
extern std::uint32_t ogl_pow_negative_zero_10072cb0[2];
extern const std::uint32_t ogl_pow_two_100674e8[2];
void __cdecl ogl_x87_power_kernel_10059662();
void __cdecl ogl_pow_x87_parity_10059835();
void __cdecl ogl_pow_binary_error_frame_1005b3d0();
void __cdecl ogl_pow_unary_error_frame_1005b3e7();
void __cdecl ogl_pow_exp2_1005b430();
void __cdecl ogl_pow_set_precision_1005b445();
void __cdecl ogl_pow_load_1005b475();
void __cdecl ogl_pow_control_exit_1005b4ce();
void __cdecl ogl_pow_result_exit_1005b519();
std::int32_t __cdecl ogl_pow_special_1005b5bc(double, double, double*);
std::int32_t __cdecl ogl_pow_special_parity_1005b6ec(double);
double __cdecl ogl_pow_round_1005da78(double);
std::uint32_t __cdecl ogl_pow_special_type_1005dab3(double);
std::uint32_t __cdecl ogl_pow_classify_10061c50(double);
}
