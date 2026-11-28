#include "bink_state.h"

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>

#include <array>
#include <cstddef>
#include <cstring>
#include <intrin.h>
#include <new>
#include <type_traits>

namespace bink {

HWND __cdecl select_sound_window_30007640();

// Stock reads this gate in the factory. It is not the provider reference count.
std::uint32_t direct_sound_switch_gate_30041ba0;

namespace {

using Word = std::uint32_t;
using Byte = std::uint8_t;
using CreateSound = decltype(&DirectSoundCreate);

static_assert(sizeof(void*) == 4);
static_assert(sizeof(DSBUFFERDESC1) == 0x14);
static_assert(sizeof(DSCAPS) == 0x60);

IDirectSound* unset_provider() {
    return reinterpret_cast<IDirectSound*>(UINTPTR_MAX);
}

IDirectSound* provider_3003da40 = reinterpret_cast<IDirectSound*>(UINTPTR_MAX);
bool owns_provider_30041b9c;
HMODULE sound_module_30041ba4;
CreateSound create_sound_30041ba8;
bool configure_primary_30041bac;
IDirectSoundBuffer* primary_30041bb0;
bool emulated_driver_30041bb4;
Word provider_refs_30041bb8;

struct DirectSoundStream {
    Word (__stdcall* ready)(void*);
    Word (__stdcall* lock)(void*, Byte**, Word*);
    Word (__stdcall* unlock)(void*, Word);
    void (__stdcall* volume)(void*, Word);
    void (__stdcall* pan)(void*, Word);
    Word (__stdcall* pause)(void*, Word);
    Word (__stdcall* enable)(void*, Word);
    void (__stdcall* close)(void*);
    Word refill_bytes;
    Word underrun;
    Word enabled;
    Word latency_ms;
    Word unused_30;
    Word sample_rate;
    Word sample_bits;
    Word channels;
    IDirectSoundBuffer* secondary;
    DWORD buffer_bytes;
    LONG segment_count;
    DWORD segment_bytes;
    DWORD frequency;
    Word playback_bits;
    Word playback_channels;
    LONG volume_level;
    LONG pan_level;
    LONG primed_segments;
    Word started;
    LONG last_play_segment;
    LONG pending_segment;
    Word paused;
    DWORD first_bytes;
    void* first_region;
    DWORD second_bytes;
    void* second_region;
    Byte unused_88[0x38];
};

static_assert(sizeof(DirectSoundStream) == 0xc0);
static_assert(offsetof(DirectSoundStream, refill_bytes) == 0x20);
static_assert(offsetof(DirectSoundStream, secondary) == 0x40);
static_assert(offsetof(DirectSoundStream, first_bytes) == 0x78);
static_assert(offsetof(DirectSoundStream, second_region) == 0x84);

// 300077c0. The caller retains a borrowed provider for the full stream lifetime.
bool retain_provider() {
    if (++provider_refs_30041bb8 != 1) return true;
    if (owns_provider_30041b9c) {
        if (!create_sound_30041ba8) {
            provider_refs_30041bb8 = 0;
            return false;
        }
        if (FAILED(create_sound_30041ba8(nullptr, &provider_3003da40, nullptr))) {
            --provider_refs_30041bb8;
            return false;
        }
        const HWND window = select_sound_window_30007640();
        configure_primary_30041bac = SUCCEEDED(provider_3003da40->SetCooperativeLevel(window, DSSCL_PRIORITY));
    }
    DSCAPS caps{};
    emulated_driver_30041bb4 = false;
    caps.dwSize = sizeof(caps);
    if (provider_3003da40->GetCaps(&caps) == DS_OK) {
        emulated_driver_30041bb4 = (caps.dwFlags & DSCAPS_EMULDRIVER) != 0;
    }
    return true;
}

// 30007880. The DLL and primary buffer are not released here.
void release_provider() {
    if (--provider_refs_30041bb8 == 0 && owns_provider_30041b9c &&
        provider_3003da40 && provider_3003da40 != unset_provider()) {
        provider_3003da40->Release();
        provider_3003da40 = unset_provider();
    }
}

// Generate the ROM's rounded hundredths-of-a-decibel curve without a runtime logarithm.
constexpr std::int16_t attenuation_step(unsigned step) {
    if (!step) return DSBVOLUME_MIN;
    double ratio = static_cast<double>(step) / 127.0;
    int exponent = 0;
    while (ratio < 1.0) {
        ratio *= 2.0;
        --exponent;
    }
    // log(ratio) = 2 * atanh((ratio - 1) / (ratio + 1)); ratio is in [1, 2).
    const double x = (ratio - 1.0) / (ratio + 1.0);
    double log_ratio = 0;
    double term = x;
    for (unsigned power = 1; power < 29; power += 2) {
        log_ratio += term / power;
        term *= x * x;
    }
    constexpr double log_two = 0.69314718055994530942;
    constexpr double log_ten = 2.30258509299404568402;
    return static_cast<std::int16_t>((2 * log_ratio + exponent * log_two) * (2000 / log_ten) - 0.5);
}

constexpr auto attenuation = [] {
    std::array<std::int16_t, 128> curve{};
    for (unsigned i = 0; i < curve.size(); ++i) curve[i] = attenuation_step(i);
    return curve;
}();

// 30007af0. Pan samples every second volume step, reflected across the center.
void __stdcall apply_settings(DirectSoundStream& stream) {
    if (!stream.secondary) return;
    const LONG volume = stream.volume_level > 0x7fff ? 0x7fff : stream.volume_level;
    const LONG pan = stream.pan_level;
    const LONG pan_index = pan > 0x10000 ? 127 :
        static_cast<LONG>(static_cast<Word>(pan) * 127 + 0x8000) / 0x10000;
    LONG balance = 0;
    if (pan_index < 64) balance = attenuation.data()[pan_index * 2];
    if (pan_index > 64) balance = -attenuation.data()[(127 - pan_index) * 2];
    if (balance > -25 && balance < 25) balance = 0;
    stream.secondary->SetFrequency(stream.frequency);
    stream.secondary->SetPan(balance);
    const LONG volume_index = static_cast<LONG>(static_cast<Word>(volume) * 127) / 0x7fff;
    stream.secondary->SetVolume(attenuation.data()[volume_index]);
}

int silence(const DirectSoundStream& stream) {
    return stream.playback_bits == 16 ? 0 : 0x80;
}

// 30007bc0. The full-buffer clear accepts one contiguous region only.
void clear_buffer(DirectSoundStream& stream) {
    void* first;
    void* second;
    DWORD first_bytes;
    DWORD second_bytes;
    HRESULT status;
    while ((status = stream.secondary->Lock(0, stream.buffer_bytes, &first, &first_bytes,
                &second, &second_bytes, 0)) == DSERR_BUFFERLOST) {
        Sleep(10);
        stream.secondary->Restore();
    }
    if (status == DS_OK && first_bytes == stream.buffer_bytes) {
        std::memset(first, silence(stream), first_bytes);
        stream.secondary->Unlock(first, first_bytes, second, second_bytes);
    }
}

// 30007e50 and 30007ea0. Only the first region is written, but both go back to the driver.
void lock_segment(DirectSoundStream& stream, LONG segment) {
    while (stream.secondary->Lock(stream.segment_bytes * static_cast<DWORD>(segment), stream.segment_bytes,
               &stream.first_region, &stream.first_bytes, &stream.second_region, &stream.second_bytes,
               0) == DSERR_BUFFERLOST) {
        Sleep(10);
        stream.secondary->Restore();
    }
}

void unlock_segment(DirectSoundStream& stream) {
    stream.secondary->Unlock(stream.first_region, stream.first_bytes, stream.second_region, stream.second_bytes);
}

// 30007ec0 and 30008130.
void play(DirectSoundStream& stream) {
    while (stream.secondary->Play(0, 0, DSBPLAY_LOOPING) == DSERR_BUFFERLOST) {
        Sleep(10);
        stream.secondary->Restore();
    }
    stream.paused = 0;
}

void stop(DirectSoundStream& stream) {
    stream.secondary->Stop();
    stream.paused = 1;
}

// 30007f00. DirectSound also returns a write cursor, which stock ignores.
LONG play_segment(DirectSoundStream& stream) {
    DWORD position;
    DWORD write_position;
    if (FAILED(stream.secondary->GetCurrentPosition(&position, &write_position))) return -1;
    return static_cast<LONG>(position / stream.segment_bytes);
}

LONG next_segment(LONG segment) {
    const auto next = static_cast<LONG>(static_cast<Word>(segment) + 1);
    return next < 4 ? next : 0;
}

void pad_segment(DirectSoundStream& stream, LONG segment) {
    stream.underrun = 1;
    lock_segment(stream, segment);
    std::memset(stream.first_region, silence(stream), stream.first_bytes);
    unlock_segment(stream);
    stream.first_region = nullptr;
}

// 30007c70. Prime all four segments, then refill segments behind the play cursor.
Word __stdcall ready(void* receiver) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    if (stream.paused && !stream.enabled) return 0;
    if (!stream.started) {
        if (stream.pending_segment != -1) return 1;
        if (stream.primed_segments < stream.segment_count) {
            stream.pending_segment = stream.primed_segments++;
            return 1;
        }
        stream.started = 1;
        play(stream);
        stream.pending_segment = -1;
        stream.last_play_segment = play_segment(stream);
        return 0;
    }

