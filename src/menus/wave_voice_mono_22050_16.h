#pragma once

#include "wave_voice_methods.h"

namespace nr2003::menus {

extern void* mono_22050_16_voice_table_006f3aa0[13];
void __cdecl free_wave_voice_004f1730(WaveVoice*, std::uint32_t);
void __fastcall dispose_mono_22050_16_voice_004f1650(WaveVoice*);
WaveVoice* __fastcall destroy_mono_22050_16_voice_004f1960(WaveVoice*, void*, std::uint8_t);
std::int32_t __fastcall mono_22050_16_voice_length_004f16e0(WaveVoice*);
void check_wave_voice_mono_22050_16_length();
void check_wave_voice_mono_22050_16_playback();

// Original table methods retain their actual register and stack arguments.
WaveVoice* __fastcall clone_mono_22050_16_voice_004f1660(WaveVoice*);
std::uint32_t __fastcall read_mono_22050_16_voice_004f1750(
    WaveVoice*, void*, std::uint16_t*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_mono_22050_16_voice_004f1850(WaveVoice*, void*, std::uint32_t);
void __fastcall seek_mono_22050_16_voice_004f18e0(WaveVoice*, void*, float);
float __fastcall mono_22050_16_voice_position_004f1920(WaveVoice*);

}
