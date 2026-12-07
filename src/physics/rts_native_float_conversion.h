#pragma once
#include "../platform/msvc_alias.h"

#include "rts_native_float_startup.h"
#include "rts_profile_native_error.h"
#include "rts_profile_heap_backends.h"

namespace nr::physics {

struct RtsStrflt {
    std::int32_t sign, decimal_point, status;
    char* digits;
};
#pragma pack(push, 1)
struct RtsExtended10 { std::uint32_t low, high; std::uint16_t exponent; };
struct RtsExtendedSlot { RtsExtended10 value; std::uint16_t untouched; };
struct RtsExtended12 { std::uint8_t bytes[12]; };
struct RtsDecimalDigits {
    std::int16_t decimal_point;
    std::int8_t sign;
    std::uint8_t digit_count;
    char digits[24];
};
#pragma pack(pop)
struct RtsFloatDescriptor { std::int32_t fields[6]; };
NR_ASSERT_LAYOUT_32((sizeof(RtsStrflt) == 16 && offsetof(RtsStrflt, digits) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(RtsExtended10) == 10 && sizeof(RtsExtended12) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(RtsExtendedSlot) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(RtsDecimalDigits) == 28 && offsetof(RtsDecimalDigits, digit_count) == 3 &&
              offsetof(RtsDecimalDigits, digits) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(RtsFloatDescriptor) == 24), "");

extern std::uint32_t rts_decimal_point_1002c840;
extern const double rts_float_zero_100255f0;
extern const char rts_exponent_template_100255f8[6];
extern RtsFloatDescriptor rts_double_descriptor_1002ef60;
extern RtsFloatDescriptor rts_single_descriptor_1002ef78;
extern const char rts_quiet_nan_1002609c[7];
extern const char rts_infinity_100260a4[6];
extern const char rts_indefinite_100260ac[6];
extern const char rts_signaling_nan_100260b4[7];

std::int32_t __cdecl rts_tolower_10017968(std::int32_t);
char* __cdecl rts_cftoe_1001a017(const double*, char*, std::int32_t, std::int32_t);
char* __cdecl rts_cftof_1001a13a(const double*, char*, std::int32_t);
void __cdecl rts_cftog_1001a236(const double*, char*, std::int32_t, std::int32_t);
char* __cdecl rts_cftoe_l_1001a078(char*, std::int32_t, std::int32_t, RtsStrflt*, char);
char* __cdecl rts_cftof_l_1001a18f(char*, std::int32_t, RtsStrflt*, char);
void __cdecl rts_float_insert_1001a31a(char*, std::int32_t);
void __cdecl rts_fptostr_1001f210(char*, std::int32_t, RtsStrflt*);
RtsStrflt* __cdecl rts_fltout_1001f287(double, RtsStrflt*, char*);
std::int32_t __cdecl rts_atodbl_1001f188(void*, const char*);
std::int32_t __cdecl rts_atoflt_1001f1e3(void*, const char*);
std::int32_t __cdecl rts_ld12tod_1001f0e2(const RtsExtended12*, void*);
std::int32_t __cdecl rts_ld12tof_1001f0f8(const RtsExtended12*, void*);
bool check_rts_native_cropzeros();
bool check_rts_native_decimal_providers();

// Genuine native backends preserve the packed extended formats.
void __cdecl rts_dtold_1001f2e3(RtsExtended10*, const double*);
std::int32_t __cdecl rts_ldtoa_10022750(RtsExtended10, std::int32_t, std::int32_t, RtsDecimalDigits*);
std::int32_t __cdecl rts_strgtold12_10022243(RtsExtended12*, const char**, const char*,
                                          std::int32_t, std::int32_t, std::int32_t, std::int32_t);
std::int32_t __cdecl rts_ld12cvt_1001ef76(const RtsExtended12*, void*, const RtsFloatDescriptor*);
std::int32_t __cdecl rts_ld12told_1001f10e(const RtsExtended12*, RtsExtended10*);
std::uint32_t __cdecl rts_strgtold_10022714(RtsExtended10*, const char**, const char*, std::int32_t);
bool check_rts_native_move_closure();

inline char* rts_float_offset(char* p, std::int32_t n) {
    return reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(p) + static_cast<std::uint32_t>(n));
}
inline std::int32_t rts_float_add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
inline volatile char& rts_float_byte(char* p) { return *reinterpret_cast<volatile char*>(p); }
inline char rts_float_read(const char* p) { return *reinterpret_cast<const volatile char*>(p); }

}
