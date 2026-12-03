#include "audio_buffer_layout.h"
#include "../network/socket_service.h"
#include <cstring>
#include <intrin.h>
#include "../core/crt_startup.h"

// === src/menus/audio_buffer_data.cpp ===
namespace nr2003::menus {

const GUID spatial_buffer_iid_006fb1f0 = {0x279AFA86, 0x4981, 0x11CE,
    {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}};

}

// === src/menus/audio_buffer_constructor.cpp ===
namespace nr2003::menus {

void* __fastcall initialize_audio_buffer_base_006c45f0(void* storage, void*, std::uint32_t mode, std::uint8_t looping) {
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    buffer->voice = nullptr;
    buffer->volume = 0;
    buffer->rate = 1;
    buffer->actual_rate = 1;
    buffer->pan = 0;
    buffer->blend = 1;
    buffer->flag_1c = 0;
    buffer->flag_1d = 0;
    buffer->gain = 0;
    buffer->looping = looping;
    buffer->mode = mode;
    buffer->table = const_cast<void**>(audio_buffer_base_table_006ffa20);
    return storage;
}

void* __fastcall initialize_native_audio_buffer_006c3ee0(void* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint8_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint8_t spatial) {
    if (!spatial && mode == 2) mode = 1;
    initialize_audio_buffer_base_006c45f0(storage, nullptr, mode, looping);
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    buffer->ticks = ticks;
    buffer->device = device;
    buffer->value_40 = value_40;
    buffer->native = nullptr;
    buffer->spatial = nullptr;
    buffer->bytes = 0;
    buffer->cursor = 0;
    buffer->flag_3b = 0;
    buffer->value_44 = value_44;
    buffer->channels = 1;
    buffer->property = nullptr;
    buffer->flag_4e = 0;
    buffer->table = const_cast<void**>(native_audio_buffer_table_006ff9d0);
    open_native_audio_buffer_006c3ca0(storage, nullptr, 1, spatial);
    return storage;
}

void* __fastcall initialize_backend_two_buffer_004f4270(void* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint32_t spatial) {
    initialize_native_audio_buffer_006c3ee0(storage, nullptr, device, mode,
        static_cast<std::uint8_t>(looping), ticks, value_40, value_44, static_cast<std::uint8_t>(spatial));
    static_cast<volatile AudioBuffer*>(storage)->table = const_cast<void**>(backend_two_buffer_table_006f3c88);
    return storage;
}

}

// === src/menus/audio_buffer_native.cpp ===
namespace nr2003::menus {

// Main 006C3CA0 and Server 006C37B0 differ only in the spatial IID address.
void __fastcall open_native_audio_buffer_006c3ca0(void* storage, void*, std::uint8_t start, std::uint8_t spatial) {
    detail::open_native_audio_buffer<network::task_rate_005f7c50>(static_cast<AudioBuffer*>(storage), start, spatial);
}

}

// === src/menus/audio_buffer_lifetime.cpp ===
namespace nr2003::menus {

void __fastcall dispose_audio_buffer_base_006c4630(void* storage) {
    auto* buffer = static_cast<AudioBuffer*>(storage);
    buffer->table = const_cast<void**>(audio_buffer_base_table_006ffa20);
    auto* voice = static_cast<std::uint8_t*>(_InterlockedExchangePointer(
        reinterpret_cast<void* volatile*>(&buffer->voice), nullptr));
    if (voice) {
        const long remaining =
            _InterlockedDecrement(reinterpret_cast<volatile long*>(voice + 4));
        if (remaining == 0) {
            auto** table = *reinterpret_cast<void** const volatile*>(voice);
            using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
            reinterpret_cast<Destroy>(table[0])(voice, nullptr, 1);
        }
    }
}

void __fastcall dispose_native_audio_buffer_006c3f60(void* storage) {
    auto* buffer = static_cast<AudioBuffer*>(storage);
    auto* native = buffer->native;
    buffer->table = const_cast<void**>(native_audio_buffer_table_006ff9d0);
    if (native) {
        native->Release();
        buffer->native = nullptr;
    }
    auto* spatial = buffer->spatial;
    if (spatial) {
        spatial->Release();
        buffer->spatial = nullptr;
    }
    auto* property = buffer->property;
    if (property) property->Release();
    dispose_audio_buffer_base_006c4630(buffer);
}

void* __fastcall destroy_backend_two_buffer_004f4360(void* buffer, void*, std::uint8_t flags) {
    dispose_native_audio_buffer_006c3f60(buffer);
    if (flags & 1) free_backend_two_buffer_004f42d0(buffer, 79);
    return buffer;
}

void* __fastcall destroy_native_audio_buffer_006c45d0(void* buffer, void*, std::uint8_t flags) {
    dispose_native_audio_buffer_006c3f60(buffer);
    if (flags & 1) free_native_audio_buffer_006c3fd0(buffer, 79);
    return buffer;
}

void* __fastcall destroy_audio_buffer_base_006c4960(void* buffer, void*, std::uint8_t flags) {
    dispose_audio_buffer_base_006c4630(buffer);
    if (flags & 1) delete_no_track_object_00401cf0(buffer);
    return buffer;
}

}

