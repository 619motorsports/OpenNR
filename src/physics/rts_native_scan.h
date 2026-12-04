#pragma once

#include "rts_native_float_binary.h"
#include "rts_native_lowio.h"
#include "rts_profile_locale_wrappers.h"

namespace nr::physics {

extern char rts_scan_space_set_1002c618[6];
extern char rts_scan_character_set_1002c620[2];
extern volatile std::uint32_t rts_stream_buffer_requests_10058ba0;
// Actual native fallback base. Its complete object extent remains unproven.
extern std::uint8_t rts_bad_lowio_1002cd08[];

std::int32_t __cdecl rts_sscanf_10016938(const char*, const char*, ...);
std::int32_t __cdecl rts_input_100192f8(RtsFile*, const char*, void* const*);
std::uint32_t __cdecl rts_scan_hex_digit_10019d1d(std::uint32_t);
std::uint32_t __cdecl rts_scan_get_10019d54(RtsFile*);
void __cdecl rts_scan_unget_10019d6e(std::uint32_t, RtsFile*);
std::uint32_t __cdecl rts_scan_skip_space_10019d85(std::uint32_t*, RtsFile*);
std::uint32_t __cdecl rts_filbuf_1001b0ca(RtsFile*);
std::uint32_t __cdecl rts_ungetc_1001e9d8(std::uint32_t, RtsFile*);
void __cdecl rts_getbuf_1001cc5b(RtsFile*);
std::int32_t __cdecl rts_read_1001b1a6(std::uint32_t, void*, std::uint32_t);
std::int32_t __cdecl rts_read_lk_1001b20b(std::uint32_t, void*, std::uint32_t);
std::int32_t __cdecl rts_mbtowc_1001e808(wchar_t*, const char*, std::uint32_t);
std::int32_t __cdecl rts_mbtowc_lk_1001e865(wchar_t*, const char*, std::uint32_t);
std::uint64_t __stdcall rts_multiply64_1001a340(std::uint64_t, std::uint64_t);
// The original shift uses EDX:EAX and CL. This typed bridge adds no original body.
void __cdecl rts_shift_left_1001e990();
std::uint64_t __cdecl rts_scan_shift_left(std::uint64_t, std::uint8_t);

}
