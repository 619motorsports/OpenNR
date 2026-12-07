#pragma once
#include "../platform/msvc_alias.h"

#include "renderer_texture_descriptor.h"
#include "menus/resource_manager.h"

namespace nr2003::menus {

struct RendererTextureCacheKey {
    char filename[0x100];
    void* image;
};

struct RendererTextureCacheNode {
    ResourceNodeBase base;
    RendererTextureCacheKey key;
};

NR_ASSERT_LAYOUT_32((sizeof(RendererTextureCacheKey) == 0x104), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererTextureCacheKey, image) == 0x100), "");
NR_ASSERT_LAYOUT_32((sizeof(RendererTextureCacheNode) == 0x114), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererTextureCacheNode, key) == 0x10), "");

// These original allocator anchors have no recovered storage extent.
extern std::uint8_t texture_node_allocator_guard_00fae605;
extern std::uint8_t texture_node_allocator_anchor_00fae620;

void* __fastcall copy_texture_cache_key_005e48b0(void*, void*, const void*);
bool __fastcall texture_cache_less_005e49e0(void*, void*, const void*);
void* __cdecl texture_node_allocator_005e4990();
void __cdecl cleanup_texture_node_allocator_005e49c0();
void __fastcall finish_texture_image_005e9f60(void*, void*, std::uint32_t);
void __fastcall clear_texture_image_surfaces_005e92a0(void*);

void check_renderer_texture_cache();

}

namespace nr2003::server {

void* __fastcall texture_cache_end_005e40b0(void* tree, void* edx, void* output);
void* __fastcall texture_cache_key_005e4390(void* output, void* edx, const char* source, void* image_home);
void* __fastcall copy_texture_cache_key_005e43c0(void* output, void* edx, const void* source);
bool __fastcall texture_cache_less_005e44f0(void* key, void* edx, const void* other);
void* __cdecl texture_node_allocator_005e44a0();
void* __fastcall texture_cache_insert_005e4140(void* tree, void* edx, void* output, void* key);

}

