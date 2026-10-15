#include "ogl_fp_startup.h"

namespace nr::graphics {

// rend_ogl.dll 100594FC, 23 bytes.
void __cdecl initialize_ogl_fp_100594fc() {
    bind_ogl_float_callbacks_10059514();
    ogl_processor_fp_feature_1017a97c = probe_ogl_processor_fp_1005a63d();
    initialize_ogl_control_word_1005a5ed();
    __asm FNCLEX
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
