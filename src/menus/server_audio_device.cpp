#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "audio_registration_state.h"
#include "audio_tick.h"
#include "audio_backend_dispatch.h"
#include "audio_backend_three.h"
#include "audio_root_registry.h"
#include "audio_list_lifetime.h"
#include "wave_compressed_lifetime.h"
#include "wave_voice_pool.h"
#include "runtime/rts_startup.h"

#include <cstring>

namespace nr2003::menus::detail {
void update_audio_buffer_voice(void*, const volatile float*, const volatile std::uint8_t&);
}

namespace nr2003::server {

using menus::AudioBackend;
using menus::AudioBuffer;
using menus::AudioChannelList;
using menus::AudioChannelNode;
using menus::AudioChannelNodePool;
using menus::AudioChannelRecord;
using menus::AudioReferenceRingNode;
using menus::AudioRegistrationNodePool;
using menus::AudioRoot;
using menus::AudioRootList;
using menus::AudioRootNode;
using menus::AudioRootNodePool;
using menus::AudioRootPool;
using menus::AudioRootPoolStorage;

extern AudioChannelRecord audio_channels_00a678f0[256];
extern AudioRootList audio_root_lists_00a6aff8[3];
extern AudioChannelList audio_registration_lists_00a6b028[3];
extern AudioRegistrationNodePool audio_registration_node_pool_00fa4da0;
extern AudioRootNodePool audio_root_node_pool_00fa4d20;
extern AudioChannelNodePool audio_channel_node_pool_00fa19c0;
extern menus::AudioChannelQueuePool audio_channel_queue_pool_00fa1ce0;
extern std::uint8_t audio_registration_nodes_once_00fa4d90, audio_root_nodes_once_00fa4d0c;
extern std::uint8_t audio_channel_nodes_once_00fa19b9, audio_channel_queue_once_00fa1cd0;
extern AudioRoot* audio_root_current_00a6b058;
extern AudioReferenceRingNode audio_registration_ring_00a6b060[64];
extern AudioReferenceRingNode* audio_registration_head_00a6b260;
extern AudioReferenceRingNode* audio_registration_tail_00a6b264;
extern AudioReferenceRingNode audio_completed_ring_00a6adf0[64];
extern AudioReferenceRingNode* audio_completed_head_00a6aff0;
extern AudioReferenceRingNode* audio_completed_tail_00a6aff4;
std::int32_t audio_channel_count_00a6b268;
std::uint8_t audio_started_00a6b2b0;
AudioBackend* audio_backend_00a6b2b4;
std::uint32_t audio_min_rate_0075ba9c = 100;
std::uint32_t audio_max_rate_0075baa0 = 100000;
std::uint32_t __fastcall audio_voice_time_active_004f0320(void*);
std::int32_t audio_mode_00a6b2bc;
std::int32_t audio_requested_mode_00a6b2c0;
std::uint8_t audio_mark_first_buffer_00747492 = 1;
std::int32_t audio_special_channel_00747494 = -1;
std::int32_t listener_mode_00747498 = 2;
std::int32_t audio_channel_mode_0074749c = 2;
float audio_volume_0074756c = 1.0f;
float backend_two_volume_applied_00747570 = 1.0f;
float backend_three_volume_applied_00747574 = 1.0f;
float backend_one_volume_applied_00747578 = 1.0f;
std::int32_t audio_voice_capacity_00a6b2c4;

AudioRootPool* audio_root_pool_00acb920;
alignas(8) AudioRootPoolStorage audio_root_storage_00acb928;
extern menus::WaveVoicePool* wave_voice_pool_00a564a0;
extern menus::WaveVoicePoolStorage wave_voice_storage_00a564a8;
extern menus::CompressedWavePool* compressed_wave_pool_00acb91c;
extern menus::CompressedWavePoolStorage compressed_wave_storage_00ac5b68;
extern unsigned char server_zero_state_00760000[0x84f000];

std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
AudioBackend* __cdecl create_audio_backend_004f4790();
AudioBackend* __cdecl create_audio_backend_004f37b0();
AudioBackend* __cdecl create_audio_backend_004f3f10();
HWND __cdecl main_window_005f4bc0();
void __cdecl pure_call_006c45d0();

AudioBuffer* __cdecl allocate_backend_one_buffer_004f4da0(std::uint32_t);
AudioBuffer* __cdecl allocate_backend_two_buffer_004f3dc0(std::uint32_t);
AudioBuffer* __cdecl allocate_backend_three_buffer_004f45b0(std::uint32_t);
AudioBuffer* __fastcall initialize_backend_one_buffer_004f4d60(AudioBuffer*, void*, IDirectSound*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
AudioBuffer* __fastcall initialize_backend_two_buffer_004f3d80(AudioBuffer*, void*, IDirectSound*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
AudioBuffer* __fastcall initialize_backend_three_buffer_004f4520(AudioBuffer*, void*, IDirectSound*,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {

volatile std::uint32_t& audio_reference_count(void* object) {
    return reinterpret_cast<volatile std::uint32_t*>(object)[1];
}

void destroy_audio_object(void* object) {
    auto** table = *reinterpret_cast<void** const volatile*>(object);
    using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
    reinterpret_cast<Destroy>(table[0])(object, nullptr, 1);
}

void release_counted_audio_object(void* object) {
    auto& count = audio_reference_count(object);
    const auto remaining = count - 1;
    count = remaining;
    if (remaining == 0) destroy_audio_object(object);
}

template<class Node>
Node* unlink_audio_node(volatile Node& fields) {
    auto* next = fields.next;
    auto* previous = fields.previous;
    // Either neighbor can be a list sentinel; active channel sentinels are packed.
    std::memcpy(reinterpret_cast<unsigned char*>(next) + offsetof(Node, previous),
        &previous, sizeof(previous));
    auto* preceding = fields.previous;
    next = fields.next;
    std::memcpy(reinterpret_cast<unsigned char*>(preceding) + offsetof(Node, next),
        &next, sizeof(next));
    return previous;
}

void release_root(AudioRoot* root) {
    if (root && --root->references == 0) {
        using Destroy = AudioRoot* (__fastcall*)(AudioRoot*, void*, std::uint8_t);
        reinterpret_cast<Destroy>(root->table[0])(root, nullptr, 1);
    }
}

void clear_active_channels() {
    const auto& channel_count = static_cast<const volatile std::int32_t&>(audio_channel_count_00a6b268);
    for (std::int32_t index = 0; index < channel_count; ++index) {
        auto& storage = audio_channels_00a678f0[index].active;
        auto& list = static_cast<volatile AudioChannelList&>(storage);
        auto* sentinel = reinterpret_cast<AudioChannelNode*>(&storage);
        while (list.count != 0) {
            auto* node = static_cast<AudioChannelNode*>(list.previous);
            if (node == sentinel) continue;
            auto& fields = *static_cast<volatile AudioChannelNode*>(node);
            if (auto* buffer = fields.payload) destroy_audio_object(buffer);
            const auto count = list.count;
            if (count == 0) continue;

            unlink_audio_node(fields);
            auto& pool = *static_cast<volatile AudioChannelNodePool*>(list.pool);
            fields.previous = nullptr;
            fields.next = nullptr;
            auto* free = pool.head;
            list.count = count - 1;
            fields.next = free;
            pool.head = node;
        }
    }
}

}

namespace {

// Use the same Server storage as the native data views and CRT pool initializers.
template<class T, std::uint32_t Address>
volatile T& backend_cell() {
    return *reinterpret_cast<volatile T*>(server_zero_state_00760000 + (Address - 0x00760000));
}

template<std::uint32_t SoundAddress>
struct NativeBackend {
    static auto& sound() { return backend_cell<IDirectSound*, SoundAddress>(); }
    static auto& primary() { return backend_cell<IDirectSoundBuffer*, SoundAddress + 4>(); }
    static auto& listener() { return backend_cell<IDirectSound3DListener*, SoundAddress + 8>(); }
    static auto& current() { return backend_cell<AudioBackend*, SoundAddress + 12>(); }
    static auto& references() { return backend_cell<std::uint32_t, SoundAddress + 16>(); }
};

using BackendOne = NativeBackend<0x00acba78>;
using BackendTwo = NativeBackend<0x00acba18>;
using BackendThree = NativeBackend<0x00acba48>;

const GUID listener_iid = {0x279afa84, 0x4981, 0x11ce, {0xa5, 0x21, 0, 0x20, 0xaf, 0x0b, 0xe5, 0x60}};
const GUID direct_sound_iid = {0x279afa83, 0x4981, 0x11ce, {0xa5, 0x21, 0, 0x20, 0xaf, 0x0b, 0xe5, 0x60}};
const GUID backend_two_class = {0xd8f1eee0, 0xf634, 0x11cf, {0x87, 0, 0, 0xa0, 0x24, 0x5d, 0x91, 0x8b}};
const GUID backend_two_vendor_iid = {0xfb80d1e0, 0x98d3, 0x11d1, {0x90, 0xfb, 0, 0x60, 0x08, 0xa1, 0xf4, 0x41}};
const GUID backend_three_class = {0x4ff53b81, 0x1ce0, 0x11d3, {0xaa, 0xb8, 0, 0xa0, 0xc9, 0x59, 0x49, 0xd5}};
const GUID backend_three_fallback_class = {0x47d4d946, 0x62e8, 0x11cf, {0x93, 0xbc, 0x44, 0x45, 0x53, 0x54, 0, 0}};

struct VendorCaps {
    DWORD size;
    DWORD version;
    DWORD reserved[3];
};
NR_ASSERT_LAYOUT_32((sizeof(VendorCaps) == 20), "");

struct LegacyBufferDescription {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwBufferBytes;
    DWORD dwReserved;
    WAVEFORMATEX* lpwfxFormat;
};
NR_ASSERT_LAYOUT_32((sizeof(LegacyBufferDescription) == 20), "");

template<std::uint32_t Address>
AudioBackend* allocate_backend() {
    auto& pool = backend_cell<menus::BackendTwoPoolStorage, Address>();
    auto* first = static_cast<AudioBackend*>(pool.first);
    if (first == pool.last) return nullptr;
    pool.first = static_cast<volatile AudioBackend*>(first)->table;
    return first;
}

template<std::uint32_t Address>
void free_backend(AudioBackend* backend) {
    auto& pool = backend_cell<menus::BackendTwoPoolStorage, Address>();
    auto* last = static_cast<volatile AudioBackend*>(pool.last);
    pool.last = backend;
    last->table = reinterpret_cast<void**>(backend);
}

AudioBuffer* allocate_secondary_buffer() {
    auto* pool = backend_cell<menus::AudioBufferPool*, 0x00f9ce60>();
    auto* first = pool->first;
    if (first == pool->last) return nullptr;
    std::memcpy(&pool->first, first, sizeof(first));
    return static_cast<AudioBuffer*>(first);
}

void free_secondary_buffer(AudioBuffer* buffer) {
    auto* pool = backend_cell<menus::AudioBufferPool*, 0x00f9ce60>();
    auto* last = pool->last;
    pool->last = buffer;
    std::memcpy(last, &buffer, sizeof(buffer));
}

template<class Backend>
void close_backend() {
    if (auto* listener = Backend::listener()) {
        listener->Release();
        Backend::listener() = nullptr;
    }
    if (auto* primary = Backend::primary()) {
        primary->Stop();
        Backend::primary()->Release();
        Backend::primary() = nullptr;
    }
    if (auto* sound = Backend::sound()) {
        sound->Release();
        Backend::sound() = nullptr;
    }
}

template<class Backend>
void commit_backend_listener() {
    if (auto* listener = Backend::listener()) listener->CommitDeferredSettings();
}

template<class Backend>
void update_server_listener(void* handle, volatile float& applied) {
    menus::update_backend_listener(handle, Backend::listener(), Backend::primary(), listener_mode_00747498,
        backend_cell<menus::ListenerSnapshot, 0x00f9ce2c>(), audio_volume_0074756c, applied);
}

} // namespace

// Stock 006C3620 updates the rate limits shared by the three Server backends.
void __cdecl set_audio_rate_limits_006c3620(std::uint32_t minimum, std::uint32_t maximum) {
    static_cast<volatile std::uint32_t&>(audio_min_rate_0075ba9c) = minimum;
    static_cast<volatile std::uint32_t&>(audio_max_rate_0075baa0) = maximum;
}

HRESULT __stdcall direct_sound_fallback_0061b340(const GUID* device, IDirectSound** output, IUnknown* outer) {
    return ::DirectSoundCreate(device, output, outer);
}

// The vendor branch returns 1 or 2, not the Initialize result. Stock does not
// release the vendor interface or clear the output again before its fallback.
HRESULT __stdcall create_direct_sound_0061b650(const GUID* device, IDirectSound** output, IUnknown* outer) {
    if (!output) return E_INVALIDARG;
    *output = nullptr;
    ::CoInitialize(nullptr);
    if (::CoCreateInstance(backend_two_class, outer, CLSCTX_INPROC_SERVER,
            direct_sound_iid, reinterpret_cast<void**>(output)) >= 0) {
        HRESULT result = 2;
        IUnknown* vendor = nullptr;
        if ((*output)->QueryInterface(backend_two_vendor_iid, reinterpret_cast<void**>(&vendor)) >= 0) {
            VendorCaps caps{sizeof(VendorCaps), 0, {}};
            using GetCaps = HRESULT (__stdcall*)(IUnknown*, VendorCaps*);
            using SetVersion = HRESULT (__stdcall*)(IUnknown*, DWORD);
            reinterpret_cast<GetCaps>((*reinterpret_cast<void** const volatile*>(vendor))[10])(vendor, &caps);
            if (caps.version >= 12) result = 1;
            reinterpret_cast<SetVersion>((*reinterpret_cast<void** const volatile*>(vendor))[9])(vendor, 12);
        }
        if (*output && (*output)->Initialize(device) >= 0) return result;
    }
    return direct_sound_fallback_0061b340(device, output, outer);
}

namespace {

// All three format setters have identical bytes.
std::uint8_t set_backend_format(IDirectSoundBuffer* buffer,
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

} // namespace

std::uint8_t __cdecl set_backend_one_format_004f4ca0(IDirectSoundBuffer* buffer,
    std::uint16_t tag, std::uint16_t channels, std::uint32_t rate, std::uint16_t bits) {
    return set_backend_format(buffer, tag, channels, rate, bits);
}

std::uint8_t __cdecl set_backend_two_format_004f3cc0(IDirectSoundBuffer* buffer,
    std::uint16_t tag, std::uint16_t channels, std::uint32_t rate, std::uint16_t bits) {
    return set_backend_format(buffer, tag, channels, rate, bits);
}

std::uint8_t __cdecl set_backend_three_format_004f4460(IDirectSoundBuffer* buffer,
    std::uint16_t tag, std::uint16_t channels, std::uint32_t rate, std::uint16_t bits) {
    return set_backend_format(buffer, tag, channels, rate, bits);
}

namespace {

template<class Backend, class Description, auto Create, auto SetFormat>
std::uint8_t open_backend(HWND window, std::uint32_t tag, std::uint32_t channels,
    std::uint32_t rate, std::uint32_t bits) {
    if (Backend::sound() && Backend::primary()) return 1;

    IDirectSound* volatile sound = nullptr;
    if (!Create(const_cast<IDirectSound**>(&sound))) return 0;
    DSCAPS caps{};
    caps.dwSize = sizeof caps;
    if (sound->GetCaps(&caps) >= 0 && !(caps.dwFlags & DSCAPS_EMULDRIVER) &&
            sound->SetCooperativeLevel(window, DSSCL_PRIORITY) >= 0) {
        Description description{};
        description.dwSize = sizeof description;
        description.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D | DSBCAPS_CTRLVOLUME;
        IDirectSoundBuffer* volatile primary = nullptr;
        if (sound->CreateSoundBuffer(reinterpret_cast<const DSBUFFERDESC*>(&description),
                const_cast<IDirectSoundBuffer**>(&primary), nullptr) >= 0) {
            SetFormat(primary, static_cast<std::uint16_t>(tag),
                static_cast<std::uint16_t>(channels), rate, static_cast<std::uint16_t>(bits));
            if (primary->Play(0, 0, DSBPLAY_LOOPING) >= 0) {
                Backend::primary() = primary;
                Backend::sound() = sound;
                set_audio_rate_limits_006c3620(caps.dwMinSecondarySampleRate ? caps.dwMinSecondarySampleRate : 6000,
                    caps.dwMaxSecondarySampleRate ? caps.dwMaxSecondarySampleRate : 100000);
                primary->QueryInterface(listener_iid,
                    const_cast<void**>(reinterpret_cast<void* volatile*>(&Backend::listener())));
                Backend::listener()->SetRolloffFactor(0.5f, DS3D_IMMEDIATE);
                return 1;
            }
            primary->Release();
        }
    }
    sound->Release();
    return 0;
}

bool create_backend_one_sound(IDirectSound** output) {
    return direct_sound_fallback_0061b340(nullptr, output, nullptr) >= 0;
}

bool create_backend_two_sound(IDirectSound** output) {
    return create_direct_sound_0061b650(nullptr, output, nullptr) >= 0;
}

bool create_backend_three_sound(IDirectSound** output) {
    ::CoInitialize(nullptr);
    if (::CoCreateInstance(backend_three_class, nullptr, CLSCTX_INPROC_SERVER,
            direct_sound_iid, reinterpret_cast<void**>(output)) < 0 &&
        ::CoCreateInstance(backend_three_fallback_class, nullptr, CLSCTX_INPROC_SERVER,
            direct_sound_iid, reinterpret_cast<void**>(output)) < 0) return false;
    if ((*output)->Initialize(nullptr) == 0) return true;
    (*output)->Release();
    return false;
}

} // namespace

std::uint8_t __cdecl open_backend_one_004f4a90(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    return open_backend<BackendOne, DSBUFFERDESC, create_backend_one_sound, set_backend_one_format_004f4ca0>(
        window, tag, channels, rate, bits);
}

std::uint8_t __cdecl open_backend_two_004f3ab0(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    return open_backend<BackendTwo, DSBUFFERDESC, create_backend_two_sound, set_backend_two_format_004f3cc0>(
        window, tag, channels, rate, bits);
}

std::uint8_t __cdecl open_backend_three_004f4210(HWND window, std::uint32_t tag,
    std::uint32_t channels, std::uint32_t rate, std::uint32_t bits) {
    return open_backend<BackendThree, LegacyBufferDescription, create_backend_three_sound, set_backend_three_format_004f4460>(
        window, tag, channels, rate, bits);
}

void __cdecl close_backend_one_004f4c40() { close_backend<BackendOne>(); }
void __cdecl close_backend_two_004f3c60() { close_backend<BackendTwo>(); }
void __cdecl close_backend_three_004f4400() {
    close_backend<BackendThree>();
    ::CoUninitialize();
}

namespace {

template<class Backend, auto Close>
void release_backend(AudioBackend* backend) {
    if (backend != Backend::current()) return;
    const auto remaining = Backend::references() - 1;
    Backend::references() = remaining;
    if (remaining != 0) return;
    Close();
    if (auto* receiver = Backend::current()) {
        auto** table = static_cast<volatile AudioBackend*>(receiver)->table;
        using Destroy = AudioBackend* (__fastcall*)(AudioBackend*, void*, std::uint8_t);
        reinterpret_cast<Destroy>(table[4])(receiver, nullptr, 1);
    }
    Backend::current() = nullptr;
}

} // namespace

void __fastcall release_backend_one_004f4810(AudioBackend* backend) {
    release_backend<BackendOne, close_backend_one_004f4c40>(backend);
}

void __fastcall release_backend_two_004f3830(AudioBackend* backend) {
    release_backend<BackendTwo, close_backend_two_004f3c60>(backend);
}

void __fastcall release_backend_three_004f3f90(AudioBackend* backend) {
    release_backend<BackendThree, close_backend_three_004f4400>(backend);
}

void __fastcall update_backend_one_listener_004f4900(AudioBackend*, void*, void* handle) {
    update_server_listener<BackendOne>(handle, backend_one_volume_applied_00747578);
}

void __fastcall update_backend_two_listener_004f3920(AudioBackend*, void*, void* handle) {
    update_server_listener<BackendTwo>(handle, backend_two_volume_applied_00747570);
}

void __fastcall update_backend_three_listener_004f4080(AudioBackend*, void*, void* handle) {
    update_server_listener<BackendThree>(handle, backend_three_volume_applied_00747574);
}

void __fastcall commit_backend_one_listener_004f4a80(AudioBackend*) { commit_backend_listener<BackendOne>(); }
void __fastcall commit_backend_two_listener_004f3aa0(AudioBackend*) { commit_backend_listener<BackendTwo>(); }
void __fastcall commit_backend_three_listener_004f4200(AudioBackend*) { commit_backend_listener<BackendThree>(); }

AudioBackend* __cdecl allocate_backend_one_004f4860(std::uint32_t) { return allocate_backend<0x00acba5c>(); }
AudioBackend* __cdecl allocate_backend_two_004f3880(std::uint32_t) { return allocate_backend<0x00acb9fc>(); }
AudioBackend* __cdecl allocate_backend_three_004f3fe0(std::uint32_t) { return allocate_backend<0x00acba2c>(); }

void __cdecl free_backend_one_004f4880(AudioBackend* backend, std::uint32_t) { free_backend<0x00acba5c>(backend); }
void __cdecl free_backend_two_004f38a0(AudioBackend* backend, std::uint32_t) { free_backend<0x00acb9fc>(backend); }
void __cdecl free_backend_three_004f4000(AudioBackend* backend, std::uint32_t) { free_backend<0x00acba2c>(backend); }

// 004F4DA0, 004F3DC0, 004F45B0 and 006C3AC0 share one pool.
AudioBuffer* __cdecl allocate_backend_one_buffer_004f4da0(std::uint32_t) { return allocate_secondary_buffer(); }
AudioBuffer* __cdecl allocate_backend_two_buffer_004f3dc0(std::uint32_t) { return allocate_secondary_buffer(); }
AudioBuffer* __cdecl allocate_backend_three_buffer_004f45b0(std::uint32_t) { return allocate_secondary_buffer(); }
AudioBuffer* __cdecl allocate_native_audio_buffer_006c3ac0(std::uint32_t) { return allocate_secondary_buffer(); }

void __cdecl free_backend_one_buffer_004f4dc0(AudioBuffer* buffer, std::uint32_t) { free_secondary_buffer(buffer); }
void __cdecl free_backend_two_buffer_004f3de0(AudioBuffer* buffer, std::uint32_t) { free_secondary_buffer(buffer); }
void __cdecl free_backend_three_buffer_004f45d0(AudioBuffer* buffer, std::uint32_t) { free_secondary_buffer(buffer); }
void __cdecl free_native_audio_buffer_006c3ae0(AudioBuffer* buffer, std::uint32_t) { free_secondary_buffer(buffer); }

std::int32_t __cdecl task_get_rate_005f7760();

void __fastcall open_native_audio_buffer_006c37b0(AudioBuffer* buffer, void*, std::uint8_t start, std::uint8_t spatial) {
    menus::detail::open_native_audio_buffer<task_get_rate_005f7760>(buffer, start, spatial);
}

// 006C3D10 reopens with the Server scheduler rate, not Main's.
void __fastcall restore_native_audio_buffer_006c3d10(AudioBuffer* buffer) {
    menus::detail::restore_native_audio_buffer<open_native_audio_buffer_006c37b0>(buffer);
}

std::uint8_t __fastcall attach_audio_buffer_voice_006c4160(AudioBuffer*, void*, void**);
void __fastcall detach_audio_buffer_voice_006c41b0(AudioBuffer*);
extern std::uint8_t audio_spatial_fade_00747490;

// 006C41E0 uses the Server channel gains and fade switch.
void __fastcall update_audio_buffer_voice_006c41e0(AudioBuffer* buffer) {
    menus::detail::update_audio_buffer_voice(buffer,
        &backend_cell<float, 0x00a563a0>(), audio_spatial_fade_00747490);
}

std::uint8_t __fastcall set_audio_buffer_volume_006c3b00(AudioBuffer*, void*, float);
std::uint32_t __cdecl convert_audio_rate_006c3640(float);
std::int32_t __cdecl convert_audio_pan_006c36c0(float);

// 006C3B30 and 006C3B60 capture the native table before running the converter.
std::uint8_t __fastcall set_audio_buffer_rate_006c3b30(AudioBuffer* storage, void*, float rate) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    if (!native) return 1;
    auto** table = *reinterpret_cast<void** const volatile*>(native);
    const auto frequency = convert_audio_rate_006c3640(rate);
    using SetFrequency = HRESULT (__stdcall*)(IDirectSoundBuffer*, DWORD);
    return reinterpret_cast<SetFrequency>(table[17])(native, frequency) >= 0;
}

std::uint8_t __fastcall set_audio_buffer_pan_006c3b60(AudioBuffer* storage, void*, float pan) {
    auto* native = static_cast<volatile AudioBuffer*>(storage)->native;
    if (!native) return 1;
    auto** table = *reinterpret_cast<void** const volatile*>(native);
    const auto converted = convert_audio_pan_006c36c0(pan);
    using SetPan = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
    return reinterpret_cast<SetPan>(table[16])(native, converted) >= 0;
}

// 006C3B90 and 006C3C30 use the Server listener pose and mode.
std::uint8_t __fastcall set_audio_buffer_position_006c3b90(AudioBuffer* buffer, void*, const float* input) {
    return menus::detail::set_audio_buffer_position(buffer, input,
        listener_mode_00747498, backend_cell<menus::ListenerSnapshot, 0x00f9ce2c>());
}

std::uint8_t __fastcall set_audio_buffer_velocity_006c3c30(AudioBuffer* buffer, void*, const float* input) {
    return menus::detail::set_audio_buffer_velocity(buffer, input,
        listener_mode_00747498, backend_cell<menus::ListenerSnapshot, 0x00f9ce2c>());
}

std::uint8_t __fastcall set_audio_buffer_distance_006c3ca0(AudioBuffer*, void*, float);
void __fastcall disable_audio_buffer_spatial_006c3cd0(AudioBuffer*);
void __fastcall enable_audio_buffer_spatial_006c3cf0(AudioBuffer*);
std::uint32_t __fastcall process_native_audio_buffer_006c3d80(AudioBuffer*);
long double __fastcall audio_buffer_relative_rate_004f3e40(AudioBuffer*);
std::uint8_t __fastcall set_backend_three_gain_004f45f0(AudioBuffer*, void*, float);
std::uint8_t __fastcall prepare_backend_three_properties_004f4640(AudioBuffer*);
extern const GUID audio_property_iid_006fa1b0;
extern const GUID backend_three_buffer_properties_006f9ab0;

extern void* const audio_buffer_base_table_006fea20[19];
extern void* const native_audio_buffer_table_006fe9d0[19];

AudioBuffer* __fastcall initialize_audio_buffer_base_006c4100(AudioBuffer* storage, void*,
    std::uint32_t mode, std::uint8_t looping) {
    auto& buffer = *static_cast<volatile AudioBuffer*>(storage);
    buffer.voice = nullptr;
    buffer.volume = 0;
    buffer.rate = 1;
    buffer.actual_rate = 1;
    buffer.pan = 0;
    buffer.blend = 1;
    buffer.flag_1c = 0;
    buffer.flag_1d = 0;
    buffer.gain = 0;
    buffer.looping = looping;
    buffer.mode = mode;
    buffer.table = const_cast<void**>(audio_buffer_base_table_006fea20);
    return storage;
}

AudioBuffer* __fastcall initialize_native_audio_buffer_006c39f0(AudioBuffer* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint8_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint8_t spatial) {
    if (!spatial && mode == 2) mode = 1;
    initialize_audio_buffer_base_006c4100(storage, nullptr, mode, looping);
    auto& buffer = *static_cast<volatile AudioBuffer*>(storage);
    buffer.ticks = ticks;
    buffer.device = device;
    buffer.value_40 = value_40;
    buffer.native = nullptr;
    buffer.spatial = nullptr;
    buffer.bytes = 0;
    buffer.cursor = 0;
    buffer.flag_3b = 0;
    buffer.value_44 = value_44;
    buffer.channels = 1;
    buffer.property = nullptr;
    buffer.flag_4e = 0;
    buffer.table = const_cast<void**>(native_audio_buffer_table_006fe9d0);
    open_native_audio_buffer_006c37b0(storage, nullptr, 1, spatial);
    return storage;
}

void __fastcall dispose_audio_buffer_base_006c4140(AudioBuffer* storage) {
    auto& buffer = *static_cast<volatile AudioBuffer*>(storage);
    buffer.table = const_cast<void**>(audio_buffer_base_table_006fea20);
    if (auto* voice = buffer.voice) release_counted_audio_object(voice);
}

void __fastcall dispose_native_audio_buffer_006c3a70(AudioBuffer* storage) {
    auto& buffer = *static_cast<volatile AudioBuffer*>(storage);
    auto* native = buffer.native;
    buffer.table = const_cast<void**>(native_audio_buffer_table_006fe9d0);
    if (native) {
        native->Release();
        buffer.native = nullptr;
    }
    if (auto* spatial = buffer.spatial) {
        spatial->Release();
        buffer.spatial = nullptr;
    }
    if (auto* property = buffer.property) property->Release();
    dispose_audio_buffer_base_006c4140(storage);
}

namespace {

void** __fastcall audio_buffer_voice_slot_004f3e00(AudioBuffer* buffer) { return &buffer->voice; }
void __fastcall mark_audio_buffer_004f3e10(AudioBuffer* buffer) { buffer->flag_1c = 1; }
std::uint8_t __fastcall audio_buffer_ready_004f3e20(AudioBuffer*) { return 1; }
std::uint8_t __fastcall accept_audio_buffer_gain_004f3e30(AudioBuffer*, void*, float) { return 1; }
void __fastcall restore_audio_buffer_base_006c4450(AudioBuffer*) {}
float __fastcall audio_buffer_base_rate_006c4460(AudioBuffer* buffer) { return buffer->rate; }

AudioBuffer* __fastcall destroy_audio_buffer_base_006c4470(AudioBuffer* buffer, void*, std::uint8_t flags) {
    dispose_audio_buffer_base_006c4140(buffer);
    // 00401CF0 tail-calls the Server RTS free only for a non-null pointer.
    if ((flags & 1) && buffer) ::_memFree(buffer);
    return buffer;
}

template<void (__cdecl* Free)(AudioBuffer*, std::uint32_t)>
AudioBuffer* destroy_pooled_buffer(AudioBuffer* buffer, std::uint8_t flags) {
    dispose_native_audio_buffer_006c3a70(buffer);
    if (flags & 1) Free(buffer, sizeof(AudioBuffer));
    return buffer;
}

AudioBuffer* __fastcall destroy_native_audio_buffer_006c40e0(AudioBuffer* buffer, void*, std::uint8_t flags) {
    return destroy_pooled_buffer<free_native_audio_buffer_006c3ae0>(buffer, flags);
}

AudioBuffer* __fastcall destroy_backend_one_buffer_004f4de0(AudioBuffer* buffer, void*, std::uint8_t flags) {
    return destroy_pooled_buffer<free_backend_one_buffer_004f4dc0>(buffer, flags);
}

AudioBuffer* __fastcall destroy_backend_two_buffer_004f3e70(AudioBuffer* buffer, void*, std::uint8_t flags) {
    return destroy_pooled_buffer<free_backend_two_buffer_004f3de0>(buffer, flags);
}

AudioBuffer* __fastcall destroy_backend_three_buffer_004f46f0(AudioBuffer* buffer, void*, std::uint8_t flags) {
    return destroy_pooled_buffer<free_backend_three_buffer_004f45d0>(buffer, flags);
}

} // namespace

#define BUFFER_COMMON_SLOTS \
    reinterpret_cast<void*>(attach_audio_buffer_voice_006c4160), \
    reinterpret_cast<void*>(detach_audio_buffer_voice_006c41b0), \
    reinterpret_cast<void*>(audio_buffer_voice_slot_004f3e00), \
    reinterpret_cast<void*>(update_audio_buffer_voice_006c41e0), \
    reinterpret_cast<void*>(mark_audio_buffer_004f3e10)
#define BUFFER_NATIVE_SLOTS(ready, gain) \
    reinterpret_cast<void*>(restore_native_audio_buffer_006c3d10), \
    reinterpret_cast<void*>(ready), \
    reinterpret_cast<void*>(set_audio_buffer_volume_006c3b00), \
    reinterpret_cast<void*>(set_audio_buffer_rate_006c3b30), \
    reinterpret_cast<void*>(set_audio_buffer_pan_006c3b60), \
    reinterpret_cast<void*>(set_audio_buffer_position_006c3b90), \
    reinterpret_cast<void*>(set_audio_buffer_velocity_006c3c30), \
    reinterpret_cast<void*>(set_audio_buffer_distance_006c3ca0), \
    reinterpret_cast<void*>(gain), \
    reinterpret_cast<void*>(disable_audio_buffer_spatial_006c3cd0), \
    reinterpret_cast<void*>(enable_audio_buffer_spatial_006c3cf0), \
    reinterpret_cast<void*>(process_native_audio_buffer_006c3d80), \
    reinterpret_cast<void*>(audio_buffer_relative_rate_004f3e40)

void* const audio_buffer_base_table_006fea20[19] = {
    reinterpret_cast<void*>(destroy_audio_buffer_base_006c4470), BUFFER_COMMON_SLOTS,
    reinterpret_cast<void*>(restore_audio_buffer_base_006c4450),
    reinterpret_cast<void*>(pure_call_006c45d0), reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(pure_call_006c45d0), reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(pure_call_006c45d0), reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(pure_call_006c45d0), reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(pure_call_006c45d0), reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(audio_buffer_base_rate_006c4460)};
void* const native_audio_buffer_table_006fe9d0[19] = {
    reinterpret_cast<void*>(destroy_native_audio_buffer_006c40e0), BUFFER_COMMON_SLOTS,
    BUFFER_NATIVE_SLOTS(audio_buffer_ready_004f3e20, accept_audio_buffer_gain_004f3e30)};
static void* const backend_one_buffer_table_006f2d48[19] = {
    reinterpret_cast<void*>(destroy_backend_one_buffer_004f4de0), BUFFER_COMMON_SLOTS,
    BUFFER_NATIVE_SLOTS(audio_buffer_ready_004f3e20, accept_audio_buffer_gain_004f3e30)};
static void* const backend_two_buffer_table_006f2c88[19] = {
    reinterpret_cast<void*>(destroy_backend_two_buffer_004f3e70), BUFFER_COMMON_SLOTS,
    BUFFER_NATIVE_SLOTS(audio_buffer_ready_004f3e20, accept_audio_buffer_gain_004f3e30)};
static void* const backend_three_buffer_table_006f2ce8[19] = {
    reinterpret_cast<void*>(destroy_backend_three_buffer_004f46f0), BUFFER_COMMON_SLOTS,
    BUFFER_NATIVE_SLOTS(prepare_backend_three_properties_004f4640, set_backend_three_gain_004f45f0)};

#undef BUFFER_COMMON_SLOTS
#undef BUFFER_NATIVE_SLOTS

AudioBuffer* __fastcall initialize_backend_one_buffer_004f4d60(AudioBuffer* buffer, void*, IDirectSound* device,
    std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint32_t spatial) {
    initialize_native_audio_buffer_006c39f0(buffer, nullptr, device, mode,
        static_cast<std::uint8_t>(looping), ticks, value_40, value_44, static_cast<std::uint8_t>(spatial));
    static_cast<volatile AudioBuffer*>(buffer)->table = const_cast<void**>(backend_one_buffer_table_006f2d48);
    return buffer;
}

AudioBuffer* __fastcall initialize_backend_two_buffer_004f3d80(AudioBuffer* buffer, void*, IDirectSound* device,
    std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint32_t spatial) {
    initialize_native_audio_buffer_006c39f0(buffer, nullptr, device, mode,
        static_cast<std::uint8_t>(looping), ticks, value_40, value_44, static_cast<std::uint8_t>(spatial));
    static_cast<volatile AudioBuffer*>(buffer)->table = const_cast<void**>(backend_two_buffer_table_006f2c88);
    return buffer;
}

// 004F4520 checks whether the property can be written before setting the gain.
AudioBuffer* __fastcall initialize_backend_three_buffer_004f4520(AudioBuffer* storage, void*, IDirectSound* device,
    std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks, std::uint32_t value_40,
    std::uint32_t value_44, std::uint32_t spatial) {
    initialize_native_audio_buffer_006c39f0(storage, nullptr, device, mode,
        static_cast<std::uint8_t>(looping), ticks, value_40, value_44, static_cast<std::uint8_t>(spatial));
    auto& buffer = *static_cast<volatile AudioBuffer*>(storage);
    auto* native = buffer.native;
    buffer.table = const_cast<void**>(backend_three_buffer_table_006f2ce8);
    if (native) native->QueryInterface(audio_property_iid_006fa1b0,
        const_cast<void**>(reinterpret_cast<void* volatile*>(&buffer.property)));
    auto* property = buffer.property;
    buffer.flag_4e = 0;
    if (property) {
        DWORD support = 0;
        using QuerySupport = HRESULT (__stdcall*)(IUnknown*, const GUID&, DWORD, DWORD*);
        auto** table = *reinterpret_cast<void** const volatile*>(property);
        const auto result = reinterpret_cast<QuerySupport>(table[5])(property,
            backend_three_buffer_properties_006f9ab0, 4, &support);
        if (result >= 0 && (support & 2)) buffer.flag_4e = 1;
    }
    set_backend_three_gain_004f45f0(storage, nullptr, buffer.gain);
    return storage;
}

static void __cdecl finish_secondary_buffer_pool_006c3780() {}

// 006C3710 initializes 64 packed entries. The last entry is the free-list sentinel.
void __cdecl start_secondary_buffer_pool_006c3710() {
    auto& pool = backend_cell<menus::AudioBufferPool, 0x00f9ce68>();
    auto* entry = server_zero_state_00760000 + (0x00f9ce68 - 0x00760000) +
        offsetof(menus::AudioBufferPool, entries);
    pool.begin = entry;
    pool.bytes = sizeof(pool.entries);
    pool.stride = sizeof(AudioBuffer);
    for (unsigned i = 1; i < sizeof(pool.entries) / sizeof(AudioBuffer); ++i) {
        auto* next = entry + sizeof(AudioBuffer);
        std::memcpy(entry, &next, sizeof(next));
        entry = next;
    }
    const std::uint32_t zero = 0;
    std::memcpy(entry, &zero, sizeof(zero));
    pool.first = pool.begin;
    pool.last = entry;
    register_exit_006c4a50(finish_secondary_buffer_pool_006c3780);
}

// 006C3790, 006C37A0. The pool is published in the next CRT slot.
void __cdecl bind_secondary_buffer_pool_006c3790() {
    backend_cell<menus::AudioBufferPool*, 0x00f9ce60>() =
        const_cast<menus::AudioBufferPool*>(&backend_cell<menus::AudioBufferPool, 0x00f9ce68>());
}

namespace {

AudioBackend* __fastcall delete_audio_backend_base_006c34a0(AudioBackend*, void*, std::uint8_t);

void* const backend_base_table_006fe9b4[]{
    reinterpret_cast<void*>(pure_call_006c45d0), reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(pure_call_006c45d0), reinterpret_cast<void*>(pure_call_006c45d0),
    reinterpret_cast<void*>(delete_audio_backend_base_006c34a0),
};

void install_backend_table(AudioBackend* backend, void* const* methods) {
    static_cast<volatile AudioBackend*>(backend)->table = const_cast<void**>(methods);
}

AudioBackend* __fastcall initialize_audio_backend_base_006c3480(AudioBackend* backend) {
    install_backend_table(backend, backend_base_table_006fe9b4);
    return backend;
}

void __fastcall dispose_audio_backend_base_006c3490(AudioBackend* backend) {
    install_backend_table(backend, backend_base_table_006fe9b4);
}

AudioBackend* __fastcall delete_audio_backend_base_006c34a0(AudioBackend* backend, void*, std::uint8_t flags) {
    dispose_audio_backend_base_006c3490(backend);
    if (flags & 1u) ::_memFree(backend);
    return backend;
}

template<class Backend, auto Allocate, auto Initialize>
AudioBuffer* create_backend_buffer(std::uint32_t mode, std::uint32_t looping, std::uint32_t ticks,
    std::uint32_t value40, std::uint32_t value44, std::uint32_t spatial) {
    auto* storage = Allocate(sizeof(AudioBuffer));
    if (!storage) return nullptr;
    auto* buffer = Initialize(storage, nullptr, Backend::sound(), mode, looping, ticks, value40, value44, spatial);
    if (!buffer) return nullptr;
    if (static_cast<volatile AudioBuffer*>(buffer)->native) return buffer;
    destroy_audio_object(buffer);
    return nullptr;
}

template<void* const* Table, auto Free>
AudioBackend* delete_pooled_backend(AudioBackend* backend, std::uint8_t flags) {
    install_backend_table(backend, Table);
    dispose_audio_backend_base_006c3490(backend);
    if (flags & 1u) Free(backend, sizeof(AudioBackend));
    return backend;
}

template<class Backend, auto Open, auto Allocate, auto Close>
AudioBackend* create_backend(void* const* methods) {
    if (auto* backend = Backend::current()) {
        ++Backend::references();
        return backend;
    }
    if (Open(main_window_005f4bc0(), 1, 1, 22050, 16)) {
        if (auto* backend = Allocate(sizeof(AudioBackend))) {
            initialize_audio_backend_base_006c3480(backend);
            install_backend_table(backend, methods);
            Backend::current() = backend;
            Backend::references() = 1;
            return backend;
        }
        Close();
    }
    return Backend::current();
}

AudioBuffer* __fastcall create_backend_one_buffer_004f48a0(AudioBackend*, void*, std::uint32_t mode,
    std::uint32_t looping, std::uint32_t ticks, std::uint32_t value40, std::uint32_t value44, std::uint32_t spatial) {
    return create_backend_buffer<BackendOne, allocate_backend_one_buffer_004f4da0,
        initialize_backend_one_buffer_004f4d60>(mode, looping, ticks, value40, value44, spatial);
}

AudioBuffer* __fastcall create_backend_two_buffer_004f38c0(AudioBackend*, void*, std::uint32_t mode,
    std::uint32_t looping, std::uint32_t ticks, std::uint32_t value40, std::uint32_t value44, std::uint32_t spatial) {
    return create_backend_buffer<BackendTwo, allocate_backend_two_buffer_004f3dc0,
        initialize_backend_two_buffer_004f3d80>(mode, looping, ticks, value40, value44, spatial);
}

AudioBuffer* __fastcall create_backend_three_buffer_004f4020(AudioBackend*, void*, std::uint32_t mode,
    std::uint32_t looping, std::uint32_t ticks, std::uint32_t value40, std::uint32_t value44, std::uint32_t spatial) {
    return create_backend_buffer<BackendThree, allocate_backend_three_buffer_004f45b0,
        initialize_backend_three_buffer_004f4520>(mode, looping, ticks, value40, value44, spatial);
}

extern void* const backend_one_table_006f2d34[5];
extern void* const backend_two_table_006f2c70[5];
extern void* const backend_three_table_006f2cd4[5];

AudioBackend* __fastcall delete_backend_one_004f4d40(AudioBackend* backend, void*, std::uint8_t flags) {
    return delete_pooled_backend<backend_one_table_006f2d34, free_backend_one_004f4880>(backend, flags);
}

AudioBackend* __fastcall delete_backend_two_004f3d60(AudioBackend* backend, void*, std::uint8_t flags) {
    return delete_pooled_backend<backend_two_table_006f2c70, free_backend_two_004f38a0>(backend, flags);
}

AudioBackend* __fastcall delete_backend_three_004f4500(AudioBackend* backend, void*, std::uint8_t flags) {
    return delete_pooled_backend<backend_three_table_006f2cd4, free_backend_three_004f4000>(backend, flags);
}

void* const backend_one_table_006f2d34[]{
    reinterpret_cast<void*>(release_backend_one_004f4810), reinterpret_cast<void*>(create_backend_one_buffer_004f48a0),
    reinterpret_cast<void*>(update_backend_one_listener_004f4900), reinterpret_cast<void*>(commit_backend_one_listener_004f4a80),
    reinterpret_cast<void*>(delete_backend_one_004f4d40),
};
void* const backend_two_table_006f2c70[]{
    reinterpret_cast<void*>(release_backend_two_004f3830), reinterpret_cast<void*>(create_backend_two_buffer_004f38c0),
    reinterpret_cast<void*>(update_backend_two_listener_004f3920), reinterpret_cast<void*>(commit_backend_two_listener_004f3aa0),
    reinterpret_cast<void*>(delete_backend_two_004f3d60),
};
void* const backend_three_table_006f2cd4[]{
    reinterpret_cast<void*>(release_backend_three_004f3f90), reinterpret_cast<void*>(create_backend_three_buffer_004f4020),
    reinterpret_cast<void*>(update_backend_three_listener_004f4080), reinterpret_cast<void*>(commit_backend_three_listener_004f4200),
    reinterpret_cast<void*>(delete_backend_three_004f4500),
};

}

AudioBackend* __cdecl create_audio_backend_004f4790() {
    return create_backend<BackendOne, open_backend_one_004f4a90, allocate_backend_one_004f4860,
        close_backend_one_004f4c40>(backend_one_table_006f2d34);
}

AudioBackend* __cdecl create_audio_backend_004f37b0() {
    return create_backend<BackendTwo, open_backend_two_004f3ab0, allocate_backend_two_004f3880,
        close_backend_two_004f3c60>(backend_two_table_006f2c70);
}

AudioBackend* __cdecl create_audio_backend_004f3f10() {
    return create_backend<BackendThree, open_backend_three_004f4210, allocate_backend_three_004f3fe0,
        close_backend_three_004f4400>(backend_three_table_006f2cd4);
}

// Stock server.exe 004EF9D0..004EF9DB.
AudioChannelNode** __fastcall registered_audio_list_begin_004ef9d0(
    AudioChannelList* storage, void*, AudioChannelNode** output) {
    *static_cast<AudioChannelNode* volatile*>(output) =
        static_cast<AudioChannelNode*>(static_cast<volatile AudioChannelList*>(storage)->previous);
    return output;
}

// Stock server.exe 004EF8B0..004EF923.
AudioChannelNode** __fastcall erase_registered_audio_node_004ef8b0(
    AudioChannelList* storage, void*, AudioChannelNode** output, AudioChannelNode* node) {
    auto* previous = node;
    if (node != reinterpret_cast<AudioChannelNode*>(storage)) {
        auto& list = *static_cast<volatile AudioChannelList*>(storage);
        if (const auto count = list.count) {
            auto& fields = *static_cast<volatile AudioChannelNode*>(node);
            previous = unlink_audio_node(fields);
            fields.previous = nullptr;
            fields.next = nullptr;
            if (auto* payload = fields.payload) release_counted_audio_object(payload);

            auto& pool = *static_cast<volatile AudioRegistrationNodePool*>(list.pool);
            list.count = count - 1;
            auto* free = pool.head;
            pool.head = node;
            fields.next = free;
        }
    }
    *static_cast<AudioChannelNode* volatile*>(output) = previous;
    return output;
}

// Stock server.exe 004EFA40..004EFA4B.
AudioRootNode** __fastcall registered_audio_root_begin_004efa40(
    AudioRootList* storage, void*, AudioRootNode** output) {
    *static_cast<AudioRootNode* volatile*>(output) = static_cast<volatile AudioRootList*>(storage)->previous;
    return output;
}

// Stock server.exe 004EF930..004EF9A1.
AudioRootNode** __fastcall erase_registered_audio_root_004ef930(
    AudioRootList* storage, void*, AudioRootNode** output, AudioRootNode* node) {
    auto* previous = node;
    if (node != reinterpret_cast<AudioRootNode*>(storage)) {
        auto& list = *static_cast<volatile AudioRootList*>(storage);
        if (const auto count = list.count) {
            auto& fields = *static_cast<volatile AudioRootNode*>(node);
            previous = unlink_audio_node(fields);
            fields.previous = nullptr;
            fields.next = nullptr;
            if (auto* root = fields.root) release_counted_audio_object(root);

            auto& pool = *static_cast<volatile AudioRootNodePool*>(list.pool);
            list.count = count - 1;
            auto* free = pool.head;
            pool.head = node;
            fields.next = free;
        }
    }
    *static_cast<AudioRootNode* volatile*>(output) = previous;
    return output;
}

// Stock server.exe 004EFB10..004EFB42.
void** __fastcall assign_audio_voice_reference_004efb10(void** slot, void*, void* const* input) {
    auto* next = *static_cast<void* const volatile*>(input);
    auto& reference = *static_cast<void* volatile*>(slot);
    auto* previous = reference;
    if (previous != next) {
        if (previous) release_counted_audio_object(previous);
        reference = next;
        if (next) {
            auto& count = audio_reference_count(next);
            count = count + 1;
        }
    }
    return slot;
}

// Stock server.exe 00483BB0..00483BB9.
void __fastcall retain_audio_voice_reference_00483bb0(void** slot) {
    if (auto* object = *static_cast<void* const volatile*>(slot)) {
        auto& count = audio_reference_count(object);
        count = count + 1;
    }
}

// Server 004EFAF0..004EFB02 matches Main 004EFFE0.
void** __fastcall initialize_audio_voice_reference_004efaf0(void** slot, void*, void* value) {
    *static_cast<void* volatile*>(slot) = value;
    if (value) ++audio_reference_count(value);
    return slot;
}

// Stock server.exe 004EFB50..004EFB65; does not clear the reference slot.
void __fastcall release_audio_channel_reference_004efb50(void** slot) {
    if (auto* object = *static_cast<void* const volatile*>(slot)) release_counted_audio_object(object);
}

// Stock server.exe 004C0D90..004C0D9F; caller supplies a non-null object.
void __fastcall release_audio_reference_004c0d90(void* object) {
    release_counted_audio_object(object);
}

// Stock server.exe 004EFC30..004EFC39.
void __fastcall retain_audio_root_reference_004efc30(AudioRoot** slot) {
    if (auto* root = *static_cast<AudioRoot* const volatile*>(slot)) {
        auto& count = static_cast<volatile AudioRoot*>(root)->references;
        count = count + 1;
    }
}

// Server 004EFB90..004EFBA6.
void __fastcall release_audio_root_reference_004efb90(AudioRoot** slot) {
    if (auto* root = *static_cast<AudioRoot* const volatile*>(slot)) release_counted_audio_object(root);
}

// Stock server.exe 004EF770..004EF79D.
std::int32_t __cdecl reset_audio_channel_capacity_004ef770(std::int32_t value) {
    auto& count = static_cast<volatile std::int32_t&>(audio_channel_count_00a6b268);
    auto& capacity = static_cast<volatile std::int32_t&>(audio_voice_capacity_00a6b2c4);
    if (value < 0) {
        count = 0;
        capacity = 0;
        return 0;
    }
    if (value > 64) value = 64;
    capacity = value;
    count = 0;
    return value;
}

// Server 004ECD70 creates the links and registers the native RET at 004ECDE0.
static void __cdecl finish_voice_pool_004ecde0() {}

std::int32_t __cdecl start_voice_pool_004ecd70() {
    menus::initialize_wave_pool_links<sizeof(menus::WaveVoice)>(wave_voice_storage_00a564a8);
    return register_exit_006c4a50(finish_voice_pool_004ecde0);
}

// Server CRT entry 004ECDF0 jumps to this publisher.
void __cdecl bind_voice_pool_004ece00() {
    static_cast<menus::WaveVoicePool* volatile&>(wave_voice_pool_00a564a0) =
        &wave_voice_storage_00a564a8.pool;
}

// Server CRT entries 004F0610 and 004F0690.
static void __cdecl finish_compressed_pool_004f0680() {}

std::int32_t __cdecl start_compressed_pool_004f0610() {
    menus::initialize_wave_pool_links<sizeof(menus::CompressedWaveState)>(compressed_wave_storage_00ac5b68);
    return register_exit_006c4a50(finish_compressed_pool_004f0680);
}

void __cdecl bind_compressed_pool_004f0690() {
    static_cast<menus::CompressedWavePool* volatile&>(compressed_wave_pool_00acb91c) =
        &compressed_wave_storage_00ac5b68.pool;
}

// Server 004F08B0 returns the state without touching the decoder.
void __cdecl free_compressed_state_004f08b0(menus::CompressedWaveState* state, std::uint32_t) {
    menus::return_wave_pool_item(
        *static_cast<menus::CompressedWavePool* volatile&>(compressed_wave_pool_00acb91c), state);
}

// Server 004EDD50 releases the current root without clearing the global.
static void __cdecl dispose_current_audio_root_004edd50() {
    if (auto* root = static_cast<AudioRoot* volatile&>(audio_root_current_00a6b058))
        release_counted_audio_object(root);
}

std::int32_t __cdecl start_current_audio_root_004edd20() {
    static_cast<AudioRoot* volatile&>(audio_root_current_00a6b058) = nullptr;
    return register_exit_006c4a50(dispose_current_audio_root_004edd50);
}

static void __cdecl dispose_audio_registration_ring_004ee250() {
    menus::dispose_audio_reference_ring(audio_registration_ring_00a6b060);
}

std::int32_t __cdecl start_audio_registration_ring_004ee1e0() {
    menus::initialize_audio_reference_ring(audio_registration_ring_00a6b060,
        audio_registration_head_00a6b260, audio_registration_tail_00a6b264);
    return register_exit_006c4a50(dispose_audio_registration_ring_004ee250);
}

bool __cdecl in_foreground_005f8360();

// Server 004EE630 queues group 0 and 3 on the foreground thread.
void __cdecl register_replay_voice_004ee630(void* const* input, std::uint32_t group) {
    if (!static_cast<volatile std::uint8_t&>(audio_started_00a6b2b0)) return;
    if (group == 0 || group == 3) {
        if (in_foreground_005f8360()) {
            auto& cursorSlot = static_cast<AudioReferenceRingNode* volatile&>(audio_registration_head_00a6b260);
            const auto tail = static_cast<AudioReferenceRingNode* volatile&>(audio_registration_tail_00a6b264);
            auto* cursor = static_cast<volatile AudioReferenceRingNode*>(cursorSlot);
            if (cursor->next == tail) return;
            auto* const entry = cursor;
            auto* const old = entry->payload;
            auto* const incoming = *static_cast<void* const volatile*>(input);
            if (old != incoming) {
                if (old && --audio_reference_count(old) == 0) {
                    destroy_audio_object(old);
                    cursor = cursorSlot;
                }
                entry->payload = incoming;
                if (incoming) ++audio_reference_count(incoming);
            }
            cursorSlot = cursor->next;
            return;
        }
        if (group == 3) group = 0;
    }

    const auto base = reinterpret_cast<std::uintptr_t>(audio_registration_lists_00a6b028);
    auto& list = *reinterpret_cast<volatile AudioChannelList*>(base + (group << 4));
    auto& pool = *static_cast<volatile AudioRegistrationNodePool*>(list.pool);
    auto* const previous = static_cast<volatile AudioChannelNode*>(list.previous);
    auto* const node = static_cast<volatile AudioChannelNode*>(pool.head);
    if (!node) return;
    pool.head = node->next;
    node->next = nullptr;
    node->previous = nullptr;
    auto* const incoming = *static_cast<void* const volatile*>(input);
    node->payload = incoming;
    if (incoming) ++audio_reference_count(incoming);

    auto* const next = static_cast<volatile AudioChannelNode*>(previous->next);
    auto* const link = const_cast<AudioChannelNode*>(node);
    node->previous = const_cast<AudioChannelNode*>(previous);
    node->next = const_cast<AudioChannelNode*>(next);
    previous->next = link;
    next->previous = link;
    ++list.count;
}

static void __cdecl dispose_audio_completed_ring_004ee2f0() {
    menus::dispose_audio_reference_ring(audio_completed_ring_00a6adf0);
}

std::int32_t __cdecl start_audio_completed_ring_004ee280() {
    menus::initialize_audio_reference_ring(audio_completed_ring_00a6adf0,
        audio_completed_head_00a6aff0, audio_completed_tail_00a6aff4);
    return register_exit_006c4a50(dispose_audio_completed_ring_004ee2f0);
}

// The four pool exit callbacks are single RET entries in Server.
static void __cdecl finish_audio_channel_nodes_004efbb0() {}
static void __cdecl finish_audio_root_nodes_004efbc0() {}
static void __cdecl finish_audio_registration_nodes_004efbd0() {}
static void __cdecl finish_audio_pending_nodes_004efbe0() {}

static void __cdecl dispose_audio_registration_lists_004ede30() {
    menus::dispose_audio_lists<AudioRegistrationNodePool, &AudioChannelNode::payload, release_audio_reference_004c0d90>(
        audio_registration_lists_00a6b028);
}

std::int32_t __cdecl start_audio_registration_lists_004edd70() {
    menus::initialize_audio_lists<register_exit_006c4a50, finish_audio_registration_nodes_004efbd0>(
        audio_registration_lists_00a6b028, audio_registration_node_pool_00fa4da0, audio_registration_nodes_once_00fa4d90);
    return register_exit_006c4a50(dispose_audio_registration_lists_004ede30);
}

static void __cdecl dispose_audio_root_lists_004edf70() {
    menus::dispose_audio_lists<AudioRootNodePool, &AudioRootNode::root, release_audio_reference_004c0d90>(
        audio_root_lists_00a6aff8);
}

std::int32_t __cdecl start_audio_root_lists_004edeb0() {
    menus::initialize_audio_lists<register_exit_006c4a50, finish_audio_root_nodes_004efbc0>(
        audio_root_lists_00a6aff8, audio_root_node_pool_00fa4d20, audio_root_nodes_once_00fa4d0c);
    return register_exit_006c4a50(dispose_audio_root_lists_004edf70);
}

static void __cdecl dispose_audio_channel_lists_004ee110() {
    menus::dispose_audio_channel_lists<release_audio_channel_reference_004efb50>(audio_channels_00a678f0);
}

std::int32_t __cdecl start_audio_channel_lists_004edff0() {
    menus::initialize_audio_channel_lists<register_exit_006c4a50, finish_audio_channel_nodes_004efbb0,
        finish_audio_pending_nodes_004efbe0>(audio_channels_00a678f0, audio_channel_node_pool_00fa19c0,
        audio_channel_nodes_once_00fa19b9, audio_channel_queue_pool_00fa1ce0, audio_channel_queue_once_00fa1cd0);
    return register_exit_006c4a50(dispose_audio_channel_lists_004ee110);
}

// The pool reserves its last link as the empty marker.
void __cdecl initialize_audio_root_pool_004f2de0() {
    auto& storage = audio_root_storage_00acb928;
    auto& entries = storage.entries;
    storage.begin = reinterpret_cast<std::uint8_t*>(entries);
    storage.bytes = sizeof entries;
    storage.stride = sizeof entries[0];
    for (unsigned i = 0; i < 7; ++i) {
        entries[i].table = reinterpret_cast<void**>(&entries[i + 1]);
    }
    entries[7].table = nullptr;
    storage.pool.first = &entries[0];
    storage.pool.last = &entries[7];
}

// 004F2E40 is the native empty exit callback.
void __cdecl finalize_audio_root_pool_004f2e40() {}

std::int32_t __cdecl register_audio_root_pool_exit_004f2e30() {
    return register_exit_006c4a50(finalize_audio_root_pool_004f2e40);
}

std::int32_t __cdecl start_audio_root_pool_004f2dd0() {
    initialize_audio_root_pool_004f2de0();
    return register_audio_root_pool_exit_004f2e30();
}

void __cdecl bind_audio_root_pool_004f2e60() {
    audio_root_pool_00acb920 = &audio_root_storage_00acb928.pool;
}

void __cdecl start_audio_root_pool_binding_004f2e50() {
    bind_audio_root_pool_004f2e60();
}

// Server 004F2EC0 and 004F2EE0.
AudioRoot* __cdecl allocate_audio_root_004f2ec0(std::uint32_t) {
    auto& pool = *audio_root_pool_00acb920;
    auto* root = static_cast<AudioRoot*>(pool.first);
    if (root == pool.last) return nullptr;
    pool.first = root->table;
    return root;
}

void __cdecl free_audio_root_004f2ee0(AudioRoot* root, std::uint32_t) {
    auto& pool = *audio_root_pool_00acb920;
    auto* last = static_cast<AudioRoot*>(pool.last);
    pool.last = root;
    last->table = reinterpret_cast<void**>(root);
}

extern void* const audio_reference_base_table_006f2a34[1];
extern void* const audio_root_table_006f2c40[1];

// Server 004F05F0 is the sole slot of the base table.
void* __fastcall destroy_audio_reference_base_004f05f0(void* object, void*, std::uint8_t flags) {
    *static_cast<void* const**>(object) = audio_reference_base_table_006f2a34;
    if (flags & 1) ::_memFree(object);
    return object;
}

void __fastcall dispose_audio_root_004f2eb0(AudioRoot* root) {
    root->table = const_cast<void**>(audio_reference_base_table_006f2a34);
}

AudioRoot* __fastcall destroy_audio_root_004f3320(AudioRoot* root, void*, std::uint8_t flags) {
    dispose_audio_root_004f2eb0(root);
    if (flags & 1) free_audio_root_004f2ee0(root, sizeof *root);
    return root;
}

void* const audio_reference_base_table_006f2a34[1] = {
    reinterpret_cast<void*>(destroy_audio_reference_base_004f05f0)
};
void* const audio_root_table_006f2c40[1] = {
    reinterpret_cast<void*>(destroy_audio_root_004f3320)
};

void __fastcall set_audio_root_gain_004f2f00(AudioRoot* root, void*, float gain) {
    root->gain = gain < 0.0f ? 0.0f : gain > 1.0f ? 1.0f : gain;
}

void __fastcall set_audio_root_offset_004f2f50(AudioRoot* root, void*, float offset) {
    root->offset = offset < 0.0f ? 0.0f : offset;
}

// Server 004F2E70 keeps the listener and group before applying the scalar limits.
AudioRoot* __fastcall initialize_audio_root_004f2e70(AudioRoot* root, void*,
    const float* listener, std::uint32_t group, float gain, float offset) {
    root->group = group;
    root->references = 0;
    root->listener = listener;
    root->table = const_cast<void**>(audio_root_table_006f2c40);
    set_audio_root_gain_004f2f00(root, nullptr, gain);
    set_audio_root_offset_004f2f50(root, nullptr, offset);
    return root;
}

// 004EFAB0: pop the first registration node from its fixed pool.
AudioRootNode* __fastcall allocate_audio_root_node_004efab0(
    AudioRootNode** home, void*, std::uint32_t, std::uint32_t, const char*) {
    auto& head = *static_cast<AudioRootNode* volatile*>(home);
    auto* const node = head;
    if (node) head = static_cast<volatile AudioRootNode*>(node)->next;
    return node;
}

// 004EFB70: construct a holder from another holder and retain its object.
AudioRoot** __fastcall initialize_audio_root_reference_004efb70(
    AudioRoot** output, void*, AudioRoot* const* input) {
    auto* const root = *static_cast<AudioRoot* const volatile*>(input);
    *static_cast<AudioRoot* volatile*>(output) = root;
    if (root) ++audio_reference_count(root);
    return output;
}

void __cdecl register_audio_root_004ee5d0(AudioRoot* const* input, std::uint32_t index) {
    static constexpr char node_label[] = "List node.";
    const std::uint32_t offset = index << 4;
    auto* const list = reinterpret_cast<volatile AudioRootList*>(
        reinterpret_cast<std::uint8_t*>(audio_root_lists_00a6aff8) + offset);
    auto* const pool = list->pool;
    auto* const tail = static_cast<volatile AudioRootNode*>(list->previous);
    auto* const node = allocate_audio_root_node_004efab0(&pool->head, nullptr, 12, 1, node_label);
    if (!node) return;

    auto* const fields = static_cast<volatile AudioRootNode*>(node);
    fields->next = nullptr;
    fields->previous = nullptr;
    initialize_audio_root_reference_004efb70(&node->root, nullptr, input);
    auto* const next = tail->next;
    fields->previous = const_cast<AudioRootNode*>(tail);
    fields->next = next;
    tail->next = node;
    static_cast<volatile AudioRootNode*>(next)->previous = node;
    ++list->count;
}

std::uint32_t __fastcall clear_replay_audio_holder_006c4490(void** holder) {
    *static_cast<void* volatile*>(holder) = nullptr;
    return nr::platform::ptr_to_u32(holder);
}

AudioRoot** __fastcall create_audio_root_reference_006c44a0(AudioRoot** output, void*,
    const float* listener, std::uint32_t list, std::uint32_t group, float gain, float offset) {
    auto& holder = *static_cast<AudioRoot* volatile*>(output);
    holder = nullptr;
    auto* root = allocate_audio_root_004f2ec0(sizeof(AudioRoot));
    if (!root) return output;
    root = initialize_audio_root_004f2e70(root, nullptr, listener, group, gain, offset);
    if (!root) return output;

    auto& count = audio_reference_count(root);
    const auto initial = count;
    holder = root;
    count = initial + 1;
    count = initial + 2;
    const auto remaining = initial + 1;
    count = remaining;
    if (!remaining) destroy_audio_object(root);
    register_audio_root_004ee5d0(output, list);
    return output;
}

void __fastcall release_replay_audio_holder_006c4510(void** holder) {
    if (auto* root = *static_cast<void* volatile*>(holder)) release_counted_audio_object(root);
}

void __fastcall set_replay_audio_holder_gain_006c4530(AudioRoot** holder, void*, float gain) {
    if (auto* root = *static_cast<AudioRoot* volatile*>(holder))
        set_audio_root_gain_004f2f00(root, nullptr, gain);
}

void __fastcall set_replay_audio_holder_offset_006c4570(AudioRoot** holder, void*, float offset) {
    if (auto* root = *static_cast<AudioRoot* volatile*>(holder))
        set_audio_root_offset_004f2f50(root, nullptr, offset);
}

// Stock server.exe 004EE320..004EE41C.
std::uint8_t __cdecl begin_audio_device_004ee320(std::int32_t mode) {
    if (!audio_root_current_00a6b058) {
        auto* root = allocate_audio_root_004f2ec0(sizeof(AudioRoot));
        if (root) {
            root = initialize_audio_root_004f2e70(root, nullptr, nullptr, 0, 1.0f, 0.0f);
            if (root) ++root->references;
        }
        auto* old = audio_root_current_00a6b058;
        if (old != root) {
            release_root(old);
            audio_root_current_00a6b058 = root;
            if (root) ++root->references;
        }
        release_root(root);
    }

    std::uint8_t started = 0;
    if (!audio_backend_00a6b2b4) {
        switch (mode) {
        case 1: audio_backend_00a6b2b4 = create_audio_backend_004f4790(); break;
        case 2: audio_backend_00a6b2b4 = create_audio_backend_004f37b0(); break;
        case 3: audio_backend_00a6b2b4 = create_audio_backend_004f3f10(); break;
        default: audio_backend_00a6b2b4 = nullptr; break;
        }
        if (audio_backend_00a6b2b4 || mode == 0) {
            audio_mode_00a6b2bc = mode;
            audio_requested_mode_00a6b2c0 = mode;
            started = 1;
        } else {
            audio_mode_00a6b2bc = 0;
            audio_requested_mode_00a6b2c0 = 0;
        }
    }
    audio_channel_count_00a6b268 = 0;
    audio_started_00a6b2b0 = started;
    return started;
}

// Stock server.exe 004EE420..004EE425 returns the byte unchanged.
std::uint8_t __cdecl audio_device_started_004ee420() {
    return audio_started_00a6b2b0;
}

// Server 004EE730..004EE869.
void __cdecl prune_registered_audio_voices_004ee730() {
    menus::prune_audio_registration_lists(audio_registration_lists_00a6b028,
        audio_completed_head_00a6aff0, audio_completed_tail_00a6aff4,
        audio_voice_time_active_004f0320, release_counted_audio_object);
}

// Stock server.exe 004EE430..004EE5C2.
void __cdecl end_audio_device_004ee430() {
    for (std::size_t index = 0; index < 3; ++index) {
        auto* list = &audio_registration_lists_00a6b028[index];
        AudioChannelNode* node;
        registered_audio_list_begin_004ef9d0(list, nullptr, &node);
        while (node != reinterpret_cast<AudioChannelNode*>(list)) {
            AudioChannelNode* next;
            node = *erase_registered_audio_node_004ef8b0(list, nullptr, &next, node);
        }

        auto* roots = &audio_root_lists_00a6aff8[index];
        AudioRootNode* root;
        registered_audio_root_begin_004efa40(roots, nullptr, &root);
        while (root != reinterpret_cast<AudioRootNode*>(roots)) {
            AudioRootNode* next;
            root = *erase_registered_audio_root_004ef930(roots, nullptr, &next, root);
        }
    }

    void* retained = nullptr;
    auto& head = static_cast<AudioReferenceRingNode* volatile&>(audio_registration_head_00a6b260);
    auto& tail = static_cast<AudioReferenceRingNode* volatile&>(audio_registration_tail_00a6b264);
    auto* cursor = tail;
    while (cursor != head) {
        assign_audio_voice_reference_004efb10(&retained, nullptr, &cursor->payload);
        void* empty = nullptr;
        retain_audio_voice_reference_00483bb0(&empty);
        assign_audio_voice_reference_004efb10(&tail->payload, nullptr, &empty);
        release_audio_channel_reference_004efb50(&empty);
        cursor = static_cast<volatile AudioReferenceRingNode*>(tail)->next;
        tail = cursor;
    }

    clear_active_channels();
    reset_audio_channel_capacity_004ef770(0);
    auto& backend = static_cast<AudioBackend* volatile&>(audio_backend_00a6b2b4);
    if (auto* device = backend) {
        using Dispose = void (__fastcall*)(AudioBackend*);
        reinterpret_cast<Dispose>((*reinterpret_cast<void***>(device))[0])(device);
    }
    auto& current = static_cast<AudioRoot* volatile&>(audio_root_current_00a6b058);
    auto* root = current;
    backend = nullptr;
    if (root) {
        release_audio_reference_004c0d90(root);
        current = nullptr;
        retain_audio_root_reference_004efc30(&audio_root_current_00a6b058);
    }
    static_cast<volatile std::uint8_t&>(audio_started_00a6b2b0) = 0;
    release_audio_channel_reference_004efb50(&retained);
}

}
