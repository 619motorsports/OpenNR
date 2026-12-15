#include "../platform/msvc_alias.h"
#include "audio_backend_one.h"
#include "../core/crt_startup.h"
#include "../core/application.h"
#include "audio_backend_three.h"
#include "audio_backend_dispatch.h"
#include <cstring>
#include "audio_backend_two.h"

// === src/menus/audio_backend_one_data.cpp ===
namespace nr2003::menus {

float backend_one_volume_applied_00748510 = 1.0f;

void* const backend_one_table_006f3d34[5] = {
    reinterpret_cast<void*>(release_backend_one_004f4d00),
    reinterpret_cast<void*>(create_backend_one_buffer_004f4d90),
    reinterpret_cast<void*>(update_backend_one_listener_004f4df0),
    reinterpret_cast<void*>(commit_backend_one_listener_004f4f70),
    reinterpret_cast<void*>(destroy_backend_one_004f5230)
};
void* const backend_one_buffer_table_006f3d48[19] = {
    reinterpret_cast<void*>(destroy_backend_one_buffer_004f52d0),
    reinterpret_cast<void*>(attach_audio_buffer_voice_006c4650),
    reinterpret_cast<void*>(detach_audio_buffer_voice_006c46a0),
    reinterpret_cast<void*>(audio_buffer_voice_slot_004f42f0),
    reinterpret_cast<void*>(update_audio_buffer_voice_006c46d0),
    reinterpret_cast<void*>(mark_audio_buffer_004f4300),
    reinterpret_cast<void*>(restore_native_audio_buffer_006c4200),
    reinterpret_cast<void*>(audio_buffer_ready_004f4310),
    reinterpret_cast<void*>(set_audio_buffer_volume_006c3ff0),
    reinterpret_cast<void*>(set_audio_buffer_rate_006c4020),
    reinterpret_cast<void*>(set_audio_buffer_pan_006c4050),
    reinterpret_cast<void*>(set_audio_buffer_position_006c4080),
    reinterpret_cast<void*>(set_audio_buffer_velocity_006c4120),
    reinterpret_cast<void*>(set_audio_buffer_distance_006c4190),
    reinterpret_cast<void*>(accept_audio_buffer_gain_004f4320),
    reinterpret_cast<void*>(disable_audio_buffer_spatial_006c41c0),
    reinterpret_cast<void*>(enable_audio_buffer_spatial_006c41e0),
    reinterpret_cast<void*>(process_native_audio_buffer_006c4270),
    reinterpret_cast<void*>(audio_buffer_relative_rate_004f4330)
};

}

// === src/menus/audio_backend_one_pool.cpp ===
namespace nr2003::menus {

void __cdecl initialize_backend_one_pool_004f4c10() {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_one_storage_00acc9ec);
    auto cursor = reinterpret_cast<std::uintptr_t>(backend_one_storage_00acc9ec.entries);
    const auto end = cursor + sizeof(backend_one_storage_00acc9ec.entries);
    pool->begin = reinterpret_cast<std::uint8_t*>(cursor);
    pool->bytes = static_cast<std::uint32_t>(sizeof(backend_one_storage_00acc9ec.entries));
    pool->stride = static_cast<std::uint32_t>(sizeof(AudioBackend));
    std::uint32_t stride = static_cast<std::uint32_t>(sizeof(AudioBackend));
    do {
        *reinterpret_cast<void* volatile*>(cursor) = reinterpret_cast<void*>(cursor + stride);
        stride = pool->stride;
        cursor += stride;
    } while (cursor < end);
    cursor -= stride;
    *reinterpret_cast<void* volatile*>(cursor) = nullptr;
    pool->first = pool->begin;
    pool->last = reinterpret_cast<void*>(cursor);
}

AudioBackend* __cdecl allocate_backend_one_004f4d50(std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_one_storage_00acc9ec);
    auto* first = static_cast<AudioBackend*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    pool->first = *reinterpret_cast<void* const volatile*>(first);
    return first;
}

void __cdecl free_backend_one_004f4d70(AudioBackend* backend, std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_one_storage_00acc9ec);
    auto* last = pool->last;
    pool->last = backend;
    *static_cast<AudioBackend* volatile*>(last) = backend;
}

}

// === src/menus/audio_backend_one_startup.cpp ===
namespace nr2003::menus {

// NR2003.exe 004F4C70 contains only RET (one byte).
void __cdecl finalize_backend_one_pool_004f4c70() {}

std::int32_t __cdecl register_backend_one_pool_exit_004f4c60() {
    return nr2003::core::register_exit_006c4f40(finalize_backend_one_pool_004f4c70);
}

std::int32_t __cdecl start_backend_one_pool_004f4c00() {
    initialize_backend_one_pool_004f4c10();
    return register_backend_one_pool_exit_004f4c60();
}

}

