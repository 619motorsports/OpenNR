#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_crt_dispatcher.h"

namespace nr::graphics {
using OglFloatFormat = void (__cdecl*)(const double*, char*, int, int, int);
using OglFloatText = void (__cdecl*)(char*);
using OglFloatAssign = void (__cdecl*)(int, void*, const char*);
using OglFloatSign = int (__cdecl*)(const double*);
NR_ASSERT_LAYOUT_32((sizeof(OglFloatFormat) == 4 && sizeof(OglFloatText) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(OglFloatAssign) == 4 && sizeof(OglFloatSign) == 4 && sizeof(double) == 8), "");
extern OglFloatFormat volatile ogl_float_format_100727f4;
extern OglFloatText volatile ogl_float_trim_100727f8;
extern OglFloatAssign volatile ogl_float_assign_100727fc;
extern OglFloatText volatile ogl_float_decimal_10072800;
extern OglFloatSign volatile ogl_float_sign_10072804;
extern OglFloatFormat volatile ogl_float_format_10072808;
extern volatile std::uint32_t ogl_processor_fp_feature_1017a97c;
extern const double ogl_divide_threshold_10067400;
extern const double ogl_divide_numerator_10067408;
extern const double ogl_divide_denominator_10067410;
extern const char ogl_feature_proc_name_10067418[26];
extern const char ogl_feature_module_name_10067434[9];

void __cdecl initialize_ogl_fp_100594fc();
void __cdecl bind_ogl_float_callbacks_10059514();
int __cdecl probe_ogl_processor_fp_1005a63d();
void __cdecl initialize_ogl_control_word_1005a5ed();
int __cdecl probe_ogl_divide_1005a5ff();
std::uint32_t __cdecl control_ogl_fp_1005f6e9(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl control_ogl_x87_1005f6b4(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl decode_ogl_control_word_1005f6ff(std::uint32_t);
std::uint32_t __cdecl encode_ogl_control_word_1005f791(std::uint32_t);
void __cdecl ogl_fp_trap_10060355();

void __cdecl format_ogl_float_1005aa16(const double*, char*, int, int, int);
void __cdecl trim_ogl_float_1005a6c0(char*);
void __cdecl assign_ogl_float_1005a726(int, void*, const char*);
void __cdecl insert_ogl_decimal_1005a666(char*);
int __cdecl sign_ogl_float_1005a70e(const double*);
bool check_ogl_control_word_mapping();
}
