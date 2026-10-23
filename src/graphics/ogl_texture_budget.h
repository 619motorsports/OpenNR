#pragma once
#include <cstdint>

namespace nr::graphics {
extern const std::uint64_t ogl_budget_zero_10065720;
extern const std::uint64_t ogl_budget_one_10065728;
extern const std::uint64_t ogl_budget_default_10066160;
extern volatile std::uint32_t ogl_budget_scale_10071008[2];
// Genuine views in the configuration region; no enclosing storage is defined.
extern std::uint8_t ogl_budget_selected_10079f10[];
extern std::uint8_t ogl_budget_total_10079f14[];
extern std::uint8_t ogl_budget_scaled_10079f18[];
void __fastcall set_ogl_texture_budget_1001a420(void*, void*, double);
double __fastcall get_ogl_texture_budget_1001a4c0(void*);
double __fastcall query_ogl_texture_budget_1001a500(void*);
std::uint32_t __fastcall get_ogl_texture_budget_kib_1001a510(void*);
}
namespace nr2003::menus {
void __cdecl set_renderer_texture_budget_005d34d0(double);
double __cdecl get_renderer_texture_budget_005d34f0();
double __cdecl query_renderer_texture_budget_005d3500();
}
