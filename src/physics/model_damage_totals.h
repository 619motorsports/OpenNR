#pragma once

#include "damage_update.h"

namespace nr::physics {

extern unsigned char model_records_00acca30[48][0x2214];

unsigned char* __cdecl get_model_record_004f5970(int index);
unsigned char* __cdecl get_model_damage_00567610(int index);
void check_model_damage_totals();

}
