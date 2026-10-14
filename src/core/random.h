#pragma once

#include <cstdint>

namespace nr2003::core {

extern std::uint32_t random_seeds_00f6eae4[2];
extern const std::uint32_t random_scale_006f8b68[2];
extern const std::uint32_t random_normal_scale_006f8b80[2];
extern const std::uint32_t random_acceptance_scale_006f8b78[2];
extern const std::uint32_t random_five_006ed050[2];
extern const std::uint32_t random_negative_four_006f8b70[2];

void __cdecl seed_random_005f5650(std::int32_t, std::uint32_t);
std::int32_t __cdecl random_integer_005f5670(std::uint32_t);
// Original double results occupy ST0. There is no C++ return adapter.
void __cdecl random_uniform_005f56b0(std::uint32_t);
void __cdecl random_normal_005f56e0(std::uint32_t);

}
