#pragma once
#include <cstdint>

namespace nr2003::core {
struct CollisionLinkDispatchStorage;
}

namespace nr2003::physics {
using CollisionWord = std::uint32_t;
void *__fastcall initialize_collision_normal_00575780(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
void *__fastcall initialize_collision_variant_a_00575810(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
void *__fastcall initialize_collision_variant_b_00575850(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
void *__fastcall initialize_collision_bounds_00577520(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
CollisionWord __fastcall
set_collision_bounds_00577580(void *, void *, CollisionWord, CollisionWord,
                              CollisionWord, CollisionWord, CollisionWord,
                              CollisionWord);
void *__fastcall initialize_collision_link_00577b80(void *, void *, void *,
                                                    void *, const void *,
                                                    CollisionWord);
void *__cdecl take_collision_link_00577c80(CollisionWord unused_size);
void *__cdecl take_collision_query_record_00517c2a(CollisionWord);
void *__cdecl take_collision_query_record_0051715a(CollisionWord);
void *__cdecl take_collision_query_record_005171fa(CollisionWord);
void *__cdecl take_collision_query_record_00517e0a(CollisionWord);
void *__cdecl take_collision_query_record_005173da(CollisionWord);
void *__cdecl take_collision_query_record_005174aa(CollisionWord);
void *__cdecl take_collision_query_record_0051757a(CollisionWord);
void *__cdecl take_collision_query_record_0051764a(CollisionWord);
void *__fastcall initialize_collision_record_00519690(void *, void *,
                                                      CollisionWord);
void *__cdecl initialize_model_reciprocals_005f5fa0(void *, CollisionWord,
                                                    CollisionWord,
                                                    CollisionWord,
                                                    CollisionWord);

std::int32_t __cdecl initialize_collision_pool_storage_00577ae0();
void *__cdecl initialize_collision_pool_00577af0();
std::int32_t __cdecl register_collision_pool_exit_00577b40();
void __cdecl destroy_collision_pool_00577b50();
void __cdecl publish_collision_pool_00577b60();
void __cdecl publish_collision_pool_pointer_00577b70();

extern const void *const collision_normal_table_006f609c[6];
extern const void *const collision_variant_b_table_006f60cc[6];
extern const void *const collision_bounds_table_006f6100[6];

extern const std::uint32_t collision_contact_epsilon_006f49d4;
extern const std::uint32_t collision_contact_epsilon_006f39d4;

extern const core::CollisionLinkDispatchStorage collision_link_table_006f6118;

// Native views only; no enclosing storage extent is claimed.
extern const std::uint8_t collision_variant_a_table_006f60b4[];
extern std::uint8_t collision_link_pool_00d27b10[];
extern std::uint8_t collision_query_pool_00bb3f58[];
extern std::uint8_t collision_query_pool_00bad930[];
extern std::uint8_t collision_query_pool_00bba5ac[];
extern std::uint8_t collision_query_pool_00bc4ba8[];
extern std::uint8_t collision_query_pool_00bc4ba4[];
extern std::uint8_t collision_query_pool_00ba71c0[];
extern std::uint8_t collision_query_pool_00bcf6f4[];
extern std::uint8_t collision_query_pool_00bb3f50[];

extern const void *const server_collision_normal_table_006f509c[6];

// Server 006F50B4: six methods. The solver needs the live evaluator setup.
extern const void *const server_collision_variant_a_table_006f50b4[6];

extern const void *const server_collision_variant_b_table_006f50cc[6];
extern const void *const server_collision_bounds_table_006f5100[6];
extern const void *const server_collision_link_table_006f5118[10];
} // namespace nr2003::physics

namespace nr2003::server {
using CollisionWord = std::uint32_t;
void *__fastcall initialize_collision_normal_00575290(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
void *__fastcall initialize_collision_variant_a_00575320(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
void *__fastcall initialize_collision_variant_b_00575360(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
void *__fastcall initialize_collision_bounds_00577030(
    void *, void *, CollisionWord, CollisionWord, CollisionWord, CollisionWord,
    CollisionWord, CollisionWord, CollisionWord);
CollisionWord __fastcall
set_collision_bounds_00577090(void *, void *, CollisionWord, CollisionWord,
                              CollisionWord, CollisionWord, CollisionWord,
                              CollisionWord);
void *__fastcall initialize_collision_link_00577690(void *, void *, void *,
                                                    void *, const void *,
                                                    CollisionWord);
void *__cdecl take_collision_link_00577790(CollisionWord);
} // namespace nr2003::server
