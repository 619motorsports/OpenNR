#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_float_conversion.h"

namespace nr::graphics {
struct OglWord96 { std::uint32_t words[3]; };
NR_ASSERT_LAYOUT_32((sizeof(OglWord96) == 12), "");
std::int32_t __cdecl addcarry_ogl_word_10063483(std::uint32_t, std::uint32_t, std::uint32_t*);
std::int32_t __cdecl tailzero_ogl_words_1005f954(const OglWord96*, std::int32_t);
std::int32_t __cdecl increment_ogl_words_1005f99d(OglWord96*, std::int32_t);
std::int32_t __cdecl round_ogl_words_1005f9f3(OglWord96*, std::int32_t);
void __cdecl copy_ogl_words_1005fa7f(OglWord96*, const OglWord96*);
void __cdecl clear_ogl_words_1005fa9a(OglWord96*);
std::int32_t __cdecl zero_ogl_words_1005faa6(const OglWord96*);
void __cdecl shift_ogl_words_1005fac1(OglWord96*, std::int32_t);
void __cdecl add_ogl_words_100634a4(OglWord96*, const OglWord96*);
void __cdecl shiftleft_ogl_words_10063502(OglWord96*);
void __cdecl shiftright_ogl_words_10063530(OglWord96*);
void __cdecl digits_ogl_words_1006355d(const std::int8_t*, std::uint32_t, OglWord96*);
extern OglWord96 ogl_pow10_positive_10075340[29];
extern OglWord96 ogl_pow10_negative_100754a0[29];
void __cdecl multiply_ogl_extended_10063d42(OglExtended12*, const OglExtended12*);
void __cdecl scale_ogl_decimal_10063f62(OglExtended12*, std::int32_t, std::int32_t);
extern const char ogl_quiet_nan_10067a10[7];
extern const char ogl_infinity_10067a18[6];
extern const char ogl_indefinite_10067a20[6];
extern const char ogl_signaling_nan_10067a28[7];
}
