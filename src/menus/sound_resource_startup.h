#pragma once
#include "../platform/msvc_alias.h"

#include "startup_audio.h"

namespace nr2003::menus {

struct ModelSoundSettings {
    float focus_priority{2.0f}, backfire_min_power{0.3f}, backfire_preempt_ratio{1.01f};
    std::uint8_t backfire_focus_only{1}, reserved_0d[3]{};
    float backfire_min_volume{0.05f}, backfire_max_volume{0.08f};
    std::uint8_t reverb_enabled{1}, reserved_19[3]{};
};
NR_ASSERT_LAYOUT_32((sizeof(ModelSoundSettings) == 0x1c &&
              offsetof(ModelSoundSettings, backfire_focus_only) == 0x0c &&
              offsetof(ModelSoundSettings, reverb_enabled) == 0x18), "");
extern ModelSoundSettings model_sound_settings_0074e90c;

#pragma pack(push, 1)
struct SoundResourceDescriptor { char* name; std::uint8_t option; std::uint32_t scale_bits; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SoundResourceDescriptor) == 9), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundResourceDescriptor, scale_bits) == 5), "");
extern const SoundResourceDescriptor sound_resource_descriptors_006f6b28[41];
extern void* sound_resources_00d8c358[41];
extern std::int32_t sound_resource_variant_00d8c3fc;
extern char sound_resource_empty_00d8c400[];
extern char sound_resource_name_007509dc[9];
extern char sound_resource_name_007509e8[8];
extern char sound_resource_name_007509f0[9];
extern char sound_resource_name_007509fc[9];
extern char sound_resource_name_00750a08[9];
extern char sound_resource_name_00750a14[9];
extern char sound_resource_name_00750a20[5];
extern char sound_resource_name_00750a28[5];
extern char sound_resource_name_00750a30[9];
extern char sound_resource_name_00750a3c[7];
extern char sound_resource_name_00750a44[6];
extern char sound_resource_name_00750a4c[9];
extern char sound_resource_name_00750a58[8];
extern char sound_resource_name_00750a60[7];
extern char sound_resource_name_00750a68[7];
extern char sound_resource_name_00750a70[7];
extern char sound_resource_name_00750a78[8];
extern char sound_resource_name_00750a80[9];
extern char sound_resource_name_00750a8c[9];
extern char sound_resource_name_00750a98[6];
extern char sound_resource_name_00750aa0[6];
extern char sound_resource_name_00750aa8[6];
extern char sound_resource_name_00750ab0[6];
extern char sound_resource_name_00750ab8[6];
extern char sound_resource_name_00750ac0[6];
extern char sound_resource_name_00750ac8[6];
extern char sound_resource_name_00750ad0[6];
extern char sound_resource_name_00750ad8[6];
extern char sound_resource_name_00750ae0[7];
extern char sound_resource_name_00750ae8[7];
extern char sound_resource_name_00750af0[7];
extern char sound_resource_name_00750af8[9];
extern char sound_resource_name_00750b04[10];
extern char sound_resource_name_00750b10[10];
extern char sound_resource_name_00750b1c[10];
extern char sound_resource_name_00750b28[13];
extern char sound_resource_name_00750b38[14];
extern char sound_resource_name_00750b48[14];
extern char sound_resource_name_00750b58[14];
extern char sound_resource_name_00750b68[10];
extern char sound_resource_name_00750b90[6];
extern char sound_resource_name_00750b98[5];
extern char sound_resource_name_00750ba0[6];
extern char sound_resource_name_00750ba8[6];
extern char sound_resource_name_00750bb0[6];
extern char sound_resource_name_00750bb8[5];
extern char sound_resource_name_00750bc0[6];
extern char sound_resource_name_00750bc8[6];
extern char sound_resource_name_00750bd0[9];

}
