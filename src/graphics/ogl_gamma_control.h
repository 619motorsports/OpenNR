#pragma once

#include <cstdint>

namespace nr::graphics {
extern const std::uint32_t ogl_gamma_divisor_100653d4;
extern const std::uint32_t ogl_gamma_maximum_10065f3c;
extern const std::uint32_t ogl_gamma_multiplier_10065f40[2];

std::uint32_t __fastcall apply_ogl_gamma_1001497b(void*);
double __fastcall get_ogl_gamma_100157e0(void*);
std::uint32_t __fastcall set_ogl_gamma_100157f0(void*, void*, std::uint32_t);
double __fastcall get_ogl_brightness_10015800(void*);
std::uint32_t __fastcall set_ogl_brightness_10015810(void*, void*, std::uint32_t);
// The renderer pow kernel remains a genuine unresolved provider.
void __cdecl ogl_x87_power_10059640();
void __cdecl ogl_x87_power_kernel_10059662();
}

namespace nr2003::menus {
std::uint32_t __cdecl set_renderer_gamma_005d4f10(std::uint32_t);
double __cdecl get_renderer_gamma_005d4f30();
std::uint32_t __cdecl set_renderer_brightness_005d4f40(std::uint32_t);
double __cdecl get_renderer_brightness_005d4f60();
}
