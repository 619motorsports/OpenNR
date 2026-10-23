#pragma once
#include <cstdint>
namespace nr::physics {
// Main 00579F10 returns an extended value in ST0.
void __cdecl solve_material_force_00579f10(void*,void*,void*,std::uint32_t,std::uint32_t,float,const void*,const void*,const void*,float,float,std::uint32_t,float,float);
extern const std::uint32_t material_force_cap_006f6614;
}