    const LONG playing = play_segment(stream);
    if (stream.pending_segment != -1) {
        while (playing != stream.last_play_segment) {
            pad_segment(stream, stream.pending_segment);
            stream.pending_segment = next_segment(stream.pending_segment);
            stream.last_play_segment = next_segment(stream.last_play_segment);
        }
        return 1;
    }
    if (playing == stream.last_play_segment) return 0;
    Word skipped = static_cast<Word>(playing) - static_cast<Word>(stream.last_play_segment);
    skipped += stream.last_play_segment >= playing ? 3u : UINT32_MAX;
    while (skipped--) {
        pad_segment(stream, stream.last_play_segment);
        stream.last_play_segment = next_segment(stream.last_play_segment);
    }
    stream.pending_segment = playing ? playing - 1 : 3;
    stream.last_play_segment = playing;
    return 1;
}

// 30007f30 and 30007f80.
Word __stdcall lock(void* receiver, Byte** destination, Word* bytes) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    if (stream.pending_segment == -1 || stream.first_region) return 0;
    lock_segment(stream, stream.pending_segment);
    *destination = static_cast<Byte*>(stream.first_region);
    *bytes = stream.first_bytes;
    return 1;
}

Word __stdcall unlock(void* receiver, Word produced) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    if (stream.pending_segment == -1 || !stream.first_region) return 0;
    std::memset(static_cast<Byte*>(stream.first_region) + produced, silence(stream), stream.first_bytes - produced);
    unlock_segment(stream);
    stream.pending_segment = -1;
    stream.first_region = nullptr;
    return 1;
}

