#pragma once

namespace nr::physics {

extern float& suspension_mechanical_drag_coeff;
extern float& tire_failure_mechanical_drag_coeff;

void __fastcall compute_mechanical_drag(void* car);
void check_mechanical_drag();

}
