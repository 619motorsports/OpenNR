#include "coefficient_table.h"
#include "damage_classification.h"
#include "suspension_condition.h"
#include "mechanical_drag.h"
#include "damage_update.h"
#include "model_wear.h"

namespace nr::physics {

float& suspension_problem_slip_angle_adj = coefficient_records_0074aa70[27].value;
float& suspension_problem_pitch_adj_coeff = coefficient_records_0074aa70[28].value;
float& suspension_problem_roll_adj_coeff = coefficient_records_0074aa70[29].value;
float& tire_problem_slip_angle_adj = coefficient_records_0074aa70[31].value;
float& suspension_mechanical_drag_coeff = coefficient_records_0074aa70[32].value;
float& tire_failure_mechanical_drag_coeff = coefficient_records_0074aa70[33].value;
float& tire_cond_decel_scaling = coefficient_records_0074aa70[36].value;
float& suspension_cond_decel_scaling = coefficient_records_0074aa70[37].value;
float& base_tire_wear_0074af78 = coefficient_records_0074aa70[53].value;
float& ai_tire_wear_left_0074b158 = coefficient_records_0074aa70[73].value;
float& ai_tire_wear_right_0074b170 = coefficient_records_0074aa70[74].value;
float& ai_arcade_tire_wear_0074b1d0 = coefficient_records_0074aa70[78].value;

}