// === src/menus/audio_backend_one_factory.cpp ===
namespace nr2003::menus {

AudioBackend* __cdecl create_audio_backend_004f4c80() {
    auto& current = *static_cast<AudioBackend* volatile*>(&backend_one_current_00acca14);
    auto& references = *static_cast<volatile std::uint32_t*>(&backend_one_references_00acca18);
    auto* existing = current;
    if (existing) {
        references = references + 1;
        return existing;
    }
    if (open_backend_one_004f4f80(nr2003::core::main_window_005f50b0(), 1, 1, 22050, 16)) {
        auto* backend = allocate_backend_one_004f4d50(4);
        if (backend) {
            initialize_audio_backend_base_006c3970(backend);
            static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(backend_one_table_006f3d34);
            current = backend;
            references = 1;
            return backend;
        }
        close_backend_one_004f5130();
    }
    return current;
}

}

// === src/menus/audio_backend_one_lifetime.cpp ===
namespace nr2003::menus {

void __fastcall dispose_backend_one_004f4d40(AudioBackend* backend) {
    static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(backend_one_table_006f3d34);
    dispose_audio_backend_base_006c3980(backend);
}

AudioBackend* __fastcall destroy_backend_one_004f5230(AudioBackend* backend, void*, std::uint8_t flags) {
    dispose_backend_one_004f4d40(backend);
    if (flags & 1) free_backend_one_004f4d70(backend, 4);
    return backend;
}

void __fastcall release_backend_one_004f4d00(AudioBackend* backend) {
    auto& current = *static_cast<AudioBackend* volatile*>(&backend_one_current_00acca14);
    auto& references = *static_cast<volatile std::uint32_t*>(&backend_one_references_00acca18);
    if (backend == current) {
        const auto remaining = references - 1;
        references = remaining;
        if (!remaining) {
            close_backend_one_004f5130();
            auto* receiver = current;
            if (receiver) {
                auto** table = static_cast<volatile AudioBackend*>(receiver)->table;
                using Destroy = AudioBackend* (__fastcall*)(AudioBackend*, void*, std::uint8_t);
                reinterpret_cast<Destroy>(table[4])(receiver, nullptr, 1);
            }
            current = nullptr;
        }
    }
}

}

// === src/menus/audio_backend_one_native.cpp ===
namespace nr2003::menus {

std::uint8_t __cdecl set_backend_one_format_004f5190(IDirectSoundBuffer* buffer,
    std::uint16_t tag, std::uint16_t channels, std::uint32_t rate, std::uint16_t bits) {
    if (!buffer) return 0;
    WAVEFORMATEX format{};
    format.wFormatTag = tag;
    format.nChannels = channels;
    format.wBitsPerSample = bits;
    const auto product = static_cast<std::int32_t>(static_cast<std::uint32_t>(channels) * bits);
    format.nBlockAlign = static_cast<std::uint16_t>(product / 8);
    format.nSamplesPerSec = rate;
    format.nAvgBytesPerSec = static_cast<std::uint32_t>(format.nBlockAlign) * rate;
    return buffer->SetFormat(&format) >= 0;
}

std::uint8_t __cdecl open_backend_one_004f4f80(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    auto& global_sound = *static_cast<IDirectSound* volatile*>(&backend_one_sound_00acca08);
    auto& global_primary = *static_cast<IDirectSoundBuffer* volatile*>(&backend_one_primary_00acca0c);
    auto& global_listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_one_listener_00acca10);
    if (global_sound && global_primary) return 1;
    IDirectSound* volatile sound = nullptr;
    if (direct_sound_fallback_0061b830(nullptr, const_cast<IDirectSound**>(&sound), nullptr) < 0) return 0;
    DSCAPS caps{};
    caps.dwSize = sizeof(caps);
    if (sound->GetCaps(&caps) >= 0 && !(caps.dwFlags & 0x20) && sound->SetCooperativeLevel(window, 2) >= 0) {
        DSBUFFERDESC description{};
        description.dwSize = sizeof(description);
        description.dwFlags = 0x91;
        IDirectSoundBuffer* volatile primary = nullptr;
        if (sound->CreateSoundBuffer(&description, const_cast<IDirectSoundBuffer**>(&primary), nullptr) >= 0) {
            set_backend_one_format_004f5190(primary, static_cast<std::uint16_t>(tag),
                static_cast<std::uint16_t>(channels), rate, static_cast<std::uint16_t>(bits));
            if (primary->Play(0, 0, 1) >= 0) {
                global_primary = primary;
                const auto minimum = caps.dwMinSecondarySampleRate;
                global_sound = sound;
                if (!minimum) caps.dwMinSecondarySampleRate = 6000;
                if (!caps.dwMaxSecondarySampleRate) caps.dwMaxSecondarySampleRate = 100000;
                set_audio_rate_limits_006c3b10(caps.dwMinSecondarySampleRate, caps.dwMaxSecondarySampleRate);
                primary->QueryInterface(listener_iid_006fb200, reinterpret_cast<void**>(&backend_one_listener_00acca10));
                if (global_listener) global_listener->SetRolloffFactor(0.5f, 0);
                return 1;
            }
            primary->Release();
        }
    }
    sound->Release();
    return 0;
}

