#pragma once

#include <cstdint>

namespace nr::physics {

extern float& base_tire_wear_0074af78;
extern float& ai_tire_wear_left_0074b158;
extern float& ai_tire_wear_right_0074b170;
extern float& ai_arcade_tire_wear_0074b1d0;
extern float track_tire_wear_0074b9d8;
extern void* model_interface_00be0e28;
extern void* race_interface_00be0e34;

struct ModelLapRecords {
    std::int32_t __thiscall lap_count_005443c0(std::int32_t index);
};

struct ModelLapFlags {
    std::uint32_t __thiscall lap_flag_005438c0(std::int32_t model, std::int32_t lap);
};

bool __cdecl next_model_record_004f5f40(void** cursor);
bool __cdecl next_enabled_model_004f5f70(void** cursor);
void __cdecl update_model_wear_0052f430();
void* __cdecl choose_mechanical_model_0052f770();
float __cdecl track_tire_wear_value_00510080();
void* __cdecl model_interface_00538ab0();
void* __cdecl race_interface_00538ae0();
void __cdecl model_time_00509a20(); // The native result stays extended in ST(0).
std::int32_t __cdecl race_mode_005099b0();
void* __cdecl race_configuration_00544bf0();
void check_model_iteration();

}
