#pragma once

namespace nr::physics {

extern float& tire_cond_decel_scaling;
extern float& suspension_cond_decel_scaling;
extern float damage_scale_00bef700;

float __cdecl get_damage_scale_00547ec0();
void __fastcall update_damage(void* car);
void __cdecl model_damage_totals_004101c0(void* car, float* first, float* second);

}
