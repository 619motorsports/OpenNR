#pragma once
#include "../platform/msvc_alias.h"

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
NR_ASSERT_LAYOUT_32((sizeof(AudioBuffer) == 79), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, gain) == 0x1f), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, native) == 0x27), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, spatial) == 0x2b), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, device) == 0x2f), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, bytes) == 0x33), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, ticks) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, channels) == 0x48), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, property) == 0x4a), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioBuffer, flag_4e) == 0x4e), "");

struct AudioBufferPool {
    void* first;
    void* last;
    std::uint8_t* begin;
    std::uint32_t bytes;
    std::uint32_t stride;
    AudioBuffer entries[64];
};
NR_ASSERT_LAYOUT_32((offsetof(AudioBufferPool, entries) == 20), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioBufferPool) == 5076), "");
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
long double __fastcall audio_buffer_relative_rate_004f4330(void*);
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

namespace detail {

std::uint8_t set_audio_buffer_position(AudioBuffer*, const float*,
    const volatile std::int32_t&, const volatile ListenerSnapshot&);
std::uint8_t set_audio_buffer_velocity(AudioBuffer*, const float*,
    const volatile std::int32_t&, const volatile ListenerSnapshot&);

template<auto TaskRate>
void open_native_audio_buffer(AudioBuffer* buffer, std::uint8_t start, std::uint8_t spatial) {
    auto* device = buffer->device;
    buffer->cursor = 0;
    buffer->flag_3b = 0;
    if (!device) return;
    WAVEFORMATEX format{};
    format.wFormatTag = 1;
    format.nChannels = static_cast<WORD>(2 - (spatial != 0));
    format.nSamplesPerSec = 22050;
    format.wBitsPerSample = 16;
    format.nBlockAlign = static_cast<WORD>((format.nChannels * 16) / 8);
    buffer->channels = format.nChannels;
    format.nAvgBytesPerSec = format.nBlockAlign * 22050;
    DSBUFFERDESC descriptor{};
    descriptor.dwSize = 36;
    descriptor.dwFlags = 0x100a0;
    if (!spatial || buffer->mode == 1) descriptor.dwFlags = 0x100e0;
    else if (buffer->mode == 2) descriptor.dwFlags = 0x300b0;
    const auto channels = static_cast<std::uint32_t>(format.nChannels);
    const auto rate = static_cast<std::uint32_t>(TaskRate());
    const auto bytes = (buffer->ticks * channels * 44100 / rate + 1) & ~(channels * 2 - 1);
    descriptor.dwBufferBytes = bytes;
    descriptor.lpwfxFormat = &format;
    if (device->CreateSoundBuffer(&descriptor, &buffer->native, nullptr) < 0) return;
    using SetScalar = std::uint8_t (__fastcall*)(void*, void*, float);
    if (buffer->looping) {
        auto** table = *reinterpret_cast<void** const volatile*>(buffer);
        reinterpret_cast<SetScalar>(table[8])(buffer, nullptr, 0);
        buffer->volume = 0;
    }
    const auto gain = buffer->gain;
    auto** table = *reinterpret_cast<void** const volatile*>(buffer);
    reinterpret_cast<SetScalar>(table[14])(buffer, nullptr, gain);
    buffer->bytes = bytes;
    if (start) {
        auto* native = buffer->native;
        void* blocks[2];
        DWORD sizes[2];
        auto result = native->Lock(0, bytes, &blocks[0], &sizes[0], &blocks[1], &sizes[1], 0);
        if (result == static_cast<HRESULT>(0x88780096)) {
            native->Restore();
            result = native->Lock(0, bytes, &blocks[0], &sizes[0], &blocks[1], &sizes[1], 0);
        }
        if (result >= 0) {
            for (std::uint32_t index = 0; index < 2; ++index) {
                if (blocks[index] && sizes[index]) zero_audio_words_004ed030(blocks[index], sizes[index] >> 1);
            }
            native->Unlock(blocks[0], sizes[0], blocks[1], sizes[1]);
        }
    }
    if (spatial && buffer->mode == 2) {
        buffer->native->QueryInterface(spatial_buffer_iid_006fb1f0, reinterpret_cast<void**>(&buffer->spatial));
    }
    if (start) buffer->native->Play(0, 0, 1);
}

template<auto Open>
void restore_native_audio_buffer(AudioBuffer* storage) {
    auto& buffer = *static_cast<volatile AudioBuffer*>(storage);
    if (!buffer.flag_1d) return;
    if (auto* native = buffer.native) {
        native->Release();
        buffer.native = nullptr;
    }
    if (auto* spatial = buffer.spatial) {
        spatial->Release();
        buffer.spatial = nullptr;
    }
    Open(storage, nullptr, 0, buffer.channels == 1);
    const auto volume = buffer.volume;
    auto** table = buffer.table;
    buffer.flag_1d = 0;
    using SetScalar = std::uint8_t (__fastcall*)(void*, void*, float);
    reinterpret_cast<SetScalar>(table[8])(storage, nullptr, volume);
    if (buffer.mode != 2) {
        const auto pan = buffer.pan;
        table = buffer.table;
        reinterpret_cast<SetScalar>(table[10])(storage, nullptr, pan);
    }
}

} // namespace detail

}