void __cdecl close_backend_one_004f5130() {
    auto& listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_one_listener_00acca10);
    auto& primary = *static_cast<IDirectSoundBuffer* volatile*>(&backend_one_primary_00acca0c);
    auto& sound = *static_cast<IDirectSound* volatile*>(&backend_one_sound_00acca08);
    auto* listener_receiver = listener;
    if (listener_receiver) {
        listener_receiver->Release();
        listener = nullptr;
    }
    auto* primary_receiver = primary;
    if (primary_receiver) {
        primary_receiver->Stop();
        primary->Release();
        primary = nullptr;
    }
    auto* sound_receiver = sound;
    if (sound_receiver) {
        sound_receiver->Release();
        sound = nullptr;
    }
}

}

// === src/menus/audio_backend_one_listener.cpp ===
namespace nr2003::menus {

void __fastcall commit_backend_one_listener_004f4f70(AudioBackend*) {
    auto* listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_one_listener_00acca10);
    if (listener) listener->CommitDeferredSettings();
}

void __fastcall update_backend_one_listener_004f4df0(AudioBackend*, void*, void* handle) {
    update_backend_listener(handle, backend_one_listener_00acca10, backend_one_primary_00acca0c,
        listener_mode_00748430, listener_snapshot_00f9ddbc, audio_volume_00748504, backend_one_volume_applied_00748510);
}

}

// === src/menus/audio_backend_three_data.cpp ===
namespace nr2003::menus {

float backend_three_volume_applied_0074850c = 1.0f;
const GUID backend_three_listener_properties_006faaa0 = {0x0306A6A8, 0xB224, 0x11D2,
    {0x99, 0xE5, 0, 0, 0xE8, 0xD8, 0xC7, 0x22}};
const GUID backend_three_buffer_properties_006faab0 = {0x0306A6A7, 0xB224, 0x11D2,
    {0x99, 0xE5, 0, 0, 0xE8, 0xD8, 0xC7, 0x22}};
const GUID backend_three_class_006faae0 = {0x4FF53B81, 0x1CE0, 0x11D3,
    {0xAA, 0xB8, 0, 0xA0, 0xC9, 0x59, 0x49, 0xD5}};
const GUID audio_property_iid_006fb1b0 = {0x31EFAC30, 0x515C, 0x11D0,
    {0xA9, 0xAA, 0, 0xAA, 0, 0x61, 0xBE, 0x93}};
const GUID backend_three_fallback_class_006fb240 = {0x47D4D946, 0x62E8, 0x11CF,
    {0x93, 0xBC, 0x44, 0x45, 0x53, 0x54, 0, 0}};
const float backend_three_gain_scale_006ed6e4 = -10000.0f;

void* const backend_three_table_006f3cd4[5] = {
    reinterpret_cast<void*>(release_backend_three_004f4480),
    reinterpret_cast<void*>(create_backend_three_buffer_004f4510),
    reinterpret_cast<void*>(update_backend_three_listener_004f4570),
    reinterpret_cast<void*>(commit_backend_three_listener_004f46f0),
    reinterpret_cast<void*>(destroy_backend_three_004f49f0)
};
void* const backend_three_buffer_table_006f3ce8[19] = {
    reinterpret_cast<void*>(destroy_backend_three_buffer_004f4be0),
    reinterpret_cast<void*>(attach_audio_buffer_voice_006c4650),
    reinterpret_cast<void*>(detach_audio_buffer_voice_006c46a0),
    reinterpret_cast<void*>(audio_buffer_voice_slot_004f42f0),
    reinterpret_cast<void*>(update_audio_buffer_voice_006c46d0),
    reinterpret_cast<void*>(mark_audio_buffer_004f4300),
    reinterpret_cast<void*>(restore_native_audio_buffer_006c4200),
    reinterpret_cast<void*>(prepare_backend_three_properties_004f4b30),
    reinterpret_cast<void*>(set_audio_buffer_volume_006c3ff0),
    reinterpret_cast<void*>(set_audio_buffer_rate_006c4020),
    reinterpret_cast<void*>(set_audio_buffer_pan_006c4050),
    reinterpret_cast<void*>(set_audio_buffer_position_006c4080),
    reinterpret_cast<void*>(set_audio_buffer_velocity_006c4120),
    reinterpret_cast<void*>(set_audio_buffer_distance_006c4190),
    reinterpret_cast<void*>(set_backend_three_gain_004f4ae0),
    reinterpret_cast<void*>(disable_audio_buffer_spatial_006c41c0),
    reinterpret_cast<void*>(enable_audio_buffer_spatial_006c41e0),
    reinterpret_cast<void*>(process_native_audio_buffer_006c4270),
    reinterpret_cast<void*>(audio_buffer_relative_rate_004f4330)
};

}

