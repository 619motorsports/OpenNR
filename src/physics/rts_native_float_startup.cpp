#include "../platform/msvc_alias.h"
#include "physics/rts_native_float_startup.h"
#include <intrin.h>
#include <cstddef>
#ifndef _WIN32
#include <cfenv>
#endif

#pragma intrinsic(_ReadWriteBarrier)
#pragma STDC FENV_ACCESS ON

// This private candidate requires the selected x86 FXSR profile and real x87 intermediates.
NR_ASSERT_X87_80();
NR_ASSERT_LAYOUT_32((sizeof(XSAVE_FORMAT) == 512 && alignof(XSAVE_FORMAT) == 16 &&
              offsetof(XSAVE_FORMAT, StatusWord) == 2 && offsetof(XSAVE_FORMAT, MxCsr) == 24 &&
              offsetof(XSAVE_FORMAT, FloatRegisters) == 32 && offsetof(XSAVE_FORMAT, XmmRegisters) == 160), "");

namespace nr::physics {

// RTS 1001F6D5, nine bytes. The real fatal provider receives error two.
__declspec(noinline) void __cdecl rts_fptrap() {
    rts_profile_crt_fatal_10017da5(2);
}

// RTS 10016C17, 56 bytes. The volatile dispatch fields keep native publication order.
__declspec(noinline) void __cdecl rts_install_float_dispatch() {
    rts_float_dispatch.crop_zeros = rts_cropzeros_10019f73;
    rts_float_dispatch.convert = rts_cfltcvt_1001a2c9;
    rts_float_dispatch.assign = rts_fassign_10019fd9;
    rts_float_dispatch.force_decimal = rts_forcdecpt_10019f19;
    rts_float_dispatch.positive = rts_positive_10019fc1;
    rts_float_dispatch.convert_again = rts_cfltcvt_1001a2c9;
}

// RTS 10019EB2, 62 bytes. Round only the final remainder to the native double home.
__declspec(noinline) std::int32_t __cdecl rts_probe_fdiv() {
    volatile double denominator_home = rts_fdiv_denominator;
    volatile double numerator_home = rts_fdiv_numerator;
    const long double quotient = static_cast<long double>(numerator_home) /
                                 static_cast<long double>(denominator_home);
    const long double product = quotient * static_cast<long double>(denominator_home);
    const long double remainder = static_cast<long double>(numerator_home) - product;
    volatile double difference_home = static_cast<double>(remainder);
    return difference_home > rts_fdiv_threshold ? 1 : 0;
}

// RTS 10019EF0, 41 bytes. Feature zero and the original BOOL result stay unchanged.
__declspec(noinline) std::int32_t __cdecl rts_adjust_fdiv() {
    const auto module = GetModuleHandleA(rts_processor_library);
    if (module != nullptr) {
        using ProcessorFeature = BOOL (WINAPI*)(DWORD);
        const auto query = reinterpret_cast<ProcessorFeature>(GetProcAddress(module, rts_processor_feature_name));
        if (query != nullptr) return query(0);
    }
    return rts_probe_fdiv();
}

// RTS 10019EA0, 18 bytes. Only the original precision-control mask changes.
__declspec(noinline) void __cdecl rts_set_default_precision() {
    rts_controlfp(0x10000, 0x30000);
}

// The native clear must not acquire a compiler-inserted waiting exception check.
#pragma STDC FENV_ACCESS OFF
// RTS 10016BFF, 23 bytes. Architectural FXSR save/restore replaces the non-waiting clear.
__declspec(noinline) void __cdecl rts_initialize_floating_point_10016bff() {
#pragma clang fp exceptions(ignore)
    rts_install_float_dispatch();
    static_cast<volatile std::int32_t&>(rts_fdiv_bug) = rts_adjust_fdiv();
    rts_set_default_precision();
#ifdef _WIN32
    XSAVE_FORMAT state;
    _ReadWriteBarrier();
    __builtin_ia32_fxsave(&state);
    state.StatusWord &= 0x7f00;
    __builtin_ia32_fxrstor(&state);
    _ReadWriteBarrier();
#else
    std::feclearexcept(FE_ALL_EXCEPT);
#endif
}

}
