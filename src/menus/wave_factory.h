#pragma once

#include "wave_input.h"

namespace nr2003::menus {

struct WaveVoice;
struct CompressedWaveState;

void* __cdecl create_wave_004ed370(PapyFile*, float, std::int32_t, std::int32_t);
bool __cdecl read_compressed_wave_004edd70(const WaveBuffer*, CompressedWaveState*,
    std::uint16_t*, std::uint32_t*);

WaveVoice* __cdecl allocate_wave_voice_004f2190(std::uint32_t);
WaveVoice* __cdecl allocate_wave_voice_004f1da0(std::uint32_t);
WaveVoice* __cdecl allocate_wave_voice_004f1a60(std::uint32_t);
WaveVoice* __cdecl allocate_wave_voice_004f1710(std::uint32_t);
WaveVoice* __cdecl allocate_wave_voice_004f1370(std::uint32_t);
WaveVoice* __cdecl allocate_wave_voice_004f10e0(std::uint32_t);
WaveVoice* __fastcall initialize_wave_voice_004f20b0(WaveVoice*, void*, float, WaveBuffer, std::int32_t);
WaveVoice* __fastcall initialize_wave_voice_004f1cc0(WaveVoice*, void*, float, WaveBuffer, std::int32_t);
WaveVoice* __fastcall initialize_wave_voice_004f1980(WaveVoice*, void*, float, WaveBuffer, std::int32_t);
WaveVoice* __fastcall initialize_wave_voice_004f1600(WaveVoice*, void*, float, WaveBuffer, std::int32_t);
WaveVoice* __fastcall initialize_wave_voice_004f1260(WaveVoice*, void*, float, WaveBuffer, std::int32_t);
WaveVoice* __fastcall initialize_compressed_voice_004f0fa0(WaveVoice*, void*, float,
    std::int32_t, CompressedWaveState*);
CompressedWaveState* __cdecl allocate_compressed_state_004f0d80(std::uint32_t);
CompressedWaveState* __fastcall initialize_compressed_state_004f0d60(CompressedWaveState*);
void __cdecl free_compressed_state_004f0da0(CompressedWaveState*, std::uint32_t);
bool __fastcall decode_compressed_wave_004f0dc0(CompressedWaveState*, void*, WaveBuffer,
    std::uint16_t*, std::uint32_t*);
void __fastcall close_compressed_wave_004f0ef0(CompressedWaveState*);
void __cdecl mem_free_005cfccc(void*);

}

namespace nr2003::server {

void* __cdecl create_sound_sample_from_file_004ece80(::PapyFile*, float, std::int32_t, std::int32_t);
bool __cdecl read_compressed_wave_004ed880(const menus::WaveBuffer*, menus::CompressedWaveState*,
    std::uint16_t*, std::uint32_t*);
menus::WaveVoice* __fastcall initialize_compressed_voice_004f0ab0(menus::WaveVoice*, void*, float,
    std::int32_t, menus::CompressedWaveState*);

menus::WaveVoice* __fastcall initialize_wave_voice_004f0d70(menus::WaveVoice*, void*, float, menus::WaveBuffer, std::int32_t);
menus::WaveVoice* __fastcall initialize_wave_voice_004f1110(menus::WaveVoice*, void*, float, menus::WaveBuffer, std::int32_t);
menus::WaveVoice* __fastcall initialize_wave_voice_004f1490(menus::WaveVoice*, void*, float, menus::WaveBuffer, std::int32_t);
menus::WaveVoice* __fastcall initialize_wave_voice_004f17d0(menus::WaveVoice*, void*, float, menus::WaveBuffer, std::int32_t);
menus::WaveVoice* __fastcall initialize_wave_voice_004f1bc0(menus::WaveVoice*, void*, float, menus::WaveBuffer, std::int32_t);

}
