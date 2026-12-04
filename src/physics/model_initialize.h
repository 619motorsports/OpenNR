#pragma once

#include "model_damage_totals.h"
#include <cstdint>

namespace nr::physics {

extern unsigned char model_aux_records_00b32e20[48][0x32C];
extern float model_task_step_00b32e18;
extern float model_task_rate_00b32e1c;

void __cdecl initialize_model_records_004f5990();
std::uint32_t __fastcall initialize_model_aux_0059fa90(void* record);
std::uint32_t __cdecl set_model_aux_value_005f5f80(void* object);
void check_model_initialize();

}