// === src/menus/audio_buffer_pool.cpp ===
namespace nr2003::menus {

void* __cdecl allocate_backend_two_buffer_004f42b0(std::uint32_t) {
    auto* pool = audio_buffer_pool_00f9ddf0;
    auto* first = pool->first;
    if (first == pool->last) return nullptr;
    std::memcpy(&pool->first, first, 4);
    return first;
}

void __cdecl free_backend_two_buffer_004f42d0(void* buffer, std::uint32_t) {
    auto* pool = audio_buffer_pool_00f9ddf0;
    auto* last = pool->last;
    pool->last = buffer;
    std::memcpy(last, &buffer, 4);
}

void __cdecl free_native_audio_buffer_006c3fd0(void* buffer, std::uint32_t) {
    auto* pool = audio_buffer_pool_00f9ddf0;
    auto* last = pool->last;
    pool->last = buffer;
    std::memcpy(last, &buffer, 4);
}

void __cdecl initialize_audio_buffer_pool_006c3c10() {
    auto& pool = audio_buffer_storage_00f9ddf8;
    auto* entry = reinterpret_cast<std::uint8_t*>(pool.entries);
    pool.begin = entry;
    pool.bytes = 0x13c0;
    pool.stride = 79;
    do {
        auto* next = entry + pool.stride;
        std::memcpy(entry, &next, 4);
        entry += pool.stride;
    } while (entry < reinterpret_cast<std::uint8_t*>(pool.entries) + sizeof(pool.entries));
    entry -= pool.stride;
    const std::uint32_t zero = 0;
    std::memcpy(entry, &zero, 4);
    pool.first = pool.begin;
    pool.last = entry;
}

}

// === src/menus/audio_buffer_startup.cpp ===
namespace nr2003::menus {

void __cdecl finalize_audio_buffer_pool_006c3c70() {}

std::int32_t __cdecl register_audio_buffer_pool_exit_006c3c60() {
    return nr2003::core::register_exit_006c4f40(finalize_audio_buffer_pool_006c3c70);
}

std::int32_t __cdecl start_audio_buffer_pool_006c3c00() {
    initialize_audio_buffer_pool_006c3c10();
    return register_audio_buffer_pool_exit_006c3c60();
}

void __cdecl bind_audio_buffer_pool_006c3c90() {
    audio_buffer_pool_00f9ddf0 = &audio_buffer_storage_00f9ddf8;
}

void __cdecl start_audio_buffer_pool_binding_006c3c80() {
    bind_audio_buffer_pool_006c3c90();
}

}

// === src/menus/audio_buffer_zero.cpp ===
namespace nr2003::menus {

void __cdecl zero_audio_words_004ed030(void* output, std::uint32_t words) {
    auto* cursor = static_cast<volatile std::uint32_t*>(output);
    const auto bytes = words * 2;
    for (std::uint32_t count = 0; count < (bytes >> 2); ++count) *cursor++ = 0;
    auto* tail = reinterpret_cast<volatile std::uint8_t*>(cursor);
    for (std::uint32_t count = 0; count < (bytes & 3); ++count) *tail++ = 0;
}

}

