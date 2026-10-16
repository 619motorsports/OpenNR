#pragma once

#include "ogl_crt_output.h"
#include "ogl_fp_startup.h"
#include "ogl_text_wrappers.h"

namespace nr::graphics {

union OglFormatDoubleWord {
    std::uint64_t value;
    struct { std::uint32_t low, high; } words;
};
static_assert(sizeof(OglFormatDoubleWord) == 8 && offsetof(OglFormatDoubleWord, words.high) == 4);

extern const std::uint8_t ogl_format_states_100674f0[];
extern const std::uint8_t ogl_null_text_pointer_10072960[];
extern const std::uint8_t ogl_null_wide_pointer_10072964[];

std::int32_t __cdecl format_ogl_effect_name_10059e2e(char*, const char*, ...);
std::int32_t __cdecl ogl_format_stream_1005b913(OglCrtStream*, const char*, const void*);
std::uint32_t __cdecl ogl_format_argument_1005c0f2(volatile std::uint32_t*);
std::uint64_t __cdecl ogl_format_argument64_1005c0ff(volatile std::uint32_t*);
std::uint32_t __cdecl ogl_format_argument16_1005c10f(volatile std::uint32_t*);
std::int32_t __cdecl ogl_format_wide_character_10061d0b(char*, std::uint32_t);
std::int32_t __cdecl ogl_convert_wide_character_10061d64(char*, std::uint32_t);
std::uint64_t __stdcall ogl_format_unsigned_divide_1005a3a0(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint64_t __stdcall ogl_format_unsigned_remainder_10061dd0(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

}
