#include "coefficient_table.h"
#include "model_wear.h"

namespace nr::physics {

float track_tire_wear_0074b9d8 = 1.0f;
void* model_interface_00be0e28{};
void* race_interface_00be0e34{};

// Main 00510080..00510086, seven bytes. Keep one live float read in ST0.
__declspec(noinline) float __cdecl track_tire_wear_value_00510080() {
    return *static_cast<const volatile float*>(&track_tire_wear_0074b9d8);
}

void* __cdecl model_interface_00538ab0() {
    return model_interface_00be0e28;
}

void* __cdecl race_interface_00538ae0() {
    return race_interface_00be0e34;
}

}
