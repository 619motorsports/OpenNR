#pragma once

#include "crt_float_entries.h"
#include "crt_memory.h"
#include "crt_error_text.h"
#include "crt_heap.h"

namespace nr2003::core {

extern const char crt_float_exponent_template_006ffdd8[6];
extern std::int32_t crt_double_format_00760440[6];
extern std::int32_t crt_single_format_00760458[6];
void __cdecl crt_float_digits_006d7000(double, void*, char*);
void __cdecl crt_round_float_digits_006d6f89(char*, std::int32_t, void*);
void __cdecl crt_write_float_exponent_006cbdc8(char*, std::int32_t, std::int32_t, void*, std::int32_t);
void __cdecl crt_write_float_fixed_006cbedf(char*, std::int32_t, void*, std::int32_t);
std::uint32_t __cdecl crt_double_to_extended_006d705c(void*, const double*);
std::uint32_t __cdecl crt_extended_to_double_006d6e5b(const void*, double*);
std::uint32_t __cdecl crt_extended_to_float_006d6e71(const void*, float*);
void __cdecl crt_shift_float_text_006cc06a(char*, std::int32_t);
std::uint32_t __cdecl crt_convert_extended_006d6cef(const void*, void*, const std::int32_t*);
std::uint32_t __cdecl crt_round_mantissa_006d6b94(std::uint32_t*, std::int32_t);
std::uint32_t __cdecl crt_copy_mantissa_006d6c20(std::uint32_t*, const std::uint32_t*);
std::uint32_t __cdecl crt_zero_mantissa_006d6c3b(std::uint32_t*);
std::uint32_t __cdecl crt_mantissa_is_zero_006d6c47(const std::uint32_t*);
std::uint32_t __cdecl crt_shift_mantissa_006d6c62(std::uint32_t*, std::int32_t);
std::uint32_t __cdecl crt_mantissa_tail_zero_006d6af5(const std::uint32_t*, std::int32_t);
std::uint32_t __cdecl crt_increment_mantissa_006d6b3e(std::uint32_t*, std::int32_t);
std::uint32_t __cdecl crt_add_mantissa_word_006d8546(std::uint32_t, std::uint32_t, std::uint32_t*);
std::uint32_t __cdecl crt_format_extended_006d8bf4(std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t, void*);
void check_crt_float_backends();

}
