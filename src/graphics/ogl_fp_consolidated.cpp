#include "ogl_fp_startup.h"
#include <float.h>

// === src/graphics/ogl_fp_startup.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100594FC, 23 bytes.
void __cdecl initialize_ogl_fp_100594fc() {
    bind_ogl_float_callbacks_10059514();
    ogl_processor_fp_feature_1017a97c = probe_ogl_processor_fp_1005a63d();
    initialize_ogl_control_word_1005a5ed();
    _clearfp();
}

// rend_ogl.dll 10059514, 56 bytes.
void __cdecl bind_ogl_float_callbacks_10059514() {
    ogl_float_trim_100727f8 = trim_ogl_float_1005a6c0;
    ogl_float_format_100727f4 = format_ogl_float_1005aa16;
    ogl_float_assign_100727fc = assign_ogl_float_1005a726;
    ogl_float_decimal_10072800 = insert_ogl_decimal_1005a666;
    ogl_float_sign_10072804 = sign_ogl_float_1005a70e;
    ogl_float_format_10072808 = format_ogl_float_1005aa16;
}

// rend_ogl.dll 1005A63D, 41 bytes.
int __cdecl probe_ogl_processor_fp_1005a63d() {
    const auto module = GetModuleHandleA(ogl_feature_module_name_10067434);
    if (module) {
        using ProcessorFeature = BOOL (WINAPI*)(DWORD);
        const auto feature = reinterpret_cast<ProcessorFeature>(
            GetProcAddress(module, ogl_feature_proc_name_10067418));
        if (feature) return feature(0);
    }
    return probe_ogl_divide_1005a5ff();
}

// rend_ogl.dll 1005A5ED, 18 bytes.
void __cdecl initialize_ogl_control_word_1005a5ed() {
    control_ogl_fp_1005f6e9(0x10000, 0x30000);
}

// rend_ogl.dll 1005F6E9, 22 bytes. ECX is not an argument.
std::uint32_t __cdecl control_ogl_fp_1005f6e9(std::uint32_t value, std::uint32_t mask) {
    return control_ogl_x87_1005f6b4(value, mask & 0xfff7ffff);
}

// rend_ogl.dll 10060355, 9 bytes.
void __cdecl ogl_fp_trap_10060355() {
    ogl_amsg_exit_1005a5ba(2);
}

}

// === src/graphics/ogl_fp_control_mapping.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005F6FF, 146 bytes.
std::uint32_t __cdecl decode_ogl_control_word_1005f6ff(std::uint32_t word) {
    std::uint32_t result = 0;
    if (word & 1) result |= 0x10;
    if (word & 4) result |= 8;
    if (word & 8) result |= 4;
    if (word & 0x10) result |= 2;
    if (word & 0x20) result |= 1;
    if (word & 2) result |= 0x80000;
    result |= (word & 0xc00) >> 2;
    if (!(word & 0x300)) result |= 0x20000;
    else if ((word & 0x300) == 0x200) result |= 0x10000;
    if (word & 0x1000) result |= 0x40000;
    return result;
}

// rend_ogl.dll 1005F791, 137 bytes.
std::uint32_t __cdecl encode_ogl_control_word_1005f791(std::uint32_t flags) {
    std::uint32_t result = 0;
    if (flags & 0x10) result |= 1;
    if (flags & 8) result |= 4;
    if (flags & 4) result |= 8;
    if (flags & 2) result |= 0x10;
    if (flags & 1) result |= 0x20;
    if (flags & 0x80000) result |= 2;
    result |= (flags & 0x300) << 2;
    if (!(flags & 0x30000)) result |= 0x300;
    else if ((flags & 0x30000) == 0x10000) result |= 0x200;
    if (flags & 0x40000) result |= 0x1000;
    return result;
}

}

// === src/graphics/ogl_fp_control_native.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005F6B4, 53 bytes.
std::uint32_t __cdecl control_ogl_x87_1005f6b4(std::uint32_t value, std::uint32_t mask) {
    return _control87(value, mask);
}

// rend_ogl.dll 1005A5FF, 62 bytes. Historical Pentium FDIV probe.
int __cdecl probe_ogl_divide_1005a5ff() {
    const volatile double denominator = ogl_divide_denominator_10067410;
    const volatile double numerator = ogl_divide_numerator_10067408;
    const volatile double remainder = numerator - (numerator / denominator) * denominator;
    return remainder > ogl_divide_threshold_10067400 ? 1 : 0;
}

}

// === src/graphics/ogl_fp_startup_data.cpp ===
namespace nr::graphics {
OglExitCallback ogl_fp_initializer_100724a8 = initialize_ogl_fp_100594fc;
OglFloatFormat volatile ogl_float_format_100727f4 = reinterpret_cast<OglFloatFormat>(ogl_fp_trap_10060355);
OglFloatText volatile ogl_float_trim_100727f8 = reinterpret_cast<OglFloatText>(ogl_fp_trap_10060355);
OglFloatAssign volatile ogl_float_assign_100727fc = reinterpret_cast<OglFloatAssign>(ogl_fp_trap_10060355);
OglFloatText volatile ogl_float_decimal_10072800 = reinterpret_cast<OglFloatText>(ogl_fp_trap_10060355);
OglFloatSign volatile ogl_float_sign_10072804 = reinterpret_cast<OglFloatSign>(ogl_fp_trap_10060355);
OglFloatFormat volatile ogl_float_format_10072808 = reinterpret_cast<OglFloatFormat>(ogl_fp_trap_10060355);
volatile std::uint32_t ogl_processor_fp_feature_1017a97c{};
const double ogl_divide_threshold_10067400 = 1.0;
const double ogl_divide_numerator_10067408 = 4195835.0;
const double ogl_divide_denominator_10067410 = 3145727.0;
const char ogl_feature_proc_name_10067418[26] = "IsProcessorFeaturePresent";
const char ogl_feature_module_name_10067434[9] = "KERNEL32";
}
