#pragma once

#include <cstdint>

namespace nr::physics {

extern float tire_damage_condition_0074bc1c[4];
extern std::uint32_t tire_damage_state_0074bc2c[4];
extern float suspension_damage_condition_0074bc3c[4];
extern std::uint32_t suspension_damage_state_0074bc4c[4];

void __fastcall apply_damage_conditions_0052e270(void* car, void*, std::uint32_t argument,
                                                const void* damage);
void check_damage_condition_input();

}

namespace nr2003::server {
void store_auxiliary_damage_channel(void* damage, unsigned index, float value);
void __fastcall apply_damage_conditions_0052dd80(void* car, void*, std::uint32_t argument,
                                                const void* damage);
}
