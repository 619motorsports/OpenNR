#pragma once

#include <cstdint>

namespace nr::physics {

extern unsigned char model_damage_snapshots_00c53500[48][0x68];

bool __cdecl damage_prefix_equal_00547f20(const void*, const void*);
void __cdecl receive_model_damage_005675c0(const void*);
unsigned char* __cdecl snapshot_model_damage_00567630(int);
void __cdecl restore_model_damage_00567660(int);
void check_model_damage_input();

}
