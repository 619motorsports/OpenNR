#pragma once
#include "../platform/msvc_alias.h"

#include "renderer_clone_methods.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct RendererTextureDescriptor {
    RendererCloneHeader base;
    void* image;
    char* filename;
    std::uint8_t flag_14;
    std::uint8_t flag_15;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(RendererTextureDescriptor) == 0x16), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererTextureDescriptor, image) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererTextureDescriptor, filename) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererTextureDescriptor, flag_14) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererTextureDescriptor, flag_15) == 0x15), "");

extern void* texture_descriptor_table_006f88c8[8];
extern const char texture_descriptor_name_text[];

extern void* texture_image_table_006f85d8[1];

struct ResourceTree;
extern ResourceTree texture_cache_state_00f6e468;

void* __fastcall initialize_texture_descriptor_005deac0(void*);
void __fastcall dispose_texture_descriptor_005deb50(void*);
void* __fastcall destroy_texture_descriptor_005e4370(void*, void*, std::uint32_t);
void* __cdecl create_texture_descriptor_005d8700();
std::uint32_t __fastcall set_texture_filename_005deae0(void*, void*, const char*);
const char* __fastcall texture_descriptor_name_005e4360(void*);
std::uint32_t __fastcall archive_texture_descriptor_005e29e0(void*, void*, Archive*);
void* __fastcall copy_texture_graph_005dece0(void*, void*, void*);
std::uint8_t __fastcall copy_texture_data_005deba0(void*, void*, void*, void*);
std::uint32_t __fastcall load_texture_descriptor_005e2b30(void*, void*, std::uint32_t, std::uint32_t);

// These declarations preserve the original register and stack arguments.
struct PapyFile;
char* __cdecl read_texture_header_005e9740(PapyFile*, const char*, std::uint32_t);
std::uint32_t __fastcall read_texture_image_005e9a00(void*, void*, PapyFile*, const char*, std::uint32_t);
std::uint32_t __fastcall load_texture_image_005ea190(void*, void*, const char*, PapyFile*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall finish_texture_image_005e9f60(void*, void*, std::uint32_t);
void* __fastcall texture_cache_end_005e45a0(void*, void*, void*);
void* __fastcall texture_cache_find_005e45b0(void*, void*, void*, const char*);
void* __fastcall texture_cache_key_005e4880(void*, void*, const char*, void*);
void* __fastcall texture_cache_insert_005e4630(void*, void*, void*, void*);

void check_renderer_texture_descriptor_name();

}

namespace nr2003::server {
extern void* texture_descriptor_table_006f78c8[8];
void* __fastcall initialize_texture_descriptor_005de5d0(void*);
void __fastcall dispose_texture_descriptor_005de660(void*);
void* __fastcall destroy_texture_descriptor_005e3e80(void*, void*, std::uint32_t);
void* __cdecl create_texture_descriptor_005d8210();
std::uint32_t __fastcall set_texture_filename_005de5f0(void*, void*, const char*);
const char* __fastcall texture_descriptor_name_005e3e70(void*);
std::uint32_t __fastcall archive_texture_descriptor_005e24f0(void*, void*, Archive*);
void* __fastcall copy_texture_graph_005de7f0(void*, void*, void*);
std::uint8_t __fastcall copy_texture_data_005de6b0(void*, void*, void*, void*);
std::uint32_t __fastcall load_texture_descriptor_005e2640(void*, void*, std::uint32_t, std::uint32_t);
}

