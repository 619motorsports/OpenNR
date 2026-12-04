#pragma once
#include "ogl_pow.h"
#include "ogl_integer_runtime.h"
#include "ogl_crt_tls.h"

namespace nr::graphics {
extern std::uint32_t ogl_pow_exception_maximum_10072ca0[2];
extern std::uint8_t ogl_pow_exception_large_10072cb8[10];
extern std::uint8_t ogl_pow_exception_tiny_10072cc4[10];
extern volatile std::uint32_t ogl_pow_matherr_selector_100750a8;
void __cdecl ogl_pow_error_dispatch_10061b80(std::uint32_t, void*, std::uint16_t*);
void __cdecl ogl_pow_raise_record_1005d4ac(void*, std::uint32_t*, std::uint32_t, std::uint32_t, const double*, double*);
std::uint32_t __cdecl ogl_pow_handle_masked_1005d75f(std::uint32_t, double*, std::uint32_t);
void __cdecl ogl_pow_set_errno_1005d9fe(std::int32_t);
std::int32_t __cdecl ogl_pow_control_1005dbeb(std::uint32_t, std::uint32_t);
std::int32_t __cdecl ogl_pow_default_matherr_100626c7(void*);
std::int32_t __cdecl ogl_pow_status_1005dbce();
std::int32_t __cdecl ogl_pow_clear_status_1005dbdc();
double __cdecl ogl_pow_decompose_1005db0d(double, std::int32_t*);
void __cdecl ogl_pow_raise_flags_1005dc0e(std::uint32_t);
double __cdecl ogl_pow_set_exponent_1005da8a(double, std::int32_t);
}
