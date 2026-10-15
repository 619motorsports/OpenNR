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
