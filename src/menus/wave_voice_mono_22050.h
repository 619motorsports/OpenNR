#pragma once

#include "wave_voice_methods.h"

namespace nr2003::menus {

extern void* mono_22050_voice_table_006f3ad4[13];
void __cdecl free_wave_voice_004f1a80(WaveVoice*, std::uint32_t);
void __fastcall dispose_mono_22050_voice_004f19d0(WaveVoice*);
WaveVoice* __fastcall destroy_mono_22050_voice_004f1ca0(WaveVoice*, void*, std::uint8_t);
std::int32_t __fastcall mono_22050_voice_length_004f1aa0(WaveVoice*);
void check_wave_voice_mono_22050_length();
void check_wave_voice_mono_22050_playback();

// Original methods retain the ECX object receiver and stack arguments.
WaveVoice* __fastcall clone_mono_22050_voice_004f19e0(WaveVoice*);
std::uint32_t __fastcall read_mono_22050_voice_004f1ac0(
    WaveVoice*, void*, std::uint16_t*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_mono_22050_voice_004f1ba0(WaveVoice*, void*, std::uint32_t);
void __fastcall seek_mono_22050_voice_004f1c20(WaveVoice*, void*, float);
float __fastcall mono_22050_voice_position_004f1c60(WaveVoice*);

}