// === src/menus/audio_buffer_scalar.cpp ===
namespace nr2003::menus {

std::uint8_t __fastcall set_audio_buffer_volume_006c3ff0(void* storage, void*, float volume) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    HRESULT result = 0;
    if (native) {
        auto** table = *reinterpret_cast<void** const volatile*>(native);
        const auto converted = convert_audio_volume_006c3b70(volume);
        using SetVolume = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
        result = reinterpret_cast<SetVolume>(table[15])(native, converted);
    }
    return result >= 0;
}

std::uint8_t __fastcall set_audio_buffer_rate_006c4020(void* storage, void*, float rate) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    HRESULT result = 0;
    if (native) {
        auto** table = *reinterpret_cast<void** const volatile*>(native);
        const auto converted = convert_audio_rate_006c3b30(rate);
        using SetFrequency = HRESULT (__stdcall*)(IDirectSoundBuffer*, DWORD);
        result = reinterpret_cast<SetFrequency>(table[17])(native, converted);
    }
    return result >= 0;
}

std::uint8_t __fastcall set_audio_buffer_pan_006c4050(void* storage, void*, float pan) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    HRESULT result = 0;
    if (native) {
        auto** table = *reinterpret_cast<void** const volatile*>(native);
        const auto converted = convert_audio_pan_006c3bb0(pan);
        using SetPan = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
        result = reinterpret_cast<SetPan>(table[16])(native, converted);
    }
    return result >= 0;
}

}

namespace nr2003::server {

// 006C3B00 shares Main's volume conversion and DirectSound slot.
std::uint8_t __fastcall set_audio_buffer_volume_006c3b00(menus::AudioBuffer* buffer, void*, float volume) {
    return menus::set_audio_buffer_volume_006c3ff0(buffer, nullptr, volume);
}
}

// === src/menus/audio_buffer_leaf.cpp ===
namespace nr2003::menus {

void* __fastcall audio_buffer_voice_slot_004f42f0(void* storage) {
    return static_cast<std::uint8_t*>(storage) + 4;
}

void __fastcall mark_audio_buffer_004f4300(void* storage) {
    static_cast<volatile AudioBuffer*>(storage)->flag_1c = 1;
}

std::uint8_t __fastcall audio_buffer_ready_004f4310(void*) { return 1; }

std::uint8_t __fastcall accept_audio_buffer_gain_004f4320(void*, void*, float) { return 1; }

void __fastcall restore_audio_buffer_base_006c4940(void*) {}

float __fastcall audio_buffer_base_rate_006c4950(void* storage) {
    return static_cast<volatile AudioBuffer*>(storage)->rate;
}

}

// === src/menus/audio_buffer_scalar_data.cpp ===
namespace nr2003::menus {

const std::uint32_t audio_rate_scale_006ff9c8 = 0x46ac4400;
const std::uint32_t audio_pan_scale_006f5214 = 0x461c4000;
const std::uint32_t audio_relative_rate_scale_006f39f0 = 0x383e37c6;

}

