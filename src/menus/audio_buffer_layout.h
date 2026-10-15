#pragma once

#include "audio_backend_dispatch.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct AudioBuffer {
    void** table;
    void* voice;
    float volume;
    float rate;
    float actual_rate;
    float pan;
    float blend;
    std::uint8_t flag_1c;
    std::uint8_t flag_1d;
    std::uint8_t looping;
    float gain;
    std::uint32_t mode;
    IDirectSoundBuffer* native;
    IDirectSound3DBuffer* spatial;
    IDirectSound* device;
    std::uint32_t bytes;
    std::uint32_t cursor;
    std::uint8_t flag_3b;
    std::uint32_t ticks;
    std::uint32_t value_40;
    std::uint32_t value_44;
    std::uint16_t channels;
    IUnknown* property;
    std::uint8_t flag_4e;
};
#pragma pack(pop)
static_assert(sizeof(AudioBuffer) == 79);
static_assert(offsetof(AudioBuffer, gain) == 0x1f);
static_assert(offsetof(AudioBuffer, native) == 0x27);
static_assert(offsetof(AudioBuffer, spatial) == 0x2b);
static_assert(offsetof(AudioBuffer, device) == 0x2f);
static_assert(offsetof(AudioBuffer, bytes) == 0x33);
static_assert(offsetof(AudioBuffer, ticks) == 0x3c);
static_assert(offsetof(AudioBuffer, channels) == 0x48);
static_assert(offsetof(AudioBuffer, property) == 0x4a);
static_assert(offsetof(AudioBuffer, flag_4e) == 0x4e);

struct AudioBufferPool {
    void* first;
    void* last;
    std::uint8_t* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
    AudioBuffer entries[64];
};
static_assert(offsetof(AudioBufferPool, entries) == 20);
static_assert(sizeof(AudioBufferPool) == 5076);
extern AudioBufferPool audio_buffer_storage_00f9ddf8;
extern AudioBufferPool* audio_buffer_pool_00f9ddf0;
extern void* const backend_two_buffer_table_006f3c88[19];
extern void* const native_audio_buffer_table_006ff9d0[19];
extern void* const audio_buffer_base_table_006ffa20[19];
extern const GUID spatial_buffer_iid_006fb1f0;

void* __fastcall initialize_audio_buffer_base_006c45f0(void*, void*, std::uint32_t, std::uint8_t);
void* __fastcall initialize_native_audio_buffer_006c3ee0(void*, void*, IDirectSound*,
    std::uint32_t, std::uint8_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint8_t);
void __fastcall open_native_audio_buffer_006c3ca0(void*, void*, std::uint8_t, std::uint8_t);
void __fastcall dispose_native_audio_buffer_006c3f60(void*);
void __fastcall dispose_audio_buffer_base_006c4630(void*);
void* __fastcall destroy_backend_two_buffer_004f4360(void*, void*, std::uint8_t);
void* __fastcall destroy_native_audio_buffer_006c45d0(void*, void*, std::uint8_t);
void* __fastcall destroy_audio_buffer_base_006c4960(void*, void*, std::uint8_t);
void __cdecl free_backend_two_buffer_004f42d0(void*, std::uint32_t);
void __cdecl free_native_audio_buffer_006c3fd0(void*, std::uint32_t);
void __cdecl initialize_audio_buffer_pool_006c3c10();
std::int32_t __cdecl start_audio_buffer_pool_006c3c00();
std::int32_t __cdecl register_audio_buffer_pool_exit_006c3c60();
void __cdecl finalize_audio_buffer_pool_006c3c70();
void __cdecl bind_audio_buffer_pool_006c3c90();
void __cdecl start_audio_buffer_pool_binding_006c3c80();
void __cdecl zero_audio_words_004ed030(void*, std::uint32_t);

std::uint8_t __fastcall attach_audio_buffer_voice_006c4650(void*, void*, void**);
void __fastcall detach_audio_buffer_voice_006c46a0(void*);
void* __fastcall audio_buffer_voice_slot_004f42f0(void*);
void __fastcall update_audio_buffer_voice_006c46d0(void*);
extern float audio_channel_gain_00a57330[64];
extern std::uint8_t audio_spatial_fade_00748428;
extern const std::uint32_t audio_fade_threshold_006f3e30;
extern const std::uint32_t audio_fade_step_006ea4cc;
void __fastcall mark_audio_buffer_004f4300(void*);
void __fastcall restore_native_audio_buffer_006c4200(void*);
std::uint8_t __fastcall audio_buffer_ready_004f4310(void*);
std::uint8_t __fastcall set_audio_buffer_volume_006c3ff0(void*, void*, float);
std::uint8_t __fastcall set_audio_buffer_rate_006c4020(void*, void*, float);
std::uint8_t __fastcall set_audio_buffer_pan_006c4050(void*, void*, float);
std::uint8_t __fastcall set_audio_buffer_position_006c4080(void*, void*, const float*);
std::uint8_t __fastcall set_audio_buffer_velocity_006c4120(void*, void*, const float*);
std::uint8_t __fastcall set_audio_buffer_distance_006c4190(void*, void*, float);
std::uint8_t __fastcall accept_audio_buffer_gain_004f4320(void*, void*, float);
void __fastcall disable_audio_buffer_spatial_006c41c0(void*);
void __fastcall enable_audio_buffer_spatial_006c41e0(void*);
std::uint32_t __fastcall process_native_audio_buffer_006c4270(void*);
std::uint8_t __fastcall audio_voice_ready_004f0a90(void*);
extern const std::uint32_t audio_buffer_byte_rate_006ffa1c;
float __fastcall audio_buffer_relative_rate_004f4330(void*);
void __fastcall restore_audio_buffer_base_006c4940(void*);
float __fastcall audio_buffer_base_rate_006c4950(void*);
void check_audio_buffer_pool();
void check_audio_listener_transform();
extern const std::uint32_t audio_rate_scale_006ff9c8;
extern const std::uint32_t audio_pan_scale_006f5214;
extern const std::uint32_t audio_relative_rate_scale_006f39f0;
std::uint32_t __cdecl convert_audio_rate_006c3b30(float);
std::int32_t __cdecl convert_audio_pan_006c3bb0(float);
void check_audio_buffer_leaf();

}