// 30008000 and 30008030.
void __stdcall set_volume(void* receiver, Word value) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    const auto volume = static_cast<LONG>(value);
    stream.volume_level = volume > 0x7fff ? 0x7fff : volume;
    apply_settings(stream);
}

void __stdcall set_pan(void* receiver, Word value) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    const auto pan = static_cast<LONG>(value);
    stream.pan_level = pan > 0x10000 ? 0x10000 : pan;
    apply_settings(stream);
}

// 30008060. Disabling does not set the pause flag.
Word __stdcall set_enabled(void* receiver, Word enabled) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    if (enabled) {
        if (!stream.enabled) {
            stream.last_play_segment = stream.pending_segment = -1;
            stream.primed_segments = 0;
            stream.started = 0;
            stream.enabled = 1;
        }
    } else if (stream.enabled) {
        stream.secondary->Stop();
        stream.secondary->SetCurrentPosition(0);
        clear_buffer(stream);
        stream.enabled = 0;
    }
    return stream.enabled;
}

// 300080e0 and 30008150.
Word __stdcall set_paused(void* receiver, Word paused) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    if (stream.started) {
        if (paused) stop(stream);
        else play(stream);
    }
    stream.paused = paused != 0;
    return stream.paused;
}

void __stdcall close(void* receiver) {
    auto& stream = *static_cast<DirectSoundStream*>(receiver);
    if (stream.secondary) {
        stop(stream);
        stream.secondary->Release();
        stream.secondary = nullptr;
        release_provider();
    }
}

