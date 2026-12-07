#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

using DxgSceneMethods = const void* const*;

#pragma pack(push, 1)
struct DxgSceneVector { float x, y, z; };
struct DxgScenePoint { float x, y, z, w; };
struct DxgScenePoints {
    std::int32_t sample_count, visible_count;
    DxgScenePoint* samples;
    DxgScenePoint* projected;
};
struct DxgSceneEffectRecord {
    DxgSceneMethods methods;
    float parameters[6];
    std::uint8_t enabled;
    std::int32_t mode;
    void* resource;
    char name[64];
    std::uint8_t group_head;
    DxgSceneEffectRecord* group;
    std::uint8_t applied;
    DxgSceneEffectRecord* next;
};
struct DxgSceneEffect {
    DxgSceneMethods methods;
    std::uint8_t settings[33];
    std::uint32_t users;
    DxgSceneVector direction;
    std::uint8_t reverse_draw_order, use_flares, use_glow, mode;
    float intensity, flare_strength, glow_strength, target_intensity;
    std::uint32_t frame_key;
    float frame_age;
    DxgSceneEffectRecord* records;
    std::int32_t record_count;
    DxgSceneEffectRecord* first_record;
    DxgScenePoints points;
    std::uint8_t draw_state, saved_view;
    DxgSceneVector saved_position;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(DxgScenePoint) == 16 && sizeof(DxgScenePoints) == 16), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgSceneEffectRecord) == 0x6f && offsetof(DxgSceneEffectRecord, name) == 0x25 &&
              offsetof(DxgSceneEffectRecord, next) == 0x6b), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgSceneEffect) == 0x7b && offsetof(DxgSceneEffect, users) == 0x25 &&
              offsetof(DxgSceneEffect, flare_strength) == 0x3d && offsetof(DxgSceneEffect, points) == 0x5d &&
              offsetof(DxgSceneEffect, saved_view) == 0x6e), "");

struct DxgSurfacePixel { std::uint8_t blue, green, red, alpha; };
struct DxgSurfacePosition { std::uint32_t column, row; };
struct DxgSurfaceBatch {
    DxgSurfacePixel* colors;
    const DxgSurfacePosition* positions;
    std::int32_t count;
};
struct DxgSurfaceFormat {
    void (__stdcall* read_many)(const std::uint8_t*, std::uint32_t, const DxgSurfaceBatch*);
    void (__stdcall* read_one)(const std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t, DxgSurfacePixel*);
    void (__stdcall* fill_many)(std::uint8_t*, std::uint32_t, const DxgSurfaceBatch*, const DxgSurfacePixel*);
    void (__stdcall* write_many)(std::uint8_t*, std::uint32_t, const DxgSurfaceBatch*);
    void (__stdcall* write_one)(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t, const DxgSurfacePixel*);
};
NR_ASSERT_LAYOUT_32((sizeof(DxgSurfacePixel) == 4 && sizeof(DxgSurfaceBatch) == 12 && sizeof(DxgSurfaceFormat) == 20), "");

const volatile void* __stdcall find_dxg_surface_format_1003a0b0(std::uint32_t);

char* __fastcall dxg_scene_read_effect_line_10039170(void*, void*, char*, std::int32_t*, std::int32_t);
std::uint8_t __fastcall dxg_scene_parse_record_100394d0(DxgSceneEffectRecord*, void*, const char*);
void __fastcall dxg_scene_group_records_10039200(DxgSceneEffect*);

} // namespace nr::graphics
