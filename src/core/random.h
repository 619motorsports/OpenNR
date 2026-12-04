#pragma once

#include <cstdint>

namespace nr2003::core {

extern std::uint32_t random_seeds_00f6eae4[2];
extern const std::uint32_t random_scale_006f8b68[2];
extern const std::uint32_t random_five_006ed050[2];

void __cdecl seed_random_005f5650(std::int32_t, std::uint32_t);
std::int32_t __cdecl random_integer_005f5670(std::uint32_t);
// Original double results occupy ST0. There is no C++ return adapter.
void __cdecl random_uniform_005f56b0(std::uint32_t);
void __cdecl random_normal_005f56e0(std::uint32_t);

void __cdecl seed_server_random_005f5160(std::int32_t, std::uint32_t);
std::int32_t __cdecl server_random_integer_005f5180(std::uint32_t);
double __cdecl server_random_uniform_005f51c0(std::uint32_t);
long double __cdecl server_random_normal_005f51f0(std::uint32_t);

}
