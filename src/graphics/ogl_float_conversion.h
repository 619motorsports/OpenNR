#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_fp_startup.h"
#include "ogl_small_lifetime.h"

namespace nr::graphics {
struct OglStrflt { std::int32_t sign, decimal_point, status; char* digits; };
#pragma pack(push, 1)
struct OglExtended10 { std::uint32_t low, high; std::uint16_t exponent; };
struct OglExtendedSlot { OglExtended10 value; std::uint16_t untouched; };
struct OglExtended12 { std::uint8_t bytes[12]; };
struct OglDecimalDigits {
    std::int16_t decimal_point;
    std::int8_t sign;
    std::uint8_t digit_count;
    char digits[24];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(OglStrflt) == 16 && offsetof(OglStrflt, digits) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(OglExtended10) == 10 && sizeof(OglExtendedSlot) == 12 && sizeof(OglExtended12) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(OglDecimalDigits) == 28 && offsetof(OglDecimalDigits, digits) == 4), "");
extern std::uint32_t ogl_decimal_point_10072bb0;
extern const double ogl_float_zero_10067440;
extern const char ogl_exponent_template_10067448[6];
extern OglFloatDescriptor ogl_single_descriptor_10072ee0;

std::int32_t __cdecl lower_ogl_float_character_1005f81a(std::int32_t);
char* __cdecl format_ogl_exponential_1005a764(const double*, char*, std::int32_t, std::int32_t);
char* __cdecl format_ogl_fixed_1005a887(const double*, char*, std::int32_t);
void __cdecl format_ogl_general_1005a983(const double*, char*, std::int32_t, std::int32_t);
char* __cdecl render_ogl_exponential_1005a7c5(char*, std::int32_t, std::int32_t, OglStrflt*, char);
char* __cdecl render_ogl_fixed_1005a8dc(char*, std::int32_t, OglStrflt*, char);
void __cdecl insert_ogl_float_bytes_1005aa67(char*, std::int32_t);
void __cdecl round_ogl_float_digits_1005fd40(char*, std::int32_t, OglStrflt*);
OglStrflt* __cdecl convert_ogl_float_digits_1005fdb7(double, OglStrflt*, char*);
std::int32_t __cdecl parse_ogl_double_1005fce6(void*, const char*);
std::int32_t __cdecl parse_ogl_single_1005fd13(void*, const char*);
std::int32_t __cdecl pack_ogl_double_1005fcba(const OglExtended12*, void*);
std::int32_t __cdecl pack_ogl_single_1005fcd0(const OglExtended12*, void*);

void __cdecl extend_ogl_double_1005fe13(OglExtended10*, const double*);
std::int32_t __cdecl convert_ogl_extended_digits_10063624(OglExtended10, std::int32_t, std::int32_t, OglDecimalDigits*);
std::int32_t __cdecl parse_ogl_extended_100626ca(OglExtended12*, const char**, const char*,
                                               std::int32_t, std::int32_t, std::int32_t, std::int32_t);
std::int32_t __cdecl pack_ogl_extended_1005fb4e(const OglExtended12*, void*, const OglFloatDescriptor*);
bool check_ogl_float_providers();

inline char* ogl_float_offset(char* p, std::int32_t n) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(p) + static_cast<std::uint32_t>(n));
}
inline std::int32_t ogl_float_add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
inline volatile char& ogl_float_byte(char* p) { return *reinterpret_cast<volatile char*>(p); }
inline char ogl_float_read(const char* p) { return *reinterpret_cast<const volatile char*>(p); }
}
