#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::menus {

struct AudioRoot {
    void** table;
    std::uint32_t references;
    const float* listener;
    float gain;
    float offset;
    std::uint32_t group;
};
NR_ASSERT_LAYOUT_32((sizeof(AudioRoot) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRoot, references) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRoot, listener) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRoot, gain) == 0xC), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioRoot, group) == 0x14), "");
struct AudioRootPool { void* first; void* last; };
struct AudioRootPoolStorage {
    AudioRootPool pool;
    std::uint8_t* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
    AudioRoot entries[8];
};
NR_ASSERT_LAYOUT_32((offsetof(AudioRootPoolStorage, entries) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioRootPoolStorage) == 0xD4), "");
struct AudioBackend;

extern void* const audio_root_table_006f3c40[1];
extern AudioRootPoolStorage audio_root_storage_00acc8b8;
extern AudioRootPool* audio_root_pool_00acc8b0;
extern AudioRoot* audio_root_current_00a6bfe8;
extern std::int32_t audio_channel_count_00a6c1f8;
extern std::uint8_t audio_started_00a6c240;
extern AudioBackend* audio_backend_00a6c244;
extern std::int32_t audio_mode_00a6c24c;
extern std::int32_t audio_requested_mode_00a6c250;

AudioRoot* __cdecl allocate_audio_root_004f33b0(std::uint32_t);
void __cdecl free_audio_root_004f33d0(AudioRoot*, std::uint32_t);
AudioRoot* __fastcall initialize_audio_root_004f3360(AudioRoot*, void*, const float*,
    std::uint32_t, float, float);
void __fastcall dispose_audio_root_004f33a0(AudioRoot*);
AudioRoot* __fastcall destroy_audio_root_004f3810(AudioRoot*, void*, std::uint8_t);
void __fastcall set_audio_root_gain_004f33f0(AudioRoot*, void*, float);
void __fastcall set_audio_root_offset_004f3440(AudioRoot*, void*, float);
void __fastcall update_audio_root_voice_004f34e0(AudioRoot*, void*, void**);
void __fastcall update_audio_root_spatial_voice_004f3530(AudioRoot*, void*, void**);
void __fastcall dispatch_audio_root_voice_004f3470(AudioRoot*, void*, void**);
std::uint32_t __cdecl audio_root_groups_match_004f3c00(std::uint32_t, std::uint32_t);
extern const std::uint32_t audio_percent_scale_006ea4a4;
extern const std::uint32_t audio_direction_power_006f1624;
extern const std::uint64_t audio_pan_scale_006f3c48;
extern const std::uint32_t audio_sound_speed_006f3c50;
extern const std::uint64_t audio_direction_floor_006f3c58;
extern const std::uint64_t audio_direction_scale_006f3c60;
bool check_audio_root_voice();
void __cdecl initialize_audio_root_pool_004f32d0();
void __cdecl bind_audio_root_pool_004f3350();
void __cdecl finalize_audio_root_pool_004f3330();
std::int32_t __cdecl register_audio_root_pool_exit_004f3320();
std::int32_t __cdecl start_audio_root_pool_004f32c0();
void __cdecl start_audio_root_pool_binding_004f3340();
std::uint8_t __cdecl begin_audio_device_004ee810(std::int32_t);
AudioBackend* __cdecl create_audio_backend_004f4c80();
AudioBackend* __cdecl create_audio_backend_004f3ca0();
AudioBackend* __cdecl create_audio_backend_004f4400();
void check_audio_root_pool();

}
