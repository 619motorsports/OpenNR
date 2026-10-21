#pragma once

#include "crt_float_producer.h"
#include "crt_descriptor_state.h"
#include "locale_native.h"

namespace nr2003::core {

std::int32_t __cdecl format_006c4f81(char*, const char*, ...);
std::int32_t __cdecl format_wide_006c5990(std::uint16_t*, const std::uint16_t*, ...);
std::int32_t __cdecl crt_format_wide_stream_006cf045(CrtStream*, const std::uint16_t*, const void*);
std::int32_t __cdecl crt_format_stream_006cc5c4(CrtStream*, const char*, const void*);
std::int32_t __cdecl crt_flush_character_006cc4ac(std::int32_t, CrtStream*);
void __cdecl crt_output_character_006ccd05(std::int32_t, CrtStream*, std::int32_t*);
void __cdecl crt_output_repeated_006ccd3a(std::int32_t, std::int32_t, CrtStream*, std::int32_t*);
void __cdecl crt_output_span_006ccd6b(const char*, std::int32_t, CrtStream*, std::int32_t*);
std::uint32_t __cdecl crt_format_argument32_006ccda3(const void**);
std::uint64_t __cdecl crt_format_argument64_006ccdb0(const void**);
std::uint16_t __cdecl crt_format_argument16_006ccdc0(const void**);
std::int32_t __cdecl crt_wide_character_006d7144(char*, std::uint16_t);
std::int32_t __cdecl crt_wide_character_native_006d719d(char*, std::uint16_t);
std::uint64_t __stdcall crt_unsigned_remainder64_006c82d0(std::uint64_t, std::uint64_t);
std::uint64_t __stdcall crt_unsigned_divide64_006c6980(std::uint64_t, std::uint64_t);
std::int32_t __cdecl crt_descriptor_is_tty_006d711b(std::int32_t);
void __cdecl crt_allocate_stream_buffer_006d646f(CrtStream*);
std::int32_t __cdecl crt_seek_descriptor_006d46fa(std::int32_t, LONG, DWORD);
extern const std::uint8_t crt_format_lookup_006ffe10[89];
extern const std::uintptr_t crt_format_states_006ccce5[8];
extern const char crt_null_text_006ffe7c[7];
extern const wchar_t crt_null_wide_text_006ffe6c[7];
extern const char* crt_null_string_0075d480;
extern const wchar_t* crt_null_wide_0075d484;
extern CrtDescriptor crt_bad_descriptor_0075da60;
extern std::uint32_t crt_stream_buffer_requests_00f9f240;
void check_crt_formatted_output();

}
