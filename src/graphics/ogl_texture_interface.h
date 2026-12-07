#pragma once
#include "../platform/msvc_alias.h"

#include "runtime/rts.h"
#include <cstddef>
#include <cstdint>

namespace nr::graphics {

struct OglRendererStorage;

struct OglTextureKey {
    void** table;
    char* text;
};

struct OglTextureRecord {
    OglTextureKey key;
    void* texture;
};

NR_ASSERT_LAYOUT_32((sizeof(OglTextureKey) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureKey, text) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(OglTextureRecord) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureRecord, texture) == 8), "");

struct OglTextureNode {
    std::uint32_t color;
    OglTextureNode* parent;
    OglTextureNode* left;
    OglTextureNode* right;
    OglTextureRecord record;
};

struct OglTextureCache {
    volatile std::uint32_t count;
    struct {
        volatile std::uint32_t color;
        void* volatile parent;
        OglTextureNode* volatile left;
        OglTextureNode* volatile right;
    } end;
};

NR_ASSERT_LAYOUT_32((sizeof(OglTextureCache) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureCache, end) == 4 && offsetof(OglTextureCache, end.left) == 0xc), "");

struct OglTextureCacheAllocator {
    std::uint8_t bytes[0x1d];
    volatile std::uint8_t exit_registered;
};

NR_ASSERT_LAYOUT_32((sizeof(OglTextureCacheAllocator) == 0x1e), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureCacheAllocator, exit_registered) == 0x1d), "");

NR_ASSERT_LAYOUT_32((sizeof(OglTextureNode) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureNode, parent) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureNode, left) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureNode, right) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(OglTextureNode, record) == 16), "");

extern void* ogl_texture_key_table_10066ee4[1];
extern char ogl_node_label_1006a434[5];

extern void* ogl_renderer_interface_10079e64;
extern OglTextureCache ogl_texture_cache_1016f9f4;
extern OglTextureCache ogl_cup_texture_cache_1016fa08;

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

std::uint32_t __fastcall less_ogl_texture_key_10036a80(void*, void*, const void*);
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
std::uint32_t __cdecl process_ogl_textures_10035f80();
void __fastcall initialize_ogl_draw_state_100133b0(OglRendererStorage*);
void* __fastcall insert_ogl_texture_cache_10036df0(void*, void*, void*, const void*);
const char* __cdecl find_ogl_substring_10059d00(const char*, const char*);
bool __cdecl release_ogl_object_100060a0(void*);
std::uint32_t __fastcall refresh_ogl_texture_10034b90(void*);

// These original anchors remain declarations, without guessed storage extents.
extern std::uint32_t ogl_locale_lcid_1017ab9c;
extern std::int32_t ogl_locale_readers_1019419c;
extern std::int32_t ogl_locale_writers_10194198;
extern std::int32_t ogl_multibyte_width_10072bac;
extern const unsigned short* ogl_character_types_100729a0;
extern OglTextureCacheAllocator ogl_cache_allocator_1018ee40;

void* __cdecl get_ogl_cache_allocator_10037200();
int __cdecl compare_ogl_name_100641f0(const char*, const char*);
int __cdecl lower_ogl_character_1005f889(int);
void __cdecl ogl_shared_exit_callback_10057a30();
int __cdecl register_ogl_exit_callback_100595d3(void (__cdecl*)());

// Real renderer CRT dependencies, not host locale or exit-list replacements.
void __cdecl lock_ogl_locale_1005b7e6(int);
void __cdecl unlock_ogl_locale_1005b847(int);
std::uint32_t __cdecl classify_ogl_character_1005d34b(int, std::uint32_t);
int __cdecl map_ogl_characters_10063234(std::uint32_t, std::uint32_t, const char*, int, void*, int, std::uint32_t, int);
void (__cdecl* __cdecl append_ogl_exit_callback_10059555(void (__cdecl*)()))();

}
