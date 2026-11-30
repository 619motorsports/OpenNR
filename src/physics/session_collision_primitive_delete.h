#pragma once
#include <cstdint>

namespace nr2003::physics {
void* __fastcall delete_collision_base_004348e0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_normal_005798a0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_variant_a_005798c0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_variant_b_005798e0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_bounds_00579960(void*,void*,std::uint32_t);

extern const void* const collision_base_table_006ee630[6];
}