// === src/menus/audio_backend_three_pool.cpp ===
namespace nr2003::menus {

void __cdecl initialize_backend_three_pool_004f4390() {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_three_storage_00acc9bc);
    auto cursor = reinterpret_cast<std::uintptr_t>(backend_three_storage_00acc9bc.entries);
    const auto end = cursor + sizeof(backend_three_storage_00acc9bc.entries);
    pool->begin = reinterpret_cast<std::uint8_t*>(cursor);
    pool->bytes = sizeof(backend_three_storage_00acc9bc.entries);
    pool->stride = sizeof(AudioBackend);
    std::uint32_t stride = sizeof(AudioBackend);
    do {
        *reinterpret_cast<void* volatile*>(cursor) = reinterpret_cast<void*>(cursor + stride);
        stride = pool->stride;
        cursor += stride;
    } while (cursor < end);
    cursor -= stride;
    *reinterpret_cast<void* volatile*>(cursor) = nullptr;
    pool->first = pool->begin;
    pool->last = reinterpret_cast<void*>(cursor);
}

AudioBackend* __cdecl allocate_backend_three_004f44d0(std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_three_storage_00acc9bc);
    auto* first = static_cast<AudioBackend*>(pool->first);
    auto* last = pool->last;
    if (first == last) return nullptr;
    pool->first = *reinterpret_cast<void* const volatile*>(first);
    return first;
}

void __cdecl free_backend_three_004f44f0(AudioBackend* backend, std::uint32_t) {
    auto* pool = static_cast<volatile BackendTwoPoolStorage*>(&backend_three_storage_00acc9bc);
    auto* last = pool->last;
    pool->last = backend;
    *static_cast<AudioBackend* volatile*>(last) = backend;
}

}

// === src/menus/audio_backend_three_startup.cpp ===
namespace nr2003::menus {

// NR2003.exe 004F43F0 contains only RET (one byte).
void __cdecl finalize_backend_three_pool_004f43f0() {}

std::int32_t __cdecl register_backend_three_pool_exit_004f43e0() {
    return nr2003::core::register_exit_006c4f40(finalize_backend_three_pool_004f43f0);
}

std::int32_t __cdecl start_backend_three_pool_004f4380() {
    initialize_backend_three_pool_004f4390();
    return register_backend_three_pool_exit_004f43e0();
}

}

// === src/menus/audio_backend_three_factory.cpp ===
namespace nr2003::menus {

AudioBackend* __cdecl create_audio_backend_004f4400() {
    auto& current = *static_cast<AudioBackend* volatile*>(&backend_three_current_00acc9e4);
    auto& references = *static_cast<volatile std::uint32_t*>(&backend_three_references_00acc9e8);
    auto* existing = current;
    if (existing) {
        references = references + 1;
        return existing;
    }
    if (open_backend_three_004f4700(nr2003::core::main_window_005f50b0(), 1, 1, 22050, 16)) {
        auto* backend = allocate_backend_three_004f44d0(4);
        if (backend) {
            initialize_audio_backend_base_006c3970(backend);
            static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(backend_three_table_006f3cd4);
            current = backend;
            references = 1;
            return backend;
        }
        close_backend_three_004f48f0();
    }
    return current;
}

}

