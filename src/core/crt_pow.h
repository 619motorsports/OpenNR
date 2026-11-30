#pragma once

#include "crt_curve_math.h"

namespace nr2003::core {

extern double crt_pow_half_0075cc10;
extern char crt_pow_name_0075cc18[4];
extern std::uint8_t crt_pow_pole_0075d750[10];
extern double crt_pow_negative_zero_0075d580;
extern const std::uint32_t crt_pow_maximum_006fff94[2];
extern const std::uint32_t crt_pow_minimum_006fff9c[2];
extern const double crt_pow_downshift_006fffa4;
extern const double crt_pow_upshift_006fffac;
extern const std::uint32_t crt_pow_overflow_006fffb4[2];
extern const double crt_pow_underflow_006fffbc;
extern const double crt_pow_two_006fffc8;

// These private entries share incoming registers, x87 state, and the caller's
// frame.
void __cdecl crt_x87_pow_kernel_006c5c62();
void __cdecl crt_x87_pow_parity_006c5e35();
void __cdecl crt_x87_binary_error_frame_006cfe20();
void __cdecl crt_x87_exp2_006cfe80();
void __cdecl crt_x87_fload_006cfec5();
void __cdecl crt_x87_result_exit_006cff69();
std::int32_t __cdecl crt_pow_special_006d000c(double, double, double *);
std::int32_t __cdecl crt_pow_parity_006d013c(double);
std::int32_t __cdecl crt_fpclass_006c7a00(double);
void check_crt_pow();

} // namespace nr2003::core

namespace nr2003::server {

extern double crt_pow_half_0075bc80;
extern char crt_pow_name_0075bc88[4];
extern std::uint8_t crt_pow_pole_0075c7c0[10];
extern double crt_pow_negative_zero_0075c5f0;
extern const std::uint32_t crt_pow_maximum_006fef94[2];
extern const std::uint32_t crt_pow_minimum_006fef9c[2];
extern const double crt_pow_downshift_006fefa4;
extern const double crt_pow_upshift_006fefac;
extern const std::uint32_t crt_pow_overflow_006fefb4[2];
extern const double crt_pow_underflow_006fefbc;
extern const double crt_pow_two_006fefc8;

// Private x87 parity consumes ST0 and returns the classification in CL.
void __cdecl crt_x87_pow_parity_006c5945();

// Private x87 entries: exp2 uses ST0; fload takes its source pointer in EDX.
void __cdecl crt_x87_exp2_006cf990();
void __cdecl crt_x87_fload_006cf9d5();
void __cdecl crt_x87_binary_error_frame_006cf930();
void __cdecl crt_x87_result_exit_006cfa79();
// ST1 holds the base. ST0 holds the exponent and receives the result.
void __cdecl crt_x87_pow_006c5750();
void __cdecl crt_x87_pow_kernel_006c5772();

std::int32_t __cdecl crt_pow_special_006cfb1c(double, double, double *);

std::int32_t __cdecl crt_fpclass_006c7510(double);
std::int32_t __cdecl crt_pow_parity_006cfc4c(double);

} // namespace nr2003::server
