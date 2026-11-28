#pragma once

namespace nr::physics {

extern float& suspension_mechanical_drag_coeff;
extern float& tire_failure_mechanical_drag_coeff;

extern const float surface_drag[20];
extern const float surface_speed_drag[20];

void __fastcall compute_mechanical_drag(void* car);
void check_mechanical_drag();

}
