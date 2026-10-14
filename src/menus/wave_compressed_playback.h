#pragma once

#include "wave_compressed.h"
#include "wave_voice.h"

namespace nr2003::menus {

void __fastcall reset_compressed_decoder_004f0ea0(CompressedWaveState*);
void __fastcall seek_compressed_decoder_004f0ed0(CompressedWaveState*, void*, std::uint32_t);
std::uint32_t __fastcall read_compressed_decoder_004f0f10(CompressedWaveState*, void*, void*, std::uint32_t);
std::int32_t __fastcall compressed_voice_length_004f10c0(WaveVoice*);
std::uint32_t __fastcall read_compressed_voice_004f1120(WaveVoice*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall skip_compressed_voice_004f1140(WaveVoice*, void*, std::uint32_t);
void __fastcall seek_compressed_voice_004f11a0(WaveVoice*, void*, float);
float __fastcall compressed_voice_position_004f11e0(WaveVoice*);
void check_compressed_voice_metrics();

std::int32_t __cdecl vorbis_pcm_seek_006befb2(void*, std::int64_t);
std::int32_t __cdecl vorbis_read_006befbe(void*, char*, std::int32_t, std::int32_t,
    std::int32_t, std::int32_t, std::int32_t*);

}