// === src/menus/audio_backend_three_native.cpp ===
namespace nr2003::menus {

std::uint8_t __cdecl set_backend_three_format_004f4950(IDirectSoundBuffer* buffer,
    std::uint16_t tag, std::uint16_t channels, std::uint32_t rate, std::uint16_t bits) {
    if (!buffer) return 0;
    WAVEFORMATEX format{};
    format.wFormatTag = tag;
    format.nChannels = channels;
    format.wBitsPerSample = bits;
    const auto product = static_cast<std::int32_t>(static_cast<std::uint32_t>(channels) * bits);
    format.nBlockAlign = static_cast<std::uint16_t>(product / 8);
    format.nSamplesPerSec = rate;
    format.nAvgBytesPerSec = static_cast<std::uint32_t>(format.nBlockAlign) * rate;
    return buffer->SetFormat(&format) >= 0;
}

std::uint8_t __cdecl open_backend_three_004f4700(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    auto& global_sound = *static_cast<IDirectSound* volatile*>(&backend_three_sound_00acc9d8);
    auto& global_primary = *static_cast<IDirectSoundBuffer* volatile*>(&backend_three_primary_00acc9dc);
    auto& global_listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    if (global_sound && global_primary) return 1;
    IDirectSound* volatile sound = nullptr;
    ::CoInitialize(nullptr);
    bool needs_initialize = true;
    auto creation_result = ::CoCreateInstance(backend_three_class_006faae0, nullptr, 1,
        direct_sound_iid_006fb220, reinterpret_cast<void**>(const_cast<IDirectSound**>(&sound)));
    if (creation_result < 0) {
        creation_result = ::CoCreateInstance(backend_three_fallback_class_006fb240, nullptr, 1,
            direct_sound_iid_006fb220, reinterpret_cast<void**>(const_cast<IDirectSound**>(&sound)));
        if (creation_result < 0) {
            creation_result = direct_sound_fallback_0061b830(nullptr, const_cast<IDirectSound**>(&sound), nullptr);
            if (creation_result < 0) return 0;
            needs_initialize = false;
        }
    }
    if (needs_initialize && sound->Initialize(nullptr) != 0) {
        sound->Release();
        return 0;
    }
    if (creation_result < 0) return 0;
    DSCAPS caps{};
    caps.dwSize = sizeof(caps);
    if (sound->GetCaps(&caps) >= 0 && !(caps.dwFlags & 0x20) && sound->SetCooperativeLevel(window, 2) >= 0) {
        struct LegacyDescription {
            DWORD dwSize;
            DWORD dwFlags;
            DWORD dwBufferBytes;
            DWORD dwReserved;
            WAVEFORMATEX* lpwfxFormat;
        };
        NR_ASSERT_LAYOUT_32((sizeof(LegacyDescription) == 20), "");
        LegacyDescription description{};
        description.dwSize = sizeof(description);
        description.dwFlags = 0x91;
        IDirectSoundBuffer* volatile primary = nullptr;
        if (sound->CreateSoundBuffer(reinterpret_cast<const DSBUFFERDESC*>(&description),
            const_cast<IDirectSoundBuffer**>(&primary), nullptr) >= 0) {
            set_backend_three_format_004f4950(primary, static_cast<std::uint16_t>(tag),
                static_cast<std::uint16_t>(channels), rate, static_cast<std::uint16_t>(bits));
            if (primary->Play(0, 0, 1) >= 0) {
                global_primary = primary;
                const auto minimum = caps.dwMinSecondarySampleRate;
                global_sound = sound;
                if (!minimum) caps.dwMinSecondarySampleRate = 6000;
                if (!caps.dwMaxSecondarySampleRate) caps.dwMaxSecondarySampleRate = 100000;
                set_audio_rate_limits_006c3b10(caps.dwMinSecondarySampleRate, caps.dwMaxSecondarySampleRate);
                primary->QueryInterface(listener_iid_006fb200, reinterpret_cast<void**>(&backend_three_listener_00acc9e0));
                if (global_listener) global_listener->SetRolloffFactor(0.5f, 0);
                return 1;
            }
            primary->Release();
        }
    }
    sound->Release();
    return 0;
}

void __cdecl close_backend_three_004f48f0() {
    auto& listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    auto& primary = *static_cast<IDirectSoundBuffer* volatile*>(&backend_three_primary_00acc9dc);
    auto& sound = *static_cast<IDirectSound* volatile*>(&backend_three_sound_00acc9d8);
    auto* listener_receiver = listener;
    if (listener_receiver) {
        listener_receiver->Release();
        listener = nullptr;
    }
    auto* primary_receiver = primary;
    if (primary_receiver) {
        primary_receiver->Stop();
        primary->Release();
        primary = nullptr;
    }
    auto* sound_receiver = sound;
    if (sound_receiver) {
        sound_receiver->Release();
        sound = nullptr;
    }
    ::CoUninitialize();
}

}

