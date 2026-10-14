#pragma once

#include "crt_process_startup.h"

namespace nr2003::core {

using CrtFloatEntry = void (__cdecl*)();
void __cdecl crt_float_unavailable_006d7112();
extern CrtFloatEntry crt_float_entries_0075d468[6];
extern std::uint32_t crt_fdiv_flag_00f9f1d0;
extern const double crt_fdiv_divisor_006ffda8;
extern const double crt_fdiv_dividend_006ffda0;
extern const double crt_fdiv_limit_006ffa70;
extern const char crt_kernel32_name_006ffdcc[9];
extern const char crt_processor_feature_name_006ffdb0[26];

// Address-only float entries remain unresolved; these declarations are not caller interfaces.
void __cdecl crt_float_convert_006cc019();
void __cdecl crt_float_output_006cbcc3();
void __cdecl crt_float_assign_006cbd29();
void __cdecl crt_float_decimal_006cbc69();
void __cdecl crt_float_adjust_006cbd11();
void __cdecl crt_initialize_math_006c4e62();
void __cdecl crt_install_float_entries_006c4e7a();
std::uint32_t __cdecl crt_processor_fdiv_flag_006cbc40();
std::uint32_t __cdecl crt_fdiv_probe_006cbc02();
void __cdecl crt_initialize_precision_006cbbf0();
std::uint32_t __cdecl crt_control_fp_006d6964(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl crt_control_x87_006d692f(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl crt_decode_x87_control_006d69a5(std::uint32_t);
std::uint32_t __cdecl crt_encode_x87_control_006d6a37(std::uint32_t);
void check_crt_math_control();

}

