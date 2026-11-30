#pragma once

#include "crt_x87_error.h"

namespace nr2003::core {

extern std::uint32_t crt_modf_control_0075cc30;
extern std::uint32_t crt_ceil_control_0075cbb4[];
extern double crt_modf_nan_0075d568;
struct CrtMathName { std::int32_t operation; const char* name; };
extern CrtMathName crt_math_names_0075d488[27];

double __cdecl crt_modf_006c6a24(double, double*);
double __cdecl crt_ceil_006c510e(double);
double __cdecl crt_round_x87_006cd58b(double);
std::int32_t __cdecl crt_special_type_006cd62a(double);
double __cdecl crt_copy_sign_006c75e6(double, double);
double __cdecl crt_quiet_nan_error_006ccdce(std::int32_t, double, std::uint32_t);
double __cdecl crt_unary_math_error_006cce82(std::uint32_t, std::int32_t, double, double, std::uint32_t);
double __cdecl crt_matherr_record_006cd489(std::int32_t, std::int32_t, double, double, double, std::uint32_t);
const char* __cdecl crt_math_name_006cd539(std::int32_t);
std::int32_t __cdecl crt_math_error_type_006cd55e(std::uint8_t);
std::int64_t __cdecl crt_ftol_double(double);
// The original intrinsic consumes ST0/ST1, not stack arguments.
void __cdecl crt_x87_pow_006c5c40();
double __cdecl crt_pow_double(double, double);
void check_crt_curve_math();

}

namespace nr2003::server {

double __cdecl crt_round_x87_006cd09b(double);
std::int32_t __cdecl crt_special_type_006cd13a(double);

}
