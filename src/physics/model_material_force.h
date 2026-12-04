#pragma once
#include <cstdint>
namespace nr::physics {
// Main 00579F10 returns extended ST0. Compile callers with the strict80 x87 profile.
long double __cdecl solve_material_force_00579f10(void*,void*,void*,std::uint32_t,std::uint32_t,float,const void*,const void*,const void*,float,float,std::uint32_t,float,float);
extern const std::uint32_t material_force_cap_006f6614;
}

namespace nr2003::server {
// Server 00579A20 returns extended ST0; use strict80 for a C++ call.
long double __cdecl solve_material_force_00579a20(
    void*, void*, void*, std::uint32_t, std::uint32_t, float,
    const void*, const void*, const void*, float, float, std::uint32_t, float, float);
}
