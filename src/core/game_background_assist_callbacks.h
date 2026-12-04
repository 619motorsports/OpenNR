#pragma once

#include <cstdint>

namespace nr2003::core {

// Main 00752374 callback column, commands 78–81 in order (flags 0x9201).
void __cdecl apply_braking_assist_005bb100(std::uint32_t payload);
void __cdecl apply_traction_assist_005bb110(std::uint32_t payload);
void __cdecl apply_stability_assist_005bb120(std::uint32_t payload);
void __cdecl apply_steering_assist_005bb130(std::uint32_t payload);

void __cdecl set_braking_assist_00550120(std::uint8_t value);
void __cdecl set_traction_assist_00550170(std::uint8_t value);
void __cdecl set_stability_assist_005501c0(std::uint8_t value);
void __cdecl set_steering_assist_00550210(float percentage);

std::uint8_t __cdecl get_braking_assist_00550130();
std::uint8_t __cdecl get_traction_assist_00550180();
std::uint8_t __cdecl get_stability_assist_005501d0();
float __cdecl get_steering_assist_00550230();

// Main zero-tail aliases; these are applied state, not foreground preferences.
extern volatile std::uint8_t braking_assist_00bf6f04;
extern volatile std::uint8_t traction_assist_00bf6f05;
extern volatile std::uint8_t stability_assist_00bf6f06;
// 00552CD4 / 00552CDE read this directly, independently of the getter's gate.
extern volatile float steering_assist_00bf6f08;

} // namespace nr2003::core
