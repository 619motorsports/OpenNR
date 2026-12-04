#pragma once

namespace nr::physics {

extern float track_tire_wear_loss;
extern float track_tire_wear_exp;

float __cdecl get_tire_wear_loss();
float __cdecl get_tire_wear_exp();
float __cdecl tire_wear_grip(float wear);
void __fastcall compute_tire_condition(void* car);
void check_tire_condition();

}
