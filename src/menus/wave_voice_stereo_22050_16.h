#pragma once

#include "wave_voice_methods.h"

namespace nr2003::menus {

extern void* const stereo_22050_16_voice_table_006f3a6c[];
void __fastcall dispose_stereo_22050_16_voice_004f12b0(WaveVoice*);
WaveVoice* __fastcall clone_stereo_22050_16_voice_004f12c0(WaveVoice*);
std::int32_t __fastcall stereo_22050_16_voice_length_004f1340(WaveVoice*);
void __cdecl free_wave_voice_004f1390(WaveVoice*, std::uint32_t);
std::uint32_t __fastcall read_stereo_22050_16_voice_004f13b0(
    WaveVoice*, void*, std::uint32_t*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_stereo_22050_16_voice_004f14c0(WaveVoice*, void*, std::uint32_t);
void __fastcall seek_stereo_22050_16_voice_004f1550(WaveVoice*, void*, float);
float __fastcall stereo_22050_16_voice_position_004f1590(WaveVoice*);
std::uint8_t __fastcall stereo_22050_16_voice_format_004f15d0(WaveVoice*);
WaveVoice* __fastcall destroy_stereo_22050_16_voice_004f15e0(WaveVoice*, void*, std::uint8_t);

}
