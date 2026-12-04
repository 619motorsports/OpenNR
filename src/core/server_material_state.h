#pragma once

#include <cstdint>

namespace nr2003::server {

extern volatile float track_tire_wear_0074aa40;
extern volatile float track_tire_heat_0074aa44;
extern volatile float track_tire_wear_loss_0074aa48;
extern volatile float track_tire_wear_exponent_0074aa4c;
extern volatile float track_material_grips_0074eb98[20];

void __cdecl write_track_material_record_0050fb50(const void* record);
long double __cdecl track_tire_wear_value_0050fb90();
long double __cdecl track_tire_heat_value_0050fba0();
long double __cdecl track_tire_wear_loss_value_0050fbb0();
long double __cdecl track_tire_wear_exponent_value_0050fbc0();
long double __cdecl track_material_grip_0050fbd0(std::uint32_t surface);

} // namespace nr2003::server
