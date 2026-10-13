#pragma once

namespace nr::physics {

extern float& suspension_problem_pitch_adj_coeff;
extern float& suspension_problem_roll_adj_coeff;

void __fastcall compute_suspension_condition(void* car);
void check_suspension_condition();

}
