#pragma once

namespace nr::physics {

extern float& tire_cond_decel_scaling;
extern float& suspension_cond_decel_scaling;
extern float damage_scale_00bef700;

float __cdecl get_damage_scale_00547ec0();
void __fastcall update_damage(void* car);
void __cdecl model_damage_totals_004101c0(void* car, float* first, float* second);

}

namespace nr2003::server {
long double __cdecl get_damage_scale_005479d0();
}

#if defined(__clang__) || !defined(_WIN32)
namespace nr2003::server {
void __thiscall reevaluate_model_damage_0052e9b0(void* car);
void __cdecl model_damage_totals_004101c0(void* car, float* first, float* second);
}
#endif
