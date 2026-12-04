#pragma once

#include "crt_formatted_output.h"
#include "series_profiles.h"

namespace nr2003::core {

extern char crt_scan_space_set_0075d240[6];
extern char crt_scan_character_set_0075d248[2];
std::int32_t __cdecl crt_scan_stream_006cb04b(CrtStream*, const char*, void* const*);
std::uint32_t __cdecl crt_scan_get_006cbaa7(CrtStream*);
void __cdecl crt_scan_unget_006cbac1(std::uint32_t, CrtStream*);
std::uint32_t __cdecl crt_scan_skip_space_006cbad8(std::uint32_t*, CrtStream*);
std::uint32_t __cdecl crt_scan_hex_digit_006cba70(std::uint32_t);
std::uint32_t __cdecl crt_unget_character_006cab87(std::uint32_t, CrtStream*);
std::uint32_t __cdecl crt_refill_stream_006d43e0(CrtStream*);
std::int32_t __cdecl crt_read_descriptor_006d44bc(std::uint32_t, void*, std::uint32_t);
std::int32_t __cdecl crt_read_descriptor_locked_006d4521(std::uint32_t, void*, std::uint32_t);
std::int32_t __cdecl crt_multibyte_character_006d6678(wchar_t*, const char*, std::uint32_t);
std::int32_t __cdecl crt_multibyte_character_native_006d66d5(wchar_t*, const char*, std::uint32_t);
void check_crt_scan();
void __cdecl crt_shift_left_006d67a0();
std::uint64_t __cdecl crt_scan_shift_left(std::uint64_t, std::uint8_t);
void __cdecl crt_shift_right_006caf50();
std::uint64_t __cdecl crt_scan_shift_right(std::uint64_t, std::uint8_t);

}
