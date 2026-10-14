#pragma once

#include "runtime/rts.h"
#include <cstddef>
#include <cstdint>

namespace nr::graphics {

struct OglTextureKey {
    void** table;
    char* text;
};

struct OglTextureRecord {
    OglTextureKey key;
    void* texture;
};

static_assert(sizeof(OglTextureKey) == 8);
static_assert(offsetof(OglTextureKey, text) == 4);
static_assert(sizeof(OglTextureRecord) == 12);
static_assert(offsetof(OglTextureRecord, texture) == 8);

struct OglTextureNode {
    std::uint32_t color;
    OglTextureNode* parent;
    OglTextureNode* left;
    OglTextureNode* right;
    OglTextureRecord record;
};

static_assert(sizeof(OglTextureNode) == 0x1c);
static_assert(offsetof(OglTextureNode, parent) == 4);
static_assert(offsetof(OglTextureNode, left) == 8);
static_assert(offsetof(OglTextureNode, right) == 12);
static_assert(offsetof(OglTextureNode, record) == 16);

extern void* ogl_texture_key_table_10066ee4[1];

// These original renderer/cache anchors have no guessed storage definitions.
extern void* ogl_renderer_interface_10079e64;
extern std::uint32_t ogl_texture_cache_1016f9f4;
extern std::uint32_t ogl_texture_cache_sentinel_1016f9f8;
extern void* ogl_texture_cache_root_1016fa00;
extern std::uint32_t ogl_cup_texture_cache_1016fa08;

// Original six-byte native import bridges, not additional recovered body counts.
success __cdecl ogl_mem_allocate_10057d0e(void**, unsigned long);
void __cdecl ogl_mem_free_10057d08(void*);

std::uint32_t __fastcall bind_ogl_texture_100341e0(void*, void*, void**, void*, std::uint32_t);
std::uint32_t __stdcall lookup_ogl_texture_10034430(void**, const char*, std::uint32_t);
void* __fastcall initialize_ogl_texture_key_100369d0(void*);
std::uint32_t __fastcall set_ogl_texture_image_key_100369e0(void*, void*, const void*);
std::uint32_t __fastcall set_ogl_texture_key_10036a00(void*, void*, const char*);
void __fastcall dispose_ogl_texture_key_10036aa0(void*);
void* __fastcall copy_ogl_texture_record_10037100(void*, void*, const void*, const void*);
void* __fastcall destroy_ogl_texture_key_10036ca0(void*, void*, std::uint32_t);

bool __fastcall less_ogl_texture_key_10036a80(void*, void*, const void*);
void* __fastcall copy_ogl_texture_node_record_100371d0(void*, void*, const void*);
void* __fastcall allocate_ogl_texture_node_100063e0(void*, void*, std::uint32_t, std::uint32_t, const char*);
void* __fastcall initialize_ogl_texture_node_10006410(void*);

// Original methods retain their observed stack cleanup.
void* __fastcall copy_ogl_texture_key_10036c70(void*, void*, const void*);
void* __fastcall find_ogl_texture_cache_10036d90(void*, void*, void*, const void*);
void* __fastcall end_ogl_texture_cache_10006140(void*, void*, void*);
void* __fastcall initialize_ogl_texture_object_10036cd0(void*);
std::uint32_t __fastcall populate_ogl_texture_10034610(void*, void*, void*, std::uint32_t);
std::uint32_t __fastcall update_ogl_texture_100347e0(void*, void*, void*, std::uint32_t);
void __cdecl process_ogl_textures_10035f80();
void __fastcall update_ogl_context_100133b0(void*);
void* __fastcall insert_ogl_texture_cache_10036df0(void*, void*, void*, const void*);
const char* __cdecl find_ogl_substring_10059d00(const char*, const char*);
bool __cdecl release_ogl_object_100060a0(void*);
std::uint32_t __fastcall refresh_ogl_texture_10034b90(void*);

// The real singleton owner and locale comparison remain unresolved.
void* __cdecl get_ogl_cache_allocator_10037200();
int __cdecl compare_ogl_name_100641f0(const char*, const char*);

}
