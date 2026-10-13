#pragma once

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

static_assert(sizeof(RendererTextureCacheKey) == 0x104);
static_assert(offsetof(RendererTextureCacheKey, image) == 0x100);
static_assert(sizeof(RendererTextureCacheNode) == 0x114);
static_assert(offsetof(RendererTextureCacheNode, key) == 0x10);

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

