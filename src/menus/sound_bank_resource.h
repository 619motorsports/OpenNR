#pragma once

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
static_assert(sizeof(SoundBankBucket) == 0x44);
static_assert(sizeof(SoundBankChannel) == 13);
static_assert(sizeof(SoundBankResource) == 0x7C4);
static_assert(offsetof(SoundBankResource, parent) == 0x14);
static_assert(offsetof(SoundBankResource, bank) == 0x28);
static_assert(offsetof(SoundBankResource, key) == 0x2C);
static_assert(offsetof(SoundBankResource, routed) == 0x30);
static_assert(offsetof(SoundBankResource, special) == 0x250);
static_assert(offsetof(SoundBankResource, channels) == 0x470);
static_assert(offsetof(SoundBankResource, voices) == 0x610);
static_assert(offsetof(SoundBankResource, pending) == 0x690);
static_assert(offsetof(SoundBankResource, values_790) == 0x790);
static_assert(offsetof(SoundBankResource, values_7a0) == 0x7A0);
static_assert(offsetof(SoundBankResource, owns_parent) == 0x7C0);
static_assert(offsetof(SoundBankResource, flag) == 0x7C3);

extern void* sound_bank_base_table_006f38fc[];
extern void* sound_bank_zero_table_006f396c[];
extern void* sound_bank_one_table_006f39b0[];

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

}
