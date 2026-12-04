#pragma once

#include "audio_channel_lifetime.h"

namespace nr2003::menus {

extern std::uint8_t audio_mark_first_buffer_0074842a;
extern float audio_forced_read_ahead_00748438;

void __cdecl distribute_audio_channel_targets_004efa10();
void __cdecl allocate_audio_channel_buffer_004efaa0();
void __cdecl trim_audio_channel_buffers_004efbb0(std::uint8_t);
void __cdecl reconcile_audio_channel_buffers_004efc90(std::uint8_t);
AudioChannelNode* __fastcall allocate_audio_channel_node_004effc0(AudioChannelNode**, void*,
    std::uint32_t, std::uint32_t, const char*);

}

namespace nr2003::server {

extern menus::AudioChannelRecord audio_channels_00a678f0[256];
extern menus::AudioBackend* audio_backend_00a6b2b4;
extern std::int32_t audio_channel_count_00a6b268;
extern std::int32_t audio_voice_capacity_00a6b2c4;
extern std::int32_t audio_special_channel_00747494;
extern std::int32_t listener_mode_00747498;
extern std::int32_t audio_channel_mode_0074749c;
extern std::uint8_t audio_mark_first_buffer_00747492;
extern float audio_forced_read_ahead_007474a0;

void __cdecl distribute_audio_channel_targets_004ef520();
void __cdecl allocate_audio_channel_buffer_004ef5b0();
void __cdecl trim_audio_channel_buffers_004ef6c0(std::uint8_t includeSpecial);
void __cdecl reconcile_audio_channel_buffers_004ef7a0(std::uint8_t includeSpecial);

}