// 300078b0. The last two arguments do not participate in this backend.
Word __stdcall open_stream(void* receiver, Word rate, Word bits, Word channels, Word, void*) {
    auto& stream = *::new (receiver) DirectSoundStream{};
    if (!retain_provider()) return 0;

    stream.sample_rate = stream.frequency = rate;
    stream.sample_bits = stream.playback_bits = bits;
    stream.channels = stream.playback_channels = channels;
    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = static_cast<BYTE>(channels);
    format.nSamplesPerSec = rate;
    format.wBitsPerSample = static_cast<WORD>(bits);
    const DWORD bytes_per_frame = (format.wBitsPerSample >> 3) * format.nChannels;
    format.nBlockAlign = static_cast<WORD>(bytes_per_frame);
    format.nAvgBytesPerSec = bytes_per_frame * format.nSamplesPerSec;

    if (configure_primary_30041bac) {
        DSBUFFERDESC desc{};
        desc.dwSize = sizeof(DSBUFFERDESC1);
        desc.dwFlags = DSBCAPS_PRIMARYBUFFER;
        if (provider_3003da40->CreateSoundBuffer(&desc, &primary_30041bb0, nullptr) == DS_OK) {
            primary_30041bb0->SetFormat(&format);
            primary_30041bb0->Play(0, 0, DSBPLAY_LOOPING);
        }
        configure_primary_30041bac = false;
    }

    const DWORD target = ((emulated_driver_30041bb4 ? 175u : 100u) * format.nAvgBytesPerSec) / 1000u;
    stream.segment_count = 4;
    stream.segment_bytes = 1;
    while (stream.segment_bytes < target) stream.segment_bytes <<= 1;
    stream.buffer_bytes = stream.segment_count * stream.segment_bytes;
    Word remainder;
    stream.latency_ms = _udiv64(__emulu(stream.segment_bytes * 3u, 1000u), format.nAvgBytesPerSec, &remainder);

    DSBUFFERDESC desc{};
    desc.dwSize = sizeof(DSBUFFERDESC1);
    desc.dwFlags = DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME |
        DSBCAPS_GLOBALFOCUS | DSBCAPS_GETCURRENTPOSITION2;
    desc.dwBufferBytes = stream.buffer_bytes;
    desc.lpwfxFormat = &format;
    // Stock keeps the acquired provider reference when secondary creation fails.
    if (FAILED(provider_3003da40->CreateSoundBuffer(&desc, &stream.secondary, nullptr))) return 0;

    stream.refill_bytes = bits == 8 ? stream.segment_bytes * 2 : stream.segment_bytes;
    stream.volume_level = stream.pan_level = 0x7fff;
    apply_settings(stream);
    clear_buffer(stream);
    stream.last_play_segment = stream.pending_segment = -1;
    stream.enabled = 1;
    stream.ready = ready;
    stream.lock = lock;
    stream.unlock = unlock;
    stream.volume = set_volume;
    stream.pan = set_pan;
    stream.pause = set_paused;
    stream.enable = set_enabled;
    stream.close = close;
    return 1;
}

static_assert(std::is_same_v<decltype(&open_stream), OpenSoundStream>);

} // namespace

// 300076f0, ordinal 35.
OpenSoundStream __stdcall BinkOpenDirectSound(std::uint32_t parameter) {
    auto* requested = reinterpret_cast<IDirectSound*>(static_cast<std::uintptr_t>(parameter));
    if (provider_3003da40 != requested) {
        if (provider_3003da40 != unset_provider() && direct_sound_switch_gate_30041ba0) return nullptr;
        provider_3003da40 = requested;
    }
    owns_provider_30041b9c = provider_3003da40 == nullptr;
    if (owns_provider_30041b9c) {
        if (!create_sound_30041ba8) {
            if (!sound_module_30041ba4) {
                const UINT previous_mode = SetErrorMode(SEM_NOOPENFILEERRORBOX);
                sound_module_30041ba4 = LoadLibraryA("DSOUND.DLL");
                SetErrorMode(previous_mode);
            }
            if (reinterpret_cast<std::uintptr_t>(sound_module_30041ba4) >= 32) {
#pragma warning(suppress : 4191) // GetProcAddress has this documented ABI.
                create_sound_30041ba8 = reinterpret_cast<CreateSound>(GetProcAddress(sound_module_30041ba4, "DirectSoundCreate"));
            }
            if (!create_sound_30041ba8) return nullptr;
        }
    } else {
        sound_module_30041ba4 = nullptr;
    }
    if (!retain_provider()) return nullptr;
    release_provider();
    return open_stream;
}

static_assert(std::is_same_v<decltype(&BinkOpenDirectSound), OpenSoundSystem>);

} // namespace bink
