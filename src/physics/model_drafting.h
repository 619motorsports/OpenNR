#pragma once
#include <cstdint>
namespace nr::physics {
extern const std::uint32_t drafting_table_006f7228[67];
extern const std::uint32_t drafting_bands_006f7334[2];
extern std::uint8_t drafting_samples_00e7d274[12];
void __cdecl update_model_drafting_005afd80(void*);
// Both coefficient and wrap providers return an unrounded value in ST(0).
double __cdecl model_drafting_coefficient_005b0230(std::uint32_t,std::uint32_t);
void __cdecl interpolate_model_drafting_00567818(void*,const void*,std::uint32_t);
}

namespace nr2003::server {
extern const std::uint32_t drafting_table_006f6228[67];
extern const std::uint32_t drafting_bands_006f6334[2];
extern std::uint8_t drafting_samples_00e7c2e4[12];
void __cdecl update_model_drafting_005af890(void*);
// The coefficient returns an unrounded value in ST(0).
double __cdecl model_drafting_coefficient_005afd40(std::uint32_t,std::uint32_t);
void __cdecl interpolate_model_drafting_00567328(void*,const void*,std::uint32_t);
}