// === src/menus/audio_backend_three_listener.cpp ===
namespace nr2003::menus {

void __fastcall commit_backend_three_listener_004f46f0(AudioBackend*) {
    auto* listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    if (listener) listener->CommitDeferredSettings();
}

void __fastcall update_backend_three_listener_004f4570(AudioBackend*, void*, void* handle) {
    update_backend_listener(handle, backend_three_listener_00acc9e0, backend_three_primary_00acc9dc,
        listener_mode_00748430, listener_snapshot_00f9ddbc, audio_volume_00748504, backend_three_volume_applied_0074850c);
}

}

// === src/menus/audio_backend_dispatch_data.cpp ===
namespace nr2003::menus {

std::int32_t listener_mode_00748430 = 2;
float audio_volume_00748504 = 1.0f;
float audio_volume_applied_00748508 = 1.0f;
std::uint32_t audio_min_rate_0075ca34 = 100;
std::uint32_t audio_max_rate_0075ca38 = 100000;
const GUID direct_sound_class_006fc530 = {0xD8F1EEE0, 0xF634, 0x11CF,
    {0x87, 0x00, 0x00, 0xA0, 0x24, 0x5D, 0x91, 0x8B}};
const GUID direct_sound_iid_006fb220 = {0x279AFA83, 0x4981, 0x11CE,
    {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}};
const GUID vendor_audio_iid_006fc550 = {0xFB80D1E0, 0x98D3, 0x11D1,
    {0x90, 0xFB, 0x00, 0x60, 0x08, 0xA1, 0xF4, 0x41}};
const std::uint64_t audio_volume_threshold_006f3c68 = 0x3DDB7CDFD9D7BDBBULL;
const std::uint64_t audio_volume_scale_006ee688 = 0x408F400000000000ULL;

}

// === src/menus/audio_backend_listener.cpp ===
namespace nr2003::menus {

void __fastcall commit_backend_two_listener_004f3f90(AudioBackend*) {
    if (backend_two_listener_00acc9b0) backend_two_listener_00acc9b0->CommitDeferredSettings();
}

void __fastcall update_backend_two_listener_004f3e10(AudioBackend*, void*, void* handle) {
    update_backend_listener(handle, backend_two_listener_00acc9b0, backend_two_primary_00acc9ac,
        listener_mode_00748430, listener_snapshot_00f9ddbc, audio_volume_00748504, audio_volume_applied_00748508);
}

// The Main and Server leaves have the same instructions apart from relocated operands.
void update_backend_listener(void* handle, IDirectSound3DListener* volatile& listener_source,
    IDirectSoundBuffer* volatile& primary_source, const volatile std::int32_t& mode,
    volatile ListenerSnapshot& snapshot, const volatile float& volume, volatile float& applied) {
    // The native COM calls push raw float words. Only the negated axes pass through x87.
    using Word = std::uint32_t;
    using Orientation = HRESULT (__stdcall*)(IDirectSound3DListener*, Word, Word, Word, Word, Word, Word, DWORD);
    using Vector = HRESULT (__stdcall*)(IDirectSound3DListener*, Word, Word, Word, DWORD);
    auto* object = *static_cast<void* volatile*>(handle);
    const float* pose = nullptr;
    if (object && listener_source) {
        pose = *reinterpret_cast<const float* const volatile*>(static_cast<std::uint8_t*>(object) + 8);
    }
    if (pose) {
        auto* input = reinterpret_cast<const volatile Word*>(pose);
        const auto orientation_mode = mode;
        auto* listener = listener_source;
        void* const volatile* table = *reinterpret_cast<void** const volatile*>(listener);
        if (orientation_mode == 2) {
            constexpr Word one = 0x3f800000;
            reinterpret_cast<Orientation>(table[13])(listener, 0, 0, one, 0, one, 0, 1);
            auto* target = reinterpret_cast<volatile Word*>(&snapshot);
            target[9] = input[0];
            target[10] = input[1];
            const auto position_z = input[2];
            for (std::uint32_t index = 0; index < 9; ++index) target[index] = input[22 + index];
            target[11] = position_z;
        } else {
            const auto top_z_bits = input[24];
            const float negated_top_x = -pose[27];
            const auto top_y_bits = input[30];
            const auto front_z_bits = input[22];
            Word top_x = 0;
            std::memcpy(&top_x, &negated_top_x, sizeof(top_x));
            const float negated_front_x = -pose[25];
            const auto front_y_bits = input[28];
            Word front_x = 0;
            std::memcpy(&front_x, &negated_front_x, sizeof(front_x));
            reinterpret_cast<Orientation>(table[13])(listener,
                front_x, front_y_bits, front_z_bits, top_x, top_y_bits, top_z_bits, 1);
        }
        const auto position_mode = mode;
        listener = listener_source;
        if (position_mode == 2) {
            table = *reinterpret_cast<void** const volatile*>(listener);
            reinterpret_cast<Vector>(table[14])(listener, 0, 0, 0, 1);
        } else {
            const auto position_z_bits = input[0];
            table = *reinterpret_cast<void** const volatile*>(listener);
            const float negated_position_x = -pose[1];
            const auto position_y_bits = input[2];
            Word position_x = 0;
            std::memcpy(&position_x, &negated_position_x, sizeof(position_x));
            reinterpret_cast<Vector>(table[14])(listener, position_x, position_y_bits, position_z_bits, 1);
        }
        const float* velocity = pose + 3;
        float transformed[3];
        if (mode == 2) {
            transform_listener_vector_005f6dc0(transformed, const_cast<const float*>(snapshot.matrix), velocity);
            velocity = transformed;
        }
        auto* velocity_input = reinterpret_cast<const volatile Word*>(velocity);
        const auto velocity_z_bits = velocity_input[0];
        const float negated_velocity_x = -velocity[1];
        const auto velocity_y_bits = velocity_input[2];
        listener = listener_source;
        table = *reinterpret_cast<void** const volatile*>(listener);
        Word velocity_x = 0;
        std::memcpy(&velocity_x, &negated_velocity_x, sizeof(velocity_x));
        reinterpret_cast<Vector>(table[16])(listener, velocity_x, velocity_y_bits, velocity_z_bits, 1);
    }
    auto* primary = primary_source;
    if (primary) {
        const float requested = volume;
        const float current = applied;
        if (!(requested == current)) {
            Word saved_volume = 0;
            std::memcpy(&saved_volume, &requested, sizeof(saved_volume));
            void* const volatile* primary_table = *reinterpret_cast<void** const volatile*>(primary);
            const auto converted = convert_audio_volume_bits(saved_volume);
            using SetVolume = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
            auto* receiver = primary_source;
            reinterpret_cast<SetVolume>(primary_table[15])(receiver, converted);
            *reinterpret_cast<volatile Word*>(&applied) = saved_volume;
        }
    }
}

}