// === src/menus/audio_buffer_spatial.cpp ===
namespace nr2003::menus {

namespace {

template<unsigned Slot>
std::uint8_t set_spatial_vector(AudioBuffer* buffer, const float* input,
    const volatile std::int32_t& mode, const volatile ListenerSnapshot& snapshot) {
    auto* spatial = static_cast<volatile AudioBuffer*>(buffer)->spatial;
    if (!spatial) return 1;

    float transformed[3];
    if (mode == 2) {
        if constexpr (Slot == 19) {
            const auto* origin = snapshot.position;
            transformed[0] = input[0] - origin[0];
            transformed[1] = input[1] - origin[1];
            transformed[2] = input[2] - origin[2];
            input = transformed;
        }
        transform_listener_vector_005f6dc0(transformed, const_cast<const float*>(snapshot.matrix), input);
        input = transformed;
    }

    auto* words = reinterpret_cast<const volatile std::uint32_t*>(input);
    const auto zBits = words[0];
    const float x = -input[1];
    const auto yBits = words[2];
    auto** table = *reinterpret_cast<void** const volatile*>(spatial);
    float y, z;
    std::memcpy(&y, &yBits, sizeof y);
    std::memcpy(&z, &zBits, sizeof z);
    using SetVector = HRESULT (__stdcall*)(IDirectSound3DBuffer*, float, float, float, DWORD);
    return reinterpret_cast<SetVector>(table[Slot])(spatial, x, y, z, 1) >= 0;
}

}

std::uint8_t detail::set_audio_buffer_position(AudioBuffer* buffer, const float* input,
    const volatile std::int32_t& mode, const volatile ListenerSnapshot& snapshot) {
    return set_spatial_vector<19>(buffer, input, mode, snapshot);
}

std::uint8_t detail::set_audio_buffer_velocity(AudioBuffer* buffer, const float* input,
    const volatile std::int32_t& mode, const volatile ListenerSnapshot& snapshot) {
    return set_spatial_vector<20>(buffer, input, mode, snapshot);
}

std::uint8_t __fastcall set_audio_buffer_position_006c4080(void* storage, void*, const float* input) {
    return detail::set_audio_buffer_position(static_cast<AudioBuffer*>(storage), input,
        listener_mode_00748430, listener_snapshot_00f9ddbc);
}

std::uint8_t __fastcall set_audio_buffer_velocity_006c4120(void* storage, void*, const float* input) {
    return detail::set_audio_buffer_velocity(static_cast<AudioBuffer*>(storage), input,
        listener_mode_00748430, listener_snapshot_00f9ddbc);
}

std::uint8_t __fastcall set_audio_buffer_distance_006c4190(void* storage, void*, float distance) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    HRESULT result = 0;
    if (spatial) {
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        using SetDistance = HRESULT (__stdcall*)(IDirectSound3DBuffer*, float, DWORD);
        result = reinterpret_cast<SetDistance>(table[17])(spatial, distance, 1);
    }
    return result >= 0;
}

void __fastcall disable_audio_buffer_spatial_006c41c0(void* storage) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    if (spatial) {
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        using SetMode = HRESULT (__stdcall*)(IDirectSound3DBuffer*, DWORD, DWORD);
        reinterpret_cast<SetMode>(table[18])(spatial, 2, 1);
    }
}

void __fastcall enable_audio_buffer_spatial_006c41e0(void* storage) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    if (spatial) {
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        using SetMode = HRESULT (__stdcall*)(IDirectSound3DBuffer*, DWORD, DWORD);
        reinterpret_cast<SetMode>(table[18])(spatial, 0, 1);
    }
}

}

namespace nr2003::server {

// 006C3CA0, 006C3CD0 and 006C3CF0 use the same COM slots and arguments as Main.
std::uint8_t __fastcall set_audio_buffer_distance_006c3ca0(menus::AudioBuffer* buffer, void*, float distance) {
    return menus::set_audio_buffer_distance_006c4190(buffer, nullptr, distance);
}

void __fastcall disable_audio_buffer_spatial_006c3cd0(menus::AudioBuffer* buffer) {
    menus::disable_audio_buffer_spatial_006c41c0(buffer);
}

void __fastcall enable_audio_buffer_spatial_006c3cf0(menus::AudioBuffer* buffer) {
    menus::enable_audio_buffer_spatial_006c41e0(buffer);
}

}

// === src/menus/audio_buffer_restore.cpp ===
namespace nr2003::menus {

void __fastcall restore_native_audio_buffer_006c4200(void* storage) {
    detail::restore_native_audio_buffer<open_native_audio_buffer_006c3ca0>(static_cast<AudioBuffer*>(storage));
}

}

// === src/menus/audio_buffer_process_data.cpp ===
namespace nr2003::menus {

const std::uint32_t audio_buffer_byte_rate_006ffa1c = 0x472c4400;

}

// === src/menus/audio_buffer_update_data.cpp ===
namespace nr2003::menus {

std::uint8_t audio_spatial_fade_00748428 = 1;
const std::uint32_t audio_fade_threshold_006f3e30 = 0x3f7d70a4;
const std::uint32_t audio_fade_step_006ea4cc = 0x3dcccccd;

}
