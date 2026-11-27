#pragma once

#include "crt_math_startup.h"
#include "crt_locale.h"
#include "crt_x87_error.h"

namespace nr2003::core {

extern char crt_decimal_point_0075d460;
double __cdecl crt_copysign_006c75e6(double number, double sign);
void __cdecl crt_float_convert_006cc019(const double*, char*, std::int32_t, std::int32_t, std::int32_t);
void __cdecl crt_float_output_006cbcc3(char*);
void __cdecl crt_float_assign_006cbd29(std::int32_t, void*, const char*);
void __cdecl crt_float_decimal_006cbc69(char*);
std::int32_t __cdecl crt_float_adjust_006cbd11(const double*);
char* __cdecl crt_float_exponential_006cbd67(const double*, char*, std::int32_t, std::int32_t);
char* __cdecl crt_float_fixed_006cbe8a(const double*, char*, std::int32_t);
void __cdecl crt_float_general_006cbf86(const double*, char*, std::int32_t, std::int32_t);
void __cdecl crt_scan_double_006d6f01(double*, const char*);
void __cdecl crt_scan_float_006d6f5c(float*, const char*);
void* __cdecl crt_float_digits_006d7000(double, void*, char*);
void __cdecl crt_round_float_digits_006d6f89(char*, std::int32_t, void*);
void __cdecl crt_write_float_exponent_006cbdc8(char*, std::int32_t, std::int32_t, void*, std::int32_t);
void __cdecl crt_write_float_fixed_006cbedf(char*, std::int32_t, void*, std::int32_t);
std::uint32_t __cdecl crt_scan_extended_006d86e7(void*, const char**, const char*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
std::uint32_t __cdecl crt_extended_to_double_006d6e5b(const void*, double*);
std::uint32_t __cdecl crt_extended_to_float_006d6e71(const void*, float*);
void check_crt_float_entries();

}

