#pragma once

#include "audio_channel_reconcile.h"
#include "audio_root_registry.h"
#include "audio_backend_dispatch.h"
#include "sound_bank_playback_control.h"

namespace nr2003::menus {

// Unsized native views. Their complete storage owners remain unresolved.
extern std::uint8_t audio_registration_lists_00a6bfb8[];
extern std::uint8_t audio_completed_head_00a6bf80[];
extern std::uint8_t audio_completed_tail_00a6bf84[];
extern std::uint8_t audio_registration_head_00a6c1f0[];
extern std::uint8_t audio_registration_tail_00a6c1f4[];
extern std::uint8_t audio_tick_step_ready_00a6c1fc[];
extern std::uint8_t audio_tick_step_00a6c230[];
extern std::uint8_t audio_poll_buffers_00a6c234[];
extern std::uint8_t audio_current_group_00a6c248[];
extern std::uint8_t audio_spatial_selection_00748429[];
extern const std::uint8_t audio_poll_limit_006ecfd0[];
extern const std::uint8_t audio_voice_duration_sentinel_006f3a2c[];

void __cdecl update_audio_tick_004ef3f0();
void __cdecl process_audio_channels_004eed60(std::int32_t, AudioRoot*);
void __cdecl update_audio_backend_mode_004ef780();
void __cdecl update_audio_channel_mode_004efd30();
void __fastcall retain_audio_voice_reference_00483be0(void**);
void** __fastcall assign_audio_voice_reference_004f0000(void**, void*, void* const*);
void** __fastcall initialize_audio_voice_reference_004effe0(void**, void*, void*);
void __fastcall release_audio_root_reference_004f0080(void**);
void __fastcall retain_audio_root_reference_004f0120(void**);
AudioChannelNode** __fastcall active_audio_list_begin_004efea0(AudioChannelList*, void*, AudioChannelNode**);
AudioChannelNode** __fastcall pending_audio_list_begin_004efeb0(AudioChannelList*, void*, AudioChannelNode**);
AudioChannelNode** __fastcall registered_audio_list_begin_004efec0(AudioChannelList*, void*, AudioChannelNode**);
AudioRootNode** __fastcall registered_audio_root_begin_004eff30(AudioRootList*, void*, AudioRootNode**);
AudioChannelNode* __fastcall initialize_registered_audio_node_004eff40(AudioChannelNode*, void*,
    void* const*, AudioChannelNode*, AudioChannelNode*);
AudioChannelNode** __fastcall insert_registered_audio_voice_004efed0(AudioChannelList*, void*,
    AudioChannelNode**, AudioChannelNode* const*, void* const*);
void __fastcall limit_audio_priority_list_004f3830(AudioChannelList*, void*, std::int32_t);
void __fastcall insert_audio_priority_voice_004f38a0(AudioChannelList*, void*, void* const*);
void __fastcall remove_audio_priority_voice_004f3ab0(AudioChannelList*, void*, void* const*);
void** __fastcall store_audio_priority_cursor_004f3b30(void*, void*, void**);
AudioChannelNode** __fastcall erase_audio_priority_node_004f3b40(AudioChannelList*, void*,
    AudioChannelNode**, AudioChannelNode*);
AudioChannelNode* __fastcall allocate_audio_priority_node_004f3bc0(AudioChannelNodeQueue*, void*,
    std::uint32_t, std::uint32_t, const char*);
void** __fastcall initialize_audio_priority_reference_004f3be0(void**, void*, void* const*);
std::uint32_t __fastcall audio_voice_time_active_004f0810(void*);
void __fastcall advance_audio_voice_time_004f0840(void*, void*, float);
void __fastcall apply_audio_voice_root_004f08a0(void*, void*, AudioRoot* const*);
void __fastcall update_audio_voice_position_004f0980(void*, void*, const float*);
std::uint32_t __fastcall audio_voice_special_004f0a80(void*);
void __cdecl transform_audio_voice_vector_005f6d20(float*, const float*, const float*);

}
