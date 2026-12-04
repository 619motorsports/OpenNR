#pragma once

#include "rts_message_format.h"

namespace nr2003::network {

extern const std::int8_t rts_format_lookup_100254f4[];
extern const char rts_format_null_text_10025560[7];
extern const wchar_t rts_format_null_wide_10025550[7];
extern const char* volatile rts_format_null_text_pointer_1002c610;
extern const wchar_t* volatile rts_format_null_wide_pointer_1002c614;

std::int32_t* __cdecl rts_formatter_character_10018b9a(std::int32_t, nr::physics::RtsFile*, std::int32_t*);
std::uint32_t __cdecl rts_formatter_repeat_10018bcf(std::int32_t, std::int32_t, nr::physics::RtsFile*, std::int32_t*);
std::uint32_t __cdecl rts_formatter_text_10018c00(const char*, std::int32_t, nr::physics::RtsFile*, std::int32_t*);
std::uint32_t __cdecl rts_formatter_argument_10018c38(const void**);
std::uint64_t __cdecl rts_formatter_argument64_10018c45(const void**);
std::uint32_t __cdecl rts_formatter_argument_word_10018c55(const void**);
std::int32_t __cdecl rts_formatter_wide_character_1001ccc8(char*, std::uint32_t);
std::int32_t __cdecl rts_formatter_wide_character_locked_1001cd21(char*, std::uint32_t);
std::uint64_t __stdcall rts_formatter_divide_1001ca00(std::uint64_t, std::uint64_t);
std::uint64_t __stdcall rts_formatter_remainder_1001ca70(std::uint64_t, std::uint64_t);

}
