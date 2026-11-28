#include "bink_state.h"

#include <windows.h>
#include <mmsystem.h>

#include <cstddef>
#include <cstring>
#include <intrin.h>
#include <new>
#include <type_traits>

namespace bink {
namespace {

using Word = std::uint32_t;
using Byte = std::uint8_t;
using Index = std::int32_t;
using SoundReady = Word (__stdcall*)(void*);
using SoundLock = Word (__stdcall*)(void*, Byte**, Word*);
using SoundUnlock = Word (__stdcall*)(void*, Word);
using SoundSetting = void (__stdcall*)(void*, Word);
using SoundToggle = Word (__stdcall*)(void*, Word);
using SoundClose = void (__stdcall*)(void*);

constexpr Index header_count = 16;
constexpr Index no_buffer = -1;
constexpr Word center_pan = 0x7fff;
constexpr Word full_scale = 0x10000;

struct WaveOutStream {
    SoundReady ready;
    SoundLock lock;
    SoundUnlock unlock;
    SoundSetting set_volume;
    SoundSetting set_pan;
    SoundToggle set_paused;
    SoundToggle set_enabled;
    SoundClose close;
    Word service_buffer_threshold;
    Word underrun;
    Word enabled;
    Word start_lead_ms;
    Word clock_scale;
    Word sample_rate;
    Word sample_bits;
    Word channels;
    Word volume;
    Word pan;
    Word started;
    Word paused;
    Index locked;
    Index last_written;
    Word buffered_bytes;
    Word start_threshold;
    Word packet_bytes;
    HWAVEOUT handle;
    WAVEHDR** headers;
    Byte* allocation;
    Byte reserved[0x50];
};

struct WaveOutBuffers {
    WAVEHDR* table[header_count];
    WAVEHDR headers[header_count];
};

static_assert(sizeof(WaveOutStream) == 0xc0);
static_assert(offsetof(WaveOutStream, ready) == 0x00);
static_assert(offsetof(WaveOutStream, lock) == 0x04);
static_assert(offsetof(WaveOutStream, unlock) == 0x08);
static_assert(offsetof(WaveOutStream, set_volume) == 0x0c);
static_assert(offsetof(WaveOutStream, set_pan) == 0x10);
static_assert(offsetof(WaveOutStream, set_paused) == 0x14);
static_assert(offsetof(WaveOutStream, set_enabled) == 0x18);
static_assert(offsetof(WaveOutStream, close) == 0x1c);
static_assert(offsetof(WaveOutStream, service_buffer_threshold) == 0x20);
static_assert(offsetof(WaveOutStream, clock_scale) == 0x30);
static_assert(offsetof(WaveOutStream, handle) == 0x64);
static_assert(offsetof(WaveOutStream, allocation) == 0x6c);
static_assert(sizeof(WAVEFORMATEX) == 0x12 && sizeof(WAVEHDR) == 0x20);
static_assert(offsetof(WaveOutBuffers, headers) == 0x40 && sizeof(WaveOutBuffers) == 0x240);

HWND sound_window_30041b98;

WaveOutStream& stream_at(void* receiver) {
    return *static_cast<WaveOutStream*>(receiver);
}

Word round_to_32(Word bytes) {
    return (bytes + 31u) & ~31u;
}

Word multiply_divide(Word value, Word factor, Word divisor) {
    Word remainder;
    return _udiv64(__emulu(value, factor), divisor, &remainder);
}

// 30007090. One allocation: PCM packets, then a pointer table and the WAVEHDRs.
bool open_device(WaveOutStream& sound) {
    const Word span = ((sound.sample_rate * sound.sample_bits * sound.channels) >> 3) * 1000u;
    sound.packet_bytes = round_to_32(span / 16000u);
    sound.start_threshold = round_to_32(span / 2000u);
    sound.started = 0;
    sound.buffered_bytes = 0;
    sound.last_written = sound.locked = no_buffer;

    const Word pcm_bytes = header_count * sound.packet_bytes;
    sound.allocation = static_cast<Byte*>(allocate_30001020(pcm_bytes + sizeof(WaveOutBuffers)));
    if (!sound.allocation) return false;

    auto* buffers = ::new (sound.allocation + pcm_bytes) WaveOutBuffers;
    sound.headers = buffers->table;
    for (Index i = 0; i < header_count; ++i) {
        auto& header = buffers->headers[i];
        sound.headers[i] = &header;
        header = {};
        header.lpData = reinterpret_cast<char*>(sound.allocation + i * sound.packet_bytes);
    }
    std::memset(sound.allocation, sound.sample_bits == 16 ? 0 : 0x80, pcm_bytes);

    WAVEFORMATEX format;
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = static_cast<Byte>(sound.channels);
    format.nSamplesPerSec = sound.sample_rate;
    format.wBitsPerSample = static_cast<WORD>(sound.sample_bits);
    const Word block_align = Word{format.nChannels} * (Word{format.wBitsPerSample} >> 3);
    format.nAvgBytesPerSec = block_align * sound.sample_rate;
    format.nBlockAlign = static_cast<WORD>(block_align);
    // WinMM ignores cbSize for PCM; the native opener leaves it unwritten.
    sound.handle = nullptr;
    if (waveOutOpen(&sound.handle, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        free_300010a0(sound.allocation);
        return false;
    }

    for (Index i = 0; i < header_count; ++i) {
        auto* header = sound.headers[i];
        header->dwBufferLength = sound.packet_bytes;
        waveOutPrepareHeader(sound.handle, header, sizeof(WAVEHDR));
        header->dwFlags |= WHDR_DONE;
    }
    return true;
}

bool header_done(const volatile WAVEHDR* header) {
    return (header->dwFlags & WHDR_DONE) != 0;
}

// 30007250. Gate on the next cyclic header, then choose the first DONE header.
Word __stdcall ready(void* receiver) {
    auto& sound = stream_at(receiver);
    if (sound.paused || !sound.enabled) return 0;

    if (sound.started) {
        Index i = 0;
        while (i < header_count && header_done(sound.headers[i])) ++i;
        if (i == header_count) {
            sound.underrun = 1;
            sound.started = 0;
            sound.buffered_bytes = 0;
            sound.last_written = sound.locked = no_buffer;
        }
    }

    const Index next = (sound.last_written + 1) % header_count;
    if (!header_done(sound.headers[next])) return 0;
    for (Index i = 0; i < header_count; ++i) {
        if (header_done(sound.headers[i])) {
            sound.locked = i;
            return 1;
        }
    }
    return 0;
}

// 300072e0.
Word __stdcall lock(void* receiver, Byte** data, Word* bytes) {
    const auto& sound = stream_at(receiver);
    if (sound.locked == no_buffer) return 0;
    *data = sound.allocation + sound.locked * sound.packet_bytes;
    *bytes = sound.packet_bytes;
    return 1;
}

// 30007390.
void write_packet(WaveOutStream& sound, Index index, Word bytes) {
    const volatile HWAVEOUT& handle = sound.handle;
    if (!handle) return;
    auto* header = sound.headers[index];
    header->dwBufferLength = bytes;
    header->dwFlags &= ~DWORD{WHDR_DONE};
    if (const auto output = handle) waveOutWrite(output, sound.headers[index], sizeof(WAVEHDR));
}

// 30007310. Prime the queue with full packets, then submit actual byte counts.
Word __stdcall unlock(void* receiver, Word bytes) {
    auto& sound = stream_at(receiver);
    if (sound.locked == no_buffer) return 0;
    sound.last_written = sound.locked;
    sound.locked = no_buffer;
    sound.buffered_bytes += bytes;
    if (sound.started) {
        write_packet(sound, sound.last_written, bytes);
    } else if (sound.buffered_bytes >= sound.start_threshold) {
        sound.started = 1;
        for (Index i = 0; i <= sound.last_written; ++i) write_packet(sound, i, sound.packet_bytes);
    }
    return 1;
}

// 30007420. WinMM packs left in the low word and right in the high word.
void apply_volume_pan(const WaveOutStream& sound) {
    Word left = sound.volume;
    Word right = sound.volume;
    if (static_cast<Index>(sound.pan) <= static_cast<Index>(center_pan)) {
        right = multiply_divide(sound.volume, sound.pan, center_pan);
    } else {
        left = multiply_divide(sound.volume, full_scale - sound.pan, full_scale - center_pan);
    }
    if (sound.handle) waveOutSetVolume(sound.handle, (right << 16) | left);
}

// 300073d0, 300074a0. The upper clamps are signed comparisons.
void __stdcall set_volume(void* receiver, Word volume) {
    auto& sound = stream_at(receiver);
    if (static_cast<Index>(volume) >= static_cast<Index>(full_scale)) volume = full_scale - 1;
    sound.volume = multiply_divide(volume + 1u, center_pan, full_scale);
    apply_volume_pan(sound);
}

void __stdcall set_pan(void* receiver, Word pan) {
    auto& sound = stream_at(receiver);
    if (static_cast<Index>(pan) > static_cast<Index>(full_scale)) pan = full_scale;
    sound.pan = pan;
    apply_volume_pan(sound);
}

// 30007530.
void close_device(WaveOutStream& sound) {
    if (sound.handle) {
        waveOutReset(sound.handle);
        for (Index i = 0; i < header_count; ++i) {
            auto* header = sound.headers[i];
            header->dwBufferLength = sound.packet_bytes;
            waveOutUnprepareHeader(sound.handle, header, sizeof(WAVEHDR));
            header->dwFlags |= WHDR_DONE;
        }
        waveOutClose(sound.handle);
        sound.handle = nullptr;
    }
    if (sound.allocation) {
        free_300010a0(sound.allocation);
        sound.allocation = nullptr;
    }
}

// 300074d0. Values other than 0 and 1 only query the current state.
Word __stdcall set_enabled(void* receiver, Word enabled) {
    auto& sound = stream_at(receiver);
    if (enabled == 1 && sound.enabled == 0) {
        if (open_device(sound)) sound.enabled = 1;
    } else if (enabled == 0 && sound.enabled == 1) {
        close_device(sound);
        sound.enabled = 0;
    }
    return sound.enabled;
}

// 300075b0 with the guarded WinMM calls from 300075f0/30007610.
Word __stdcall set_paused(void* receiver, Word paused) {
    auto& sound = stream_at(receiver);
    if (paused) {
        if (const auto handle = sound.handle) waveOutPause(handle);
        sound.paused = 1;
    } else {
        if (const auto handle = sound.handle) waveOutRestart(handle);
        sound.paused = 0;
    }
    return sound.paused;
}

// 30007630.
void __stdcall close(void* receiver) {
    close_device(stream_at(receiver));
}

// 30006fe0.
Word __stdcall open_stream(void* receiver, Word sample_rate, Word sample_bits, Word channels, Word, void*) {
    auto& sound = *::new (receiver) WaveOutStream{};
    sound.sample_rate = sample_rate;
    sound.sample_bits = sample_bits;
    sound.channels = channels;
    sound.volume = center_pan;
    sound.pan = center_pan;
    sound.enabled = 1;
    sound.ready = ready;
    sound.lock = lock;
    sound.unlock = unlock;
    sound.set_volume = set_volume;
    sound.set_pan = set_pan;
    sound.set_paused = set_paused;
    sound.set_enabled = set_enabled;
    sound.close = close;
    if (!open_device(sound)) return 0;
    sound.service_buffer_threshold = sample_bits == 16 ? sound.packet_bytes : sound.packet_bytes * 2u;
    sound.start_lead_ms = 0;
    return 1;
}

} // namespace

// 30006fd0, ordinal 38. The sound-system argument is unused.
OpenSoundStream __stdcall BinkOpenWaveOut(Word) {
    return open_stream;
}

static_assert(std::is_same_v<decltype(&BinkOpenWaveOut), OpenSoundSystem>);

// 30007640. Shared with DirectSound; WaveOut itself needs no window.
HWND __cdecl select_sound_window_30007640() {
    const DWORD process = GetCurrentProcessId();
    const auto module = GetModuleHandleA(nullptr);
    if (!sound_window_30041b98) {
        DWORD owner = 0;
        for (auto window = GetTopWindow(nullptr); window; window = GetWindow(window, GW_HWNDNEXT)) {
            GetWindowThreadProcessId(window, &owner);
            if (owner != process) continue;
            const auto instance = reinterpret_cast<HMODULE>(static_cast<ULONG_PTR>(
                GetWindowLongA(window, GWL_HINSTANCE)));
            if (instance == module && !(static_cast<DWORD>(GetWindowLongA(window, GWL_STYLE)) & WS_CHILD)) {
                sound_window_30041b98 = window;
            }
            if (!sound_window_30041b98) sound_window_30041b98 = window;
        }
        if (!sound_window_30041b98) sound_window_30041b98 = GetActiveWindow();
    }
    return sound_window_30041b98;
}

} // namespace bink
