#pragma once

#include "audio_channel_lifetime.h"

namespace nr2003::menus {

struct AudioRegistrationNodePool {
    AudioChannelNode nodes[1024];
    AudioChannelNode* head;
    AudioChannelNode* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
};
static_assert(offsetof(AudioRegistrationNodePool, head) == 0x3000);
static_assert(offsetof(AudioRegistrationNodePool, begin) == 0x3004);
static_assert(offsetof(AudioRegistrationNodePool, bytes) == 0x3008);
static_assert(offsetof(AudioRegistrationNodePool, stride) == 0x300c);
static_assert(sizeof(AudioRegistrationNodePool) == 0x3010);
struct AudioReferenceRingNode { void* payload; AudioReferenceRingNode* next; };
static_assert(offsetof(AudioReferenceRingNode, next) == 4);
static_assert(sizeof(AudioReferenceRingNode) == 8);

extern AudioChannelList audio_registration_lists_00a6bfb8[3];
extern AudioRegistrationNodePool audio_registration_node_pool_00fa5d40;
extern std::uint8_t audio_registration_nodes_once_00fa5d30;
extern AudioReferenceRingNode audio_registration_ring_00a6bff0[64];
extern AudioReferenceRingNode audio_completed_ring_00a6bd80[64];
extern AudioReferenceRingNode* audio_completed_head_00a6bf80;
extern AudioReferenceRingNode* audio_completed_tail_00a6bf84;
extern AudioReferenceRingNode* audio_registration_head_00a6c1f0;
extern AudioReferenceRingNode* audio_registration_tail_00a6c1f4;

std::int32_t __cdecl start_audio_registration_lists_004ee260();
void __cdecl initialize_audio_registration_lists_004ee270();
std::int32_t __cdecl register_audio_registration_lists_exit_004ee310();
void __cdecl dispose_audio_registration_lists_004ee320();
void __cdecl finalize_audio_registration_nodes_004f00c0();
std::int32_t __cdecl start_audio_registration_ring_004ee6d0();
void __cdecl initialize_audio_registration_ring_004ee6e0();
std::int32_t __cdecl register_audio_registration_ring_exit_004ee730();
void __cdecl dispose_audio_registration_ring_004ee740();
std::int32_t __cdecl start_audio_completed_ring_004ee770();
void __cdecl initialize_audio_completed_ring_004ee780();
std::int32_t __cdecl register_audio_completed_ring_exit_004ee7d0();
void __cdecl dispose_audio_completed_ring_004ee7e0();

}
