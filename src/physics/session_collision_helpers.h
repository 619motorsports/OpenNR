#pragma once
#include <cstdint>

namespace nr2003::physics {
using CollisionWord=std::uint32_t;
void* __fastcall initialize_collision_normal_00575780(void*,void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord);
void* __fastcall initialize_collision_variant_a_00575810(void*,void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord);
void* __fastcall initialize_collision_variant_b_00575850(void*,void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord);
void* __fastcall initialize_collision_bounds_00577520(void*,void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord);
CollisionWord __fastcall set_collision_bounds_00577580(void*,void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord,CollisionWord);
void* __fastcall initialize_collision_link_00577b80(void*,void*,void*,void*,const void*,CollisionWord);
void* __cdecl take_collision_link_00577c80(CollisionWord unused_size);
void* __cdecl initialize_model_reciprocals_005f5fa0(void*,CollisionWord,CollisionWord,CollisionWord,CollisionWord);

std::int32_t __cdecl initialize_collision_pool_storage_00577ae0();
void* __cdecl initialize_collision_pool_00577af0();
std::int32_t __cdecl register_collision_pool_exit_00577b40();
void __cdecl destroy_collision_pool_00577b50();
void __cdecl publish_collision_pool_00577b60();
void __cdecl publish_collision_pool_pointer_00577b70();

// Native views only; no enclosing storage extent is claimed.
extern const std::uint8_t collision_normal_table_006f609c[];
extern const std::uint8_t collision_variant_a_table_006f60b4[];
extern const std::uint8_t collision_variant_b_table_006f60cc[];
extern const std::uint8_t collision_bounds_table_006f6100[];
extern const std::uint8_t collision_link_table_006f6118[];
extern std::uint8_t collision_link_pool_00d27b10[];
}
