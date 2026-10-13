#include "model_wear.h"

namespace nr::physics {

float base_tire_wear_0074af78 = 0.00053f;
float ai_tire_wear_left_0074b158 = 0.7f;
float ai_tire_wear_right_0074b170 = 0.7f;
float ai_arcade_tire_wear_0074b1d0 = 0.4f;
float track_tire_wear_0074b9d8 = 1.0f;
void* model_interface_00be0e28{};
void* race_interface_00be0e34{};

__declspec(naked) float __cdecl track_tire_wear_value_00510080() {
    __asm {
        fld track_tire_wear_0074b9d8
        ret
    }
}

void* __cdecl model_interface_00538ab0() {
    return model_interface_00be0e28;
}

void* __cdecl race_interface_00538ae0() {
    return race_interface_00be0e34;
}

}
