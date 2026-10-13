#pragma once

#include "wave_voice_pool.h"

namespace nr2003::menus {

float __fastcall voice_unit_004ecee0(WaveVoice*);
bool __fastcall voice_false_004ecef0(WaveVoice*);
bool __fastcall voice_true_004ecf00(WaveVoice*);
std::int32_t __fastcall pcm_one_004ee140(WaveVoice*);
std::int32_t __fastcall pcm_one_004ee150(WaveVoice*);
void __fastcall reset_pcm_cursor_004edc60(WaveVoice*);
WaveVoice* __fastcall destroy_voice_base_004ecf10(WaveVoice*, void*, std::uint8_t);
void __fastcall dispose_pcm_voice_004edbd0(WaveVoice*);
WaveVoice* __fastcall destroy_pcm_voice_004ee160(WaveVoice*, void*, std::uint8_t);
void __fastcall dispose_mono_voice_004f2100(WaveVoice*);
WaveVoice* __fastcall destroy_mono_voice_004f2470(WaveVoice*, void*, std::uint8_t);

WaveVoice* __fastcall clone_mono_voice_004f2110(WaveVoice*);
std::int32_t __fastcall mono_voice_length_004f21d0(WaveVoice*);
std::uint32_t __fastcall read_mono_voice_004f21f0(WaveVoice*, void*, std::uint16_t*,
    std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_mono_voice_004f2330(WaveVoice*, void*, std::uint32_t);
void __fastcall seek_mono_voice_004f23f0(WaveVoice*, void*, float);
float __fastcall mono_voice_position_004f2430(WaveVoice*);
void __cdecl pure_call_006c4ac0();
void check_wave_voice_primitives();
void check_wave_voice_mono();

struct CompressedWavePool { void* first; void* last; };
extern CompressedWavePool* compressed_wave_pool_00acc8ac;

}
