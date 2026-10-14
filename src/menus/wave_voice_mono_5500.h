#pragma once

#include "wave_voice_methods.h"

namespace nr2003::menus {

extern void* const mono_5500_voice_table_006f3b08[13];
void __cdecl free_wave_voice_004f1dc0(WaveVoice*, std::uint32_t);
void __fastcall dispose_mono_5500_voice_004f1d10(WaveVoice*);
WaveVoice* __fastcall clone_mono_5500_voice_004f1d20(WaveVoice*);
WaveVoice* __fastcall destroy_mono_5500_voice_004f2090(WaveVoice*, void*, std::uint8_t);
std::int32_t __fastcall mono_5500_voice_length_004f1de0(WaveVoice*);
std::uint32_t __fastcall read_mono_5500_voice_004f1e00(
    WaveVoice*, void*, std::uint16_t*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_mono_5500_voice_004f1f50(WaveVoice*, void*, std::uint32_t);
void __fastcall seek_mono_5500_voice_004f2010(WaveVoice*, void*, float);
float __fastcall mono_5500_voice_position_004f2050(WaveVoice*);
void check_wave_voice_mono_5500_playback();

}
