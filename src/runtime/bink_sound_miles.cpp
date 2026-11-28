#include "bink_state.h"
#include "bink_movie_timing.h"

#include <windows.h>
#include <intrin.h>

#include <cstddef>
#include <new>

namespace bink {
namespace {

using Word = std::uint32_t;
using Byte = std::uint8_t;
struct MilesDigitalDriver;
struct MilesSample;
using Driver = MilesDigitalDriver*;
using Sample = MilesSample*;
using EndOfBuffer = void (__stdcall*)(Sample);

struct MilesApi {
    Word (__stdcall* minimum_buffer_size)(Driver, Word, Word);
    Sample (__stdcall* allocate_sample)(Driver);
    void (__stdcall* init_sample)(Sample);
    void (__stdcall* stop_sample)(Sample);
    void (__stdcall* resume_sample)(Sample);
    void (__stdcall* set_sample_type)(Sample, Word, Word);
    void (__stdcall* set_playback_rate)(Sample, Word);
    void (__stdcall* set_user_data)(Sample, Word, void*);
    void (__stdcall* set_volume)(Sample, Word);
    void (__stdcall* set_pan)(Sample, Word);
    Word (__stdcall* buffer_ready)(Sample);
    void (__stdcall* load_buffer)(Sample, Word, const void*, Word);
    void (__stdcall* release_sample)(Sample);
    Word (__stdcall* buffer_info)(Sample, Word*, Word*, Word*, Word*);
    Byte* (__stdcall* alloc_locked)(Word);
    void (__stdcall* free_locked)(void*);
    void* (__stdcall* user_data)(Sample, Word);
    EndOfBuffer (__stdcall* register_end_of_buffer)(Sample, EndOfBuffer);
    Word (__stdcall* digital_latency)(Driver);
};

constexpr Word no_slot = UINT32_MAX;
constexpr Word unset_driver = UINT32_MAX;
MilesApi miles;
HMODULE miles_module;
Word driver_handle = unset_driver; // 3003DB44: caller-owned Miles digital driver.
Word driver_change_guard; // 30041C18: zero-initialized; no native writer in this image.

struct MilesStream {
    Word (__stdcall* ready)(void*);
    Word (__stdcall* lock)(void*, Byte**, Word*);
    Word (__stdcall* unlock)(void*, Word);
    void (__stdcall* set_volume)(void*, Word);
    void (__stdcall* set_pan)(void*, Word);
    Word (__stdcall* pause)(void*, Word);
    Word (__stdcall* set_enabled)(void*, Word);
    void (__stdcall* close)(void*);
    Word queue_minimum;
    Word underrun;
    Word enabled;
    Word latency;
    Word clock_scale;
    Word sample_rate;
    Word bits;
    Word channels;
    Byte* buffers[2];
    Sample sample;
    Word pending_slot;
    Word buffer_bytes;
    void* movie;
    Word awaiting_submission;
    Word volume;
    Word pan;
    Byte reserved[0x5c];
};
static_assert(sizeof(MilesStream) == 0xc0);
static_assert(offsetof(MilesStream, close) == 0x1c);
static_assert(offsetof(MilesStream, queue_minimum) == 0x20);
static_assert(offsetof(MilesStream, underrun) == 0x24);
static_assert(offsetof(MilesStream, latency) == 0x2c);
static_assert(offsetof(MilesStream, clock_scale) == 0x30);
static_assert(offsetof(MilesStream, buffers) == 0x40);
static_assert(offsetof(MilesStream, sample) == 0x48);
static_assert(offsetof(MilesStream, pending_slot) == 0x4c);
static_assert(offsetof(MilesStream, movie) == 0x54);
static_assert(offsetof(MilesStream, pan) == 0x60);

MilesStream& sound(void* receiver) {
    return *static_cast<MilesStream*>(receiver);
}

Driver digital_driver() {
    return reinterpret_cast<Driver>(driver_handle);
}

// 30008820. Only the latency export has a fallback.
Word __stdcall default_latency(Driver) { return 64; }

template<class Proc>
void resolve_export(Proc& destination, const char* name) {
    destination = reinterpret_cast<Proc>(GetProcAddress(miles_module, name));
}

void resolve_miles_api() {
    resolve_export(miles.minimum_buffer_size, "_AIL_minimum_sample_buffer_size@12");
    resolve_export(miles.allocate_sample, "_AIL_allocate_sample_handle@4");
    resolve_export(miles.init_sample, "_AIL_init_sample@4");
    resolve_export(miles.stop_sample, "_AIL_stop_sample@4");
    resolve_export(miles.resume_sample, "_AIL_resume_sample@4");
    resolve_export(miles.set_sample_type, "_AIL_set_sample_type@12");
    resolve_export(miles.set_playback_rate, "_AIL_set_sample_playback_rate@8");
    resolve_export(miles.set_user_data, "_AIL_set_sample_user_data@12");
    resolve_export(miles.set_volume, "_AIL_set_sample_volume@8");
    resolve_export(miles.set_pan, "_AIL_set_sample_pan@8");
    GetProcAddress(miles_module, "_AIL_serve@0");
    resolve_export(miles.buffer_ready, "_AIL_sample_buffer_ready@4");
    resolve_export(miles.load_buffer, "_AIL_load_sample_buffer@16");
    GetProcAddress(miles_module, "_AIL_end_sample@4");
    resolve_export(miles.release_sample, "_AIL_release_sample_handle@4");
    GetProcAddress(miles_module, "_AIL_sample_status@4");
    resolve_export(miles.buffer_info, "_AIL_sample_buffer_info@20");
    resolve_export(miles.alloc_locked, "_AIL_mem_alloc_lock@4");
    resolve_export(miles.free_locked, "_AIL_mem_free_lock@4");
    GetProcAddress(miles_module, "_AIL_get_preference@4");
    resolve_export(miles.set_user_data, "_AIL_set_sample_user_data@12");
    resolve_export(miles.user_data, "_AIL_sample_user_data@8");
    resolve_export(miles.register_end_of_buffer, "_AIL_register_EOB_callback@8");
    resolve_export(miles.buffer_info, "_AIL_sample_buffer_info@20");
    resolve_export(miles.digital_latency, "_AIL_digital_latency@4");
    if (!miles.digital_latency) miles.digital_latency = default_latency;
}

Word sample_type(const MilesStream& stream) {
    return (stream.bits == 16 ? 1u : 0u) | (stream.channels == 2 ? 2u : 0u);
}

// 30008740. Miles supplies the sample, not the Bink receiver.
void __stdcall end_of_buffer(Sample sample) {
    BinkService(miles.user_data(sample, 0));
}

// 300086A0. Also reapplies the settings when sound is enabled again.
void initialize_sample(const MilesStream& stream) {
    miles.init_sample(stream.sample);
    miles.set_sample_type(stream.sample, sample_type(stream), stream.bits == 16);
    miles.set_playback_rate(stream.sample, stream.sample_rate);
    miles.set_volume(stream.sample, stream.volume);
    miles.set_pan(stream.sample, stream.pan);
    miles.set_user_data(stream.sample, 0, stream.movie);
    miles.register_end_of_buffer(stream.sample, end_of_buffer);
}

// 30008530. A ready slot is cached until submission. Poll underrun state only
// after a submission (or re-submission after resume) and until Bink consumes it.
Word __stdcall buffer_ready(void* receiver) {
    auto& stream = sound(receiver);
    if (stream.pending_slot == no_slot) stream.pending_slot = miles.buffer_ready(stream.sample);
    if (!stream.underrun && !stream.awaiting_submission &&
        miles.buffer_info(stream.sample, nullptr, nullptr, nullptr, nullptr)) {
        stream.underrun = 1;
    }
    return stream.pending_slot != no_slot;
}

// 30008590 / 300085C0.
Word __stdcall lock_buffer(void* receiver, Byte** destination, Word* size) {
    const auto& stream = sound(receiver);
    if (stream.pending_slot == no_slot) return 0;
    *destination = stream.buffers[stream.pending_slot];
    *size = stream.buffer_bytes;
    return 1;
}

Word __stdcall unlock_buffer(void* receiver, Word size) {
    auto& stream = sound(receiver);
    if (stream.pending_slot == no_slot) return 0;
    miles.load_buffer(stream.sample, stream.pending_slot, stream.buffers[stream.pending_slot], size);
    stream.awaiting_submission = 0;
    stream.pending_slot = no_slot;
    return 1;
}

// 30008600 / 30008650. Volume clamps signed input before unsigned scaling;
// pan scales unsigned input before clamping the result.
void __stdcall set_volume(void* receiver, Word volume) {
    auto& stream = sound(receiver);
    if (static_cast<std::int32_t>(volume) > 0x7fff) volume = 0x7fff;
    Word remainder;
    stream.volume = _udiv64(__emulu(volume, 127), 0x7fff, &remainder);
    miles.set_volume(stream.sample, stream.volume);
}

void __stdcall set_pan(void* receiver, Word pan) {
    auto& stream = sound(receiver);
    const auto scaled = static_cast<Word>(__emulu(pan, 127) >> 16);
    stream.pan = scaled > 127 ? 127 : scaled;
    miles.set_pan(stream.sample, stream.pan);
}

// 30008760 / 300087C0. The on/off callback accepts only literal 0 or 1;
// pause instead treats every value other than 1 as resume.
Word __stdcall set_enabled(void* receiver, Word enabled) {
    auto& stream = sound(receiver);
    if (enabled == 1 && !stream.enabled) {
        initialize_sample(stream);
        stream.enabled = 1;
    } else if (enabled == 0 && stream.enabled == 1) {
        miles.stop_sample(stream.sample);
        stream.enabled = 0;
    }
    return stream.enabled;
}

Word __stdcall pause_sample(void* receiver, Word pause) {
    auto& stream = sound(receiver);
    if (pause == 1) {
        miles.stop_sample(stream.sample);
    } else {
        miles.resume_sample(stream.sample);
        stream.awaiting_submission = 1;
    }
    return pause;
}

// 30008800. The stream owns the allocation and sample, not the driver handle.
void __stdcall close_sample(void* receiver) {
    auto& stream = sound(receiver);
    miles.free_locked(stream.buffers[0]);
    miles.release_sample(stream.sample);
}

// 300083F0. Receiver is the 0xc0-byte sound block at movie+0x2a8.
Word __stdcall open_miles_stream(void* receiver, Word rate, Word bits, Word channels, Word, void* movie) {
    auto& stream = *::new (receiver) MilesStream{};
    stream.sample_rate = rate;
    stream.bits = bits;
    stream.channels = channels;
    stream.sample = miles.allocate_sample(digital_driver());
    if (!stream.sample) return 0;

    stream.buffer_bytes = (miles.minimum_buffer_size(digital_driver(), rate, sample_type(stream)) + 15) & ~15u;
    stream.queue_minimum = bits == 8 ? stream.buffer_bytes * 2 : stream.buffer_bytes;
    stream.buffers[0] = miles.alloc_locked(stream.buffer_bytes * 2);
    if (!stream.buffers[0]) {
        miles.release_sample(stream.sample);
        return 0;
    }
    stream.buffers[1] = stream.buffers[0] + stream.buffer_bytes;
    stream.movie = movie;
    stream.awaiting_submission = 1;
    stream.pending_slot = no_slot;
    stream.volume = 127;
    stream.pan = 64;
    initialize_sample(stream);
    stream.latency = miles.digital_latency(digital_driver());

    stream.ready = buffer_ready;
    stream.lock = lock_buffer;
    stream.unlock = unlock_buffer;
    stream.set_volume = set_volume;
    stream.set_pan = set_pan;
    stream.pause = pause_sample;
    stream.set_enabled = set_enabled;
    stream.close = close_sample;
    return 1;
}

} // namespace

// 30008180. The module reference is retained even when its factory probe fails.
OpenSoundStream __stdcall BinkOpenMiles(Word parameter) {
    if (!parameter) return nullptr;
    if (driver_handle == unset_driver || driver_handle != parameter) {
        if (driver_handle != unset_driver && driver_change_guard) return nullptr;
        driver_handle = parameter;
    }
    if (!miles.minimum_buffer_size) {
        if (!miles_module) {
            const auto previous = SetErrorMode(SEM_NOOPENFILEERRORBOX);
            miles_module = LoadLibraryA("MSS32.DLL");
            SetErrorMode(previous);
        }
        if (reinterpret_cast<std::uintptr_t>(miles_module) >= 0x20) resolve_miles_api();
        if (!miles.minimum_buffer_size) return nullptr;
    }
    return open_miles_stream;
}

} // namespace bink
