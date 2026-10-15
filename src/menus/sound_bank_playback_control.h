#pragma once

#include "sound_bank_resource.h"
#include "sound_curves.h"

namespace nr2003::menus {

extern const std::uint32_t sound_bank_weight_epsilon_006ea480;
extern std::uint8_t sound_bank_clock_00a6c238[];

std::uint8_t __fastcall evaluate_sound_buffer_curve_004e9ce0(SoundBuffer*, void*, SoundCurvePoint*, float, std::uint32_t);
double __cdecl sound_bank_time_004eebf0();
void __fastcall transition_sound_bank_parent_004f02d0(void*, void*, std::uint32_t, double);
void __fastcall transition_sound_bank_children_004eaea0(SoundBankResource*, void*, std::uint32_t, std::uint32_t);

}
