#pragma once
#include "../platform/msvc_alias.h"

#include "audio_root.h"

namespace nr2003::menus {

struct AudioRootNode { AudioRootNode* next; AudioRootNode* previous; AudioRoot* root; };
NR_ASSERT_LAYOUT_32((sizeof(AudioRootNode) == 12), "");
struct AudioRootNodePool {
    AudioRootNode nodes[8];
    AudioRootNode* head;
    AudioRootNode* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
};
NR_ASSERT_LAYOUT_32((offsetof(AudioRootNodePool, head) == 0x60), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRootNodePool, begin) == 0x64), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRootNodePool, bytes) == 0x68), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRootNodePool, stride) == 0x6c), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioRootNodePool) == 112), "");
struct AudioRootList {
    AudioRootNode* next;
    AudioRootNode* previous;
    std::uint32_t count;
    AudioRootNodePool* pool;
};
NR_ASSERT_LAYOUT_32((sizeof(AudioRootList) == 16), "");
extern AudioRootList audio_root_lists_00a6bf88[3];
extern AudioRootNodePool audio_root_node_pool_00fa5cc0;
extern std::uint8_t audio_root_nodes_once_00fa5cac;
extern char audio_root_node_label_00740780[11];

AudioRoot** __fastcall create_audio_root_reference_006c4990(AudioRoot**, void*, const float*,
    std::uint32_t, std::uint32_t, float, float);
AudioRoot** __fastcall initialize_audio_root_reference_004f0060(AudioRoot**, void*, AudioRoot* const*);
void __fastcall release_audio_reference_004c0e30(void*);
void __cdecl register_audio_root_004eeac0(AudioRoot* const*, std::uint32_t);
AudioRootNode* __fastcall allocate_audio_root_node_004effa0(AudioRootNode**, void*,
    std::uint32_t, std::uint32_t, const char*);
void __cdecl initialize_audio_root_lists_004ee3b0();
void __cdecl dispose_audio_root_lists_004ee460();
std::int32_t __cdecl start_audio_root_lists_004ee3a0();
std::int32_t __cdecl register_audio_root_lists_exit_004ee450();
void __cdecl finalize_audio_root_nodes_004f00b0();
bool check_audio_root_registry();

}
