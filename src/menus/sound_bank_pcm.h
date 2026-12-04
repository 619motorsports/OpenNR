#pragma once

#include "sound_bank_playback_control.h"

extern "C" __declspec(dllimport) std::uint8_t __cdecl mmxOk();

namespace nr2003::core {
extern const std::uint8_t controller_step_constant_006ea504[];
}

namespace nr2003::menus {

extern const std::uint8_t sound_bank_mix_threshold_006ef6d8[8];

std::uint32_t __fastcall mix_sound_bank_primary_004eb4d0(SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall mix_sound_bank_zero_phase_004ec8d0(SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall mix_sound_bank_one_phase_004ec970(SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
void __cdecl copy_sound_pcm_004eb960(void*, const void*, std::uint32_t, float);
void __cdecl copy_sound_pcm_stereo_mono_004eba10(void*, const void*, std::uint32_t, float);
void __cdecl copy_sound_pcm_mono_stereo_004ebae0(void*, const void*, std::uint32_t, float);
void __cdecl add_sound_pcm_004ebb30(void*, const void*, std::uint32_t, float);
void __cdecl add_sound_pcm_stereo_mono_004ebc40(void*, const void*, std::uint32_t, float);
void __cdecl add_sound_pcm_mono_stereo_004ebdc0(void*, const void*, std::uint32_t, float);
std::uint8_t __cdecl sound_mmx_available_005cfea6();

}

namespace nr2003::server {

std::uint32_t __fastcall mix_sound_bank_primary_004eafe0(menus::SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall mix_sound_bank_zero_phase_004ec3e0(menus::SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall mix_sound_bank_one_phase_004ec480(menus::SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);

void __cdecl copy_sound_pcm_004eb470(void*, const void*, std::uint32_t, float);
void __cdecl copy_sound_pcm_stereo_mono_004eb520(void*, const void*, std::uint32_t, float);
void __cdecl copy_sound_pcm_mono_stereo_004eb5f0(void*, const void*, std::uint32_t, float);
void __cdecl add_sound_pcm_004eb640(void*, const void*, std::uint32_t, float);
void __cdecl add_sound_pcm_stereo_mono_004eb750(void*, const void*, std::uint32_t, float);
void __cdecl add_sound_pcm_mono_stereo_004eb8d0(void*, const void*, std::uint32_t, float);
std::uint8_t __cdecl sound_mmx_available_005cf9b6();

}
