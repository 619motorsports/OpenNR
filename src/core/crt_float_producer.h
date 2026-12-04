#pragma once

#include "crt_float_backends.h"

namespace nr2003::core {

std::uint32_t __cdecl crt_format_extended_006d8bf4(std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t, void*);
std::uint32_t __cdecl crt_scan_extended_006d86e7(void*, const char**, const char*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void __cdecl crt_scale_extended_006d962a(void*, std::int32_t, std::int32_t);
void __cdecl crt_multiply_extended_006d940a(void*, const void*);
std::uint32_t __cdecl crt_shift_extended_left_006d85c5(std::uint32_t*);
std::uint32_t __cdecl crt_shift_extended_right_006d85f3(std::uint32_t*);
std::uint32_t __cdecl crt_add_extended_words_006d8567(std::uint32_t*, const std::uint32_t*);
void __cdecl crt_digits_to_extended_006d8620(const std::uint8_t*, std::uint32_t, void*);
extern const char crt_quiet_nan_text_00700aa0[7];
extern const char crt_infinity_text_00700aa8[6];
extern const char crt_indefinite_text_00700ab0[6];
extern const char crt_signaling_nan_text_00700ab8[7];
extern const std::uint8_t crt_positive_powers_007604c0[348];
extern const std::uint8_t crt_negative_powers_00760620[348];
extern const std::uintptr_t crt_scan_states_006d8b88[12];
void check_crt_float_producer();

}
