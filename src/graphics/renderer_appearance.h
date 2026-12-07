#pragma once
#include "../platform/msvc_alias.h"

#include "renderer_clone_methods.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct RendererAppearance {
    RendererCloneHeader base;
    void* base_texture;
    void* detail_texture;
    void* light_map;
    void* bump_map;
    void* environment_map;
    void* specular_map;
    void* morph_texture;
    double ambient[3];
    double diffuse[3];
    double specular[3];
    double shininess;
    double reflectivity;
    double opacity;
    std::uint32_t unknown_88;
    std::int32_t environment_index;
    float embm_texcoord_scale;
    float embm_normal_scale;
    float embm_luminosity_scale;
    std::uint8_t forced_bumpmap;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(RendererAppearance) == 0x9d), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, base_texture) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, morph_texture) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, ambient) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, diffuse) == 0x40), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, specular) == 0x58), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, opacity) == 0x80), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, unknown_88) == 0x88), "");
NR_ASSERT_LAYOUT_32((offsetof(RendererAppearance, forced_bumpmap) == 0x9c), "");

extern void* appearance_table_006f88e8[6];
extern void* appearance_archive_callback_00f6e3e0;

void* __fastcall initialize_appearance_005ded30(void*);
void __fastcall dispose_appearance_005df040(void*);
void* __fastcall destroy_appearance_005e43b0(void*, void*, std::uint32_t);
void* __cdecl create_appearance_005d8770();
const char* __fastcall appearance_name_005e43a0(void*);
std::uint32_t __fastcall archive_appearance_005e2df0(void*, void*, Archive*);
void __fastcall describe_appearance_005df260(void*, void*, void*);
std::uint32_t __fastcall query_appearance_005df4a0(void*, void*, void*);
void* __fastcall copy_appearance_graph_005df530(void*, void*, void*);
bool __fastcall copy_appearance_data_005df0b0(void*, void*, void*, void*);

void check_renderer_appearance_name();

}
