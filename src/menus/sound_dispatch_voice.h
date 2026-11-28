#pragma once

#include "wave_compressed_lifetime.h"

namespace nr2003::menus {

extern void* const callback_voice_table_006f3c0c[];
extern std::uint8_t sound_dispatch_enabled_00732a3a[];
extern std::uint8_t sound_dispatch_source_00732a3c[];
extern std::uint8_t sound_dispatch_state_008a2f60[];
extern std::uint8_t sound_dispatch_voice_008a396c[];
extern std::uint8_t sound_dispatch_running_008a39f4[];

void __cdecl begin_sound_dispatch_00453070();
void __cdecl end_sound_dispatch_00453090();
void __cdecl initialize_sound_dispatch_004530b0();
void __cdecl update_sound_dispatch_004530e0();
void __cdecl dispose_sound_dispatch_00453110();
WaveVoice* __cdecl create_callback_voice_004edb40(std::uint32_t, std::uint32_t, void*, std::uint32_t);
WaveVoice* __fastcall initialize_callback_voice_004f3070(WaveVoice*, void*, std::uint32_t, std::uint32_t, void*);
void __fastcall dispose_callback_voice_004f30b0(WaveVoice*);
WaveVoice* __fastcall clone_callback_voice_004f30e0(WaveVoice*);
void* __fastcall clone_callback_voice_source_004f3180(WaveVoice*, void*, void*);
std::uint32_t __fastcall callback_voice_duration_004f31a0(WaveVoice*);
WaveVoice* __cdecl allocate_callback_voice_004f31f0(std::uint32_t);
void __cdecl free_callback_voice_004f3210(WaveVoice*, std::uint32_t);
std::uint32_t __fastcall read_callback_voice_004f3230(WaveVoice*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall seek_callback_voice_004f3260(WaveVoice*, void*, std::uint32_t);
void __fastcall callback_voice_noop_004f3280(WaveVoice*, void*, std::uint32_t);
float __fastcall callback_voice_zero_004f3290(WaveVoice*);
WaveVoice* __fastcall destroy_callback_voice_004f32a0(WaveVoice*, void*, std::uint8_t);

}

namespace nr2003::server {
void** __fastcall clear_replay_voice_holder_004ecbd0(void**);
void __fastcall release_replay_voice_holder_004ecc70(void**);
void __fastcall set_replay_voice_holder_gain_004ecca0(void**, void*, std::uint32_t);
double __fastcall replay_voice_holder_gain_004eccc0(void**);
void __fastcall set_replay_voice_holder_pitch_004ecce0(void**, void*, std::uint32_t);
void __fastcall set_replay_voice_blend_004f05b0(void*, void*, std::uint32_t);
}
