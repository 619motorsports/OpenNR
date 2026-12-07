#pragma once
#include "../platform/msvc_alias.h"

#include "sound_bank_layout.h"
#include "sound_bank_pool.h"
#include "startup_audio.h"
#include "wave_voice.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct SoundBankBucket {
    SoundSample* samples[16];
    volatile std::uint32_t count;
};
struct SoundBankChannel {
    volatile std::uint32_t first_gain;
    volatile std::uint32_t index;
    volatile std::uint32_t second_gain;
    volatile std::uint8_t enabled;
};
struct SoundBankPending { std::uint32_t unknown; void* volatile state; };
struct SoundBankResource {
    void** volatile table;
    std::uint32_t argument_04;
    float scale;
    float root_scale;
    std::uint32_t unknown_10;
    void* volatile parent;
    std::uint8_t unknown_18[16];
    SoundBank* volatile bank;
    volatile std::uint32_t key;
    SoundBankBucket routed[2][2][2];
    SoundBankBucket special[2][2][2];
    SoundBankChannel channels[32];
    WaveVoice* volatile voices[32];
    SoundBankPending pending[32];
    volatile std::uint32_t values_790[4];
    volatile std::uint32_t values_7a0[8];
    volatile std::uint8_t owns_parent;
    std::uint8_t unknown_7c1;
    volatile std::uint8_t enabled;
    volatile std::uint8_t flag;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(SoundBankBucket) == 0x44), "");
NR_ASSERT_LAYOUT_32((sizeof(SoundBankChannel) == 13), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankPending, state) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(SoundBankResource) == 0x7C4), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, parent) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, bank) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, key) == 0x2C), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, routed) == 0x30), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, special) == 0x250), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, channels) == 0x470), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, voices) == 0x610), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, pending) == 0x690), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, values_790) == 0x790), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, values_7a0) == 0x7A0), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, owns_parent) == 0x7C0), "");
NR_ASSERT_LAYOUT_32((offsetof(SoundBankResource, flag) == 0x7C3), "");

extern void* sound_bank_base_table_006f38fc[15];
extern void* sound_bank_zero_table_006f396c[15];
extern void* sound_bank_one_table_006f39b0[15];

SoundBankResource* __fastcall initialize_sound_bank_base_004ea810(SoundBankResource*, void*, SoundBank*);
void __fastcall destroy_sound_bank_resource_004ea920(SoundBankResource*, void*);
SoundBankResource* __fastcall initialize_sound_bank_zero_004ec2b0(SoundBankResource*, void*, SoundBank*, std::uint32_t);
SoundBankResource* __fastcall initialize_sound_bank_one_004ecc20(SoundBankResource*, void*, SoundBank*, std::uint32_t);
SoundBankResource* __fastcall delete_sound_bank_base_004eceb0(SoundBankResource*, void*, std::uint8_t);
SoundBankResource* __fastcall delete_sound_bank_zero_004ecf30(SoundBankResource*, void*, std::uint8_t);
SoundBankResource* __fastcall delete_sound_bank_one_004ecf60(SoundBankResource*, void*, std::uint8_t);
void __fastcall unlink_sound_bank_resource_004f0270(void*, void*, SoundBankResource*);
std::uint32_t __stdcall classify_sound_bank_route_004ec250(SoundSample*, std::int32_t, std::int32_t);
std::uint32_t __fastcall finish_sound_bank_base_004ec2a0(SoundBankResource*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, float*);
float __fastcall sound_bank_unit_scale_004ecea0(SoundBankResource*, void*);

void __fastcall reset_sound_bank_children_004eb160(SoundBankResource*, void*);
std::uint32_t __fastcall sound_bank_sentinel_004eb190(SoundBankResource*, void*);
void __fastcall select_sound_bank_buckets_004eb1a0(SoundBankResource*, void*);
std::uint8_t __fastcall sound_bank_active_004eb470(SoundBankResource*, void*);
std::uint8_t __fastcall sound_bank_enabled_004eb4c0(SoundBankResource*, void*);
void __fastcall forward_sound_bank_value_004ec020(SoundBankResource*, void*, std::uint32_t);
float __fastcall sound_bank_child_metric_004ec170(SoundBankResource*, void*);
SoundBankResource* __fastcall clone_sound_bank_zero_004ecc00(SoundBankResource*, void*);
long double __fastcall sound_bank_zero_rate_004ecb70(SoundBankResource*, void*);
long double __fastcall sound_bank_zero_blend_004ecba0(SoundBankResource*, void*);
float __fastcall sound_bank_zero_metric_004ec610(SoundBankResource*, void*);
SoundBankResource* __fastcall clone_sound_bank_one_004ece80(SoundBankResource*, void*);
long double __fastcall sound_bank_one_rate_004ecdb0(SoundBankResource*, void*);
long double __fastcall sound_bank_one_blend_004ecde0(SoundBankResource*, void*);
long double __fastcall sound_bank_parent_metric_004f03d0(void*, void*);

