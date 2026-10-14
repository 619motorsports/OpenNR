#include "rts_native_float_startup.h"

namespace nr::physics {

// rts.dll 0x1001f6d5, 9 bytes (__fptrap). The actual fatal provider retains the original error code.
void __cdecl rts_fptrap() { rts_profile_crt_fatal_10017da5(2); }

// rts.dll 0x10016c17, 56 bytes. The original stores the crop pointer before the first conversion pointer.
void __cdecl rts_install_float_dispatch() {
    rts_float_dispatch.crop_zeros = rts_cropzeros_10019f73;
    rts_float_dispatch.convert = rts_cfltcvt_1001a2c9;
    rts_float_dispatch.assign = rts_fassign_10019fd9;
    rts_float_dispatch.force_decimal = rts_forcdecpt_10019f19;
    rts_float_dispatch.positive = rts_positive_10019fc1;
    rts_float_dispatch.convert_again = rts_cfltcvt_1001a2c9;
}

// rts.dll 0x10019eb2, 62 bytes. x87 intermediates and status-word flags are part of the original FDIV probe.
std::int32_t __cdecl rts_probe_fdiv() {
    double denominator;
    double numerator;
    double difference;
    std::int32_t result;
    __asm {
        fld qword ptr rts_fdiv_denominator
        fstp denominator
        fld qword ptr rts_fdiv_numerator
        fstp numerator
        fld numerator
        fdiv denominator
        fmul denominator
        fsubr numerator
        fstp difference
        fld difference
        fcomp qword ptr rts_fdiv_threshold
        fnstsw ax
        sahf
        jbe no_bug
        mov result, 1
        jmp probe_done
    no_bug:
        mov result, 0
    probe_done:
    }
    return result;
}

// rts.dll 0x10019ef0, 41 bytes. Return the native BOOL value unchanged; the original API query uses feature zero.
std::int32_t __cdecl rts_adjust_fdiv() {
    const auto module = GetModuleHandleA(rts_processor_library);
    if (module != nullptr) {
        using ProcessorFeature = BOOL (WINAPI*)(DWORD);
        const auto query = reinterpret_cast<ProcessorFeature>(GetProcAddress(module, rts_processor_feature_name));
        if (query != nullptr) return query(0);
    }
    return rts_probe_fdiv();
}

// rts.dll 0x10019ea0, 18 bytes. Change only the original precision-control mask.
void __cdecl rts_set_default_precision() { rts_controlfp(0x10000, 0x30000); }

// rts.dll 0x10016bff, 23 bytes. The non-waiting clear occurs after the original precision update.
void __cdecl rts_initialize_floating_point_10016bff() {
    rts_install_float_dispatch();
    rts_fdiv_bug = rts_adjust_fdiv();
    rts_set_default_precision();
    __asm fnclex
}

}