// === src/menus/audio_backend_two_tables.cpp ===
namespace nr2003::menus {

void* const backend_two_table_006f3c70[5] = {
    reinterpret_cast<void*>(release_backend_two_004f3d20),
    reinterpret_cast<void*>(create_backend_two_buffer_004f3db0),
    reinterpret_cast<void*>(update_backend_two_listener_004f3e10),
    reinterpret_cast<void*>(commit_backend_two_listener_004f3f90),
    reinterpret_cast<void*>(destroy_backend_two_004f4250)
};
void* const audio_backend_base_table_006ff9b4[5] = {
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(destroy_audio_backend_base_006c3990)
};
const GUID listener_iid_006fb200 = {0x279AFA84, 0x4981, 0x11CE,
    {0xA5, 0x21, 0x00, 0x20, 0xAF, 0x0B, 0xE5, 0x60}};

}

// === src/menus/audio_backend_two_pool.cpp ===
namespace nr2003::menus {

AudioBackend* __cdecl allocate_backend_two_004f3d70(std::uint32_t) {
    auto& storage = backend_two_storage_00acc98c;
    auto* first = static_cast<AudioBackend*>(storage.first);
    if (first == storage.last) return nullptr;
    storage.first = first->table;
    return first;
}

void __cdecl free_backend_two_004f3d90(AudioBackend* backend, std::uint32_t) {
    auto& storage = backend_two_storage_00acc98c;
    auto* last = storage.last;
    storage.last = backend;
    std::memcpy(last, &backend, sizeof(backend));
}

void __cdecl initialize_backend_two_pool_004f3c30() {
    auto& storage = backend_two_storage_00acc98c;
    auto* entry = reinterpret_cast<std::uint8_t*>(storage.entries);
    storage.begin = entry;
    storage.bytes = sizeof(storage.entries);
    storage.stride = sizeof(AudioBackend);
    do {
        auto* next = entry + storage.stride;
        std::memcpy(entry, &next, sizeof(next));
        entry += storage.stride;
    } while (entry < reinterpret_cast<std::uint8_t*>(storage.entries) + sizeof(storage.entries));
    entry -= storage.stride;
    void* const zero = nullptr;
    std::memcpy(entry, &zero, sizeof(zero));
    storage.first = storage.begin;
    storage.last = entry;
}

}

