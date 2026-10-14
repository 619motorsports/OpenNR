#pragma once

#include "rts_native_float_conversion.h"

namespace nr::physics {

struct RtsWord96 { std::uint32_t words[3]; };
static_assert(sizeof(RtsWord96) == 12);

std::int32_t __cdecl rts_addcarry_100220a2(std::uint32_t, std::uint32_t, std::uint32_t*);
std::int32_t __cdecl rts_tailzero_1001ed7c(const RtsWord96*, std::int32_t);
std::int32_t __cdecl rts_increment96_1001edc5(RtsWord96*, std::int32_t);
std::int32_t __cdecl rts_round96_1001ee1b(RtsWord96*, std::int32_t);
void __cdecl rts_copy96_1001eea7(RtsWord96*, const RtsWord96*);
void __cdecl rts_clear96_1001eec2(RtsWord96*);
std::int32_t __cdecl rts_zero96_1001eece(const RtsWord96*);
void __cdecl rts_shr96_1001eee9(RtsWord96*, std::int32_t);
void __cdecl rts_add12_100220c3(RtsWord96*, const RtsWord96*);
void __cdecl rts_shl12_10022121(RtsWord96*);
void __cdecl rts_shr12_1002214f(RtsWord96*);
void __cdecl rts_digits12_1002217c(const std::int8_t*, std::uint32_t, RtsWord96*);
bool check_rts_native_float_binary();
bool check_rts_native_decimal_words();

}
