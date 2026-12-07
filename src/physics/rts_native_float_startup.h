#pragma once
#include "../platform/msvc_alias.h"

#include "rts_native_crt_startup.h"
#include <cstddef>

namespace nr::physics {

using RtsFloatConvert = void (__cdecl*)(const double*, char*, std::int32_t, std::int32_t, std::int32_t);
using RtsFloatString = void (__cdecl*)(char*);
using RtsFloatAssign = void (__cdecl*)(std::int32_t, void*, const char*);
using RtsFloatPositive = std::int32_t (__cdecl*)(const double*);
struct RtsFloatDispatch {
    RtsFloatConvert convert;
    RtsFloatString crop_zeros;
    RtsFloatAssign assign;
    RtsFloatString force_decimal;
    RtsFloatPositive positive;
    RtsFloatConvert convert_again;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsFloatDispatch) == 24 && offsetof(RtsFloatDispatch, crop_zeros) == 4 &&
              offsetof(RtsFloatDispatch, assign) == 8 && offsetof(RtsFloatDispatch, force_decimal) == 12 &&
              offsetof(RtsFloatDispatch, positive) == 16 && offsetof(RtsFloatDispatch, convert_again) == 20), "");

extern volatile RtsFloatDispatch rts_float_dispatch;
extern std::int32_t rts_fdiv_bug;
extern const double rts_fdiv_threshold;
extern const double rts_fdiv_numerator;
extern const double rts_fdiv_denominator;
extern const char rts_processor_feature_name[26];
extern const char rts_processor_library[9];

void __cdecl rts_initialize_floating_point_10016bff();
void __cdecl rts_install_float_dispatch();
std::int32_t __cdecl rts_adjust_fdiv();
std::int32_t __cdecl rts_probe_fdiv();
void __cdecl rts_set_default_precision();
std::uint32_t __cdecl rts_controlfp(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_control87(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_abstract_cw(std::uint32_t);
std::uint32_t __cdecl rts_hardware_cw(std::uint32_t);
void __cdecl rts_fptrap();

// Genuine native conversion providers; the formatter/parser backends remain separate.
void __cdecl rts_cfltcvt_1001a2c9(const double*, char*, std::int32_t, std::int32_t, std::int32_t);
void __cdecl rts_cropzeros_10019f73(char*);
void __cdecl rts_fassign_10019fd9(std::int32_t, void*, const char*);
void __cdecl rts_forcdecpt_10019f19(char*);
std::int32_t __cdecl rts_positive_10019fc1(const double*);

}
