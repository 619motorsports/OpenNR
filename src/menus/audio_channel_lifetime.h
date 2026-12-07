#pragma once
#include "../platform/msvc_alias.h"

#include "audio_startup.h"

namespace nr2003::menus {

struct AudioChannelNode {
    AudioChannelNode* next;
    AudioChannelNode* previous;
    void* payload;
};
NR_ASSERT_LAYOUT_32((sizeof(AudioChannelNode) == 12), "");
struct AudioChannelNodePool {
    AudioChannelNode nodes[64];
    AudioChannelNode* head;
    AudioChannelNode* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
};
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelNodePool, head) == 0x300), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelNodePool, begin) == 0x304), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelNodePool, bytes) == 0x308), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelNodePool, stride) == 0x30c), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioChannelNodePool) == 784), "");
struct AudioChannelNodeQueue {
    AudioChannelNode* head;
    AudioChannelNode* tail;
    AudioChannelNode* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
};
NR_ASSERT_LAYOUT_32((sizeof(AudioChannelNodeQueue) == 20), "");
struct AudioChannelQueuePool {
    AudioChannelNode nodes[1026];
    AudioChannelNodeQueue queue;
};
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelQueuePool, queue) == 0x3018), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioChannelQueuePool) == 12332), "");
extern AudioChannelNodePool audio_channel_node_pool_00fa2960;
extern AudioChannelQueuePool audio_channel_queue_pool_00fa2c80;
extern std::uint8_t audio_channel_nodes_once_00fa2959;
extern std::uint8_t audio_channel_queue_once_00fa2c70;

std::int32_t __cdecl start_audio_channel_lists_004ee4e0();
void __cdecl initialize_audio_channel_lists_004ee4f0();
std::int32_t __cdecl register_audio_channel_lists_exit_004ee5f0();
void __cdecl dispose_audio_channel_lists_004ee600();
void __cdecl finalize_audio_channel_nodes_004f00a0();
void __cdecl finalize_audio_channel_queue_004f00d0();
void __fastcall initialize_audio_channel_queue_004f00e0(AudioChannelNodeQueue*);
AudioChannelNode* __fastcall previous_audio_channel_node_004efd90(AudioChannelNode*);
void __fastcall release_audio_channel_reference_004f0040(void**);
void __fastcall return_audio_channel_node_004eff70(AudioChannelNodeQueue*, void*, AudioChannelNode*);

}