float __fastcall update_sound_bank_weights_004eb260(SoundBankResource*, void*);
std::uint32_t __fastcall finish_sound_bank_voice_004ebe10(SoundBankResource*, void*, std::uint32_t);
std::uint32_t __fastcall process_sound_bank_zero_004ec530(SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall render_sound_bank_zero_004ec640(SoundBankResource*, void*, void*, std::uint32_t,
    std::uint32_t, float, std::uint32_t, float*);
std::uint32_t __fastcall process_sound_bank_one_004ecd60(SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);

}

namespace nr2003::server {

extern void* sound_bank_base_table_006f28fc[15];
extern void* sound_bank_zero_table_006f296c[15];
extern void* sound_bank_one_table_006f29b0[15];

void __fastcall reset_sound_bank_children_004eac70(menus::SoundBankResource*, void*);
std::uint32_t __fastcall sound_bank_sentinel_004eaca0(menus::SoundBankResource*, void*);
void __fastcall select_sound_bank_buckets_004eacb0(menus::SoundBankResource*, void*);
std::uint8_t __fastcall sound_bank_active_004eaf80(menus::SoundBankResource*, void*);
std::uint8_t __fastcall sound_bank_enabled_004eafd0(menus::SoundBankResource*, void*);
void __fastcall forward_sound_bank_value_004ebb30(menus::SoundBankResource*, void*, std::uint32_t);
std::uint32_t __stdcall classify_sound_bank_route_004ebd60(menus::SoundSample*, std::int32_t, std::int32_t);
std::uint32_t __fastcall finish_sound_bank_base_004ebdb0(menus::SoundBankResource*, void*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, float*);
float __fastcall sound_bank_unit_scale_004ec9b0(menus::SoundBankResource*, void*);
float __fastcall sound_bank_child_metric_004ebc80(menus::SoundBankResource*, void*);
float __fastcall sound_bank_zero_metric_004ec120(menus::SoundBankResource*, void*);
long double __fastcall sound_bank_zero_rate_004ec680(menus::SoundBankResource*, void*);
long double __fastcall sound_bank_zero_blend_004ec6b0(menus::SoundBankResource*, void*);
long double __fastcall sound_bank_one_rate_004ec8c0(menus::SoundBankResource*, void*);
long double __fastcall sound_bank_one_blend_004ec8f0(menus::SoundBankResource*, void*);
long double __fastcall sound_bank_parent_metric_004efee0(void*, void*);
std::uint32_t __fastcall process_sound_bank_zero_004ec040(menus::SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall process_sound_bank_one_004ec870(menus::SoundBankResource*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall finish_sound_bank_voice_004eb920(menus::SoundBankResource*, void*, std::uint32_t);
float __fastcall update_sound_bank_weights_004ead70(menus::SoundBankResource*, void*);
std::uint32_t __fastcall render_sound_bank_zero_004ec150(menus::SoundBankResource*, void*, void*, std::uint32_t,
    std::uint32_t, float, std::uint32_t, float*);
menus::SoundBankResource* __fastcall clone_sound_bank_zero_004ec710(menus::SoundBankResource*, void*);
menus::SoundBankResource* __fastcall clone_sound_bank_one_004ec990(menus::SoundBankResource*, void*);
menus::SoundBankResource* __fastcall delete_sound_bank_base_004ec9c0(menus::SoundBankResource*, void*, std::uint8_t);
menus::SoundBankResource* __fastcall delete_sound_bank_zero_004eca40(menus::SoundBankResource*, void*, std::uint8_t);
menus::SoundBankResource* __fastcall delete_sound_bank_one_004eca70(menus::SoundBankResource*, void*, std::uint8_t);
void __fastcall unlink_sound_bank_resource_004efd80(void*, void*, menus::SoundBankResource*);

}
