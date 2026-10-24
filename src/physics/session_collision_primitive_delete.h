#pragma once
#include <cstdint>

namespace nr2003::physics {
void* __fastcall delete_collision_normal_005798a0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_variant_a_005798c0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_variant_b_005798e0(void*,void*,std::uint32_t);
void* __fastcall delete_collision_bounds_00579960(void*,void*,std::uint32_t);

// Borrowed native base table; no storage extent or ownership is added.
extern const std::uint8_t collision_base_table_006ee630[];
}
