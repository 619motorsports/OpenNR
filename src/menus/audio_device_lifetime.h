#pragma once

#include "audio_tick.h"

namespace nr2003::menus {

std::uint8_t __cdecl audio_device_started_004ee910();
void __cdecl end_audio_device_004ee920();
void __cdecl register_audio_voice_004eeb20(void* const*, std::uint32_t);
void __cdecl prune_registered_audio_voices_004eec20();
void __cdecl drain_completed_audio_ring_004ef680();
std::uint32_t __cdecl audio_queues_pending_004ef720();
AudioChannelNode** __fastcall erase_registered_audio_node_004efda0(AudioChannelList*, void*,
    AudioChannelNode**, AudioChannelNode*);
AudioRootNode** __fastcall erase_registered_audio_root_004efe20(AudioRootList*, void*,
    AudioRootNode**, AudioRootNode*);
AudioChannelNode* __fastcall allocate_registered_audio_node_004eff80(AudioChannelNode**, void*,
    std::uint32_t, std::uint32_t, const char*);
std::int32_t __cdecl start_current_audio_root_004ee210();
void __cdecl initialize_current_audio_root_004ee220();
std::int32_t __cdecl register_current_audio_root_exit_004ee230();
void __cdecl dispose_current_audio_root_004ee240();

}