// === src/menus/audio_backend_two_startup.cpp ===
namespace nr2003::menus {

void __cdecl finalize_backend_two_pool_004f3c90() {}

std::int32_t __cdecl register_backend_two_pool_exit_004f3c80() {
    return nr2003::core::register_exit_006c4f40(finalize_backend_two_pool_004f3c90);
}

std::int32_t __cdecl start_backend_two_pool_004f3c20() {
    initialize_backend_two_pool_004f3c30();
    return register_backend_two_pool_exit_004f3c80();
}

}

// === src/menus/audio_backend_two_factory.cpp ===
namespace nr2003::menus {

AudioBackend* __cdecl create_audio_backend_004f3ca0() {
    if (backend_two_current_00acc9b4) {
        ++backend_two_references_00acc9b8;
        return backend_two_current_00acc9b4;
    }
    if (open_backend_two_004f3fa0(nr2003::core::main_window_005f50b0(), 1, 1, 22050, 16)) {
        auto* backend = allocate_backend_two_004f3d70(4);
        if (backend) {
            initialize_audio_backend_base_006c3970(backend);
            backend->table = const_cast<void**>(backend_two_table_006f3c70);
            backend_two_current_00acc9b4 = backend;
            backend_two_references_00acc9b8 = 1;
            return backend;
        }
        close_backend_two_004f4150();
    }
    return backend_two_current_00acc9b4;
}

}

// === src/menus/audio_backend_two_native.cpp ===
namespace nr2003::menus {

std::uint8_t __cdecl set_backend_two_format_004f41b0(IDirectSoundBuffer* buffer,
    std::uint16_t tag, std::uint16_t channels, std::uint32_t rate, std::uint16_t bits) {
    if (!buffer) return 0;
    WAVEFORMATEX format{};
    format.wFormatTag = tag;
    format.nChannels = channels;
    format.wBitsPerSample = bits;
    const auto product = static_cast<std::int32_t>(static_cast<std::uint32_t>(channels) * bits);
    format.nBlockAlign = static_cast<std::uint16_t>(product / 8);
    format.nSamplesPerSec = rate;
    format.nAvgBytesPerSec = static_cast<std::uint32_t>(format.nBlockAlign) * rate;
    return buffer->SetFormat(&format) >= 0;
}

std::uint8_t __cdecl open_backend_two_004f3fa0(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    if (backend_two_sound_00acc9a8 && backend_two_primary_00acc9ac) return 1;
    IDirectSound* sound = nullptr;
    if (create_direct_sound_0061bb40(nullptr, &sound, nullptr) < 0) return 0;
    DSCAPS caps{};
    caps.dwSize = sizeof(caps);
    if (sound->GetCaps(&caps) >= 0 && !(caps.dwFlags & 0x20) && sound->SetCooperativeLevel(window, 2) >= 0) {
        DSBUFFERDESC description{};
        description.dwSize = sizeof(description);
        description.dwFlags = 0x91;
        IDirectSoundBuffer* primary = nullptr;
        if (sound->CreateSoundBuffer(&description, &primary, nullptr) >= 0) {
            set_backend_two_format_004f41b0(primary, static_cast<std::uint16_t>(tag),
                static_cast<std::uint16_t>(channels), rate, static_cast<std::uint16_t>(bits));
            if (primary->Play(0, 0, 1) >= 0) {
                backend_two_primary_00acc9ac = primary;
                backend_two_sound_00acc9a8 = sound;
                if (!caps.dwMinSecondarySampleRate) caps.dwMinSecondarySampleRate = 6000;
                if (!caps.dwMaxSecondarySampleRate) caps.dwMaxSecondarySampleRate = 100000;
                set_audio_rate_limits_006c3b10(caps.dwMinSecondarySampleRate, caps.dwMaxSecondarySampleRate);
                primary->QueryInterface(listener_iid_006fb200, reinterpret_cast<void**>(&backend_two_listener_00acc9b0));
                if (backend_two_listener_00acc9b0) backend_two_listener_00acc9b0->SetRolloffFactor(0.5f, 0);
                return 1;
            }
            primary->Release();
        }
    }
    sound->Release();
    return 0;
}

void __cdecl close_backend_two_004f4150() {
    if (backend_two_listener_00acc9b0) {
        backend_two_listener_00acc9b0->Release();
        backend_two_listener_00acc9b0 = nullptr;
    }
    if (backend_two_primary_00acc9ac) {
        backend_two_primary_00acc9ac->Stop();
        backend_two_primary_00acc9ac->Release();
        backend_two_primary_00acc9ac = nullptr;
    }
    if (backend_two_sound_00acc9a8) {
        backend_two_sound_00acc9a8->Release();
        backend_two_sound_00acc9a8 = nullptr;
    }
}

}
