#include "bink_movie_timing.h"
#include "bink_state.h"
#include "bink_yuv_setup.h"

#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <cstring>

namespace bink {

void __stdcall decode_audio_block_3001bb30(void*, const std::int16_t**, std::uint32_t*,
    const std::uint8_t*, const std::uint8_t**);
const std::uint8_t* __cdecl decode_bink_plane_30008ab0(std::uint8_t* output,
    const std::uint8_t* reference, std::uint32_t width, std::uint32_t height,
    std::uint32_t pitch, const std::uint8_t* packet, std::uint32_t key,
    std::uint8_t* dirty, std::uint32_t scale, void* scratch, std::uint32_t flags);

using BlitByte = std::uint8_t;
using BlitWord = std::uint32_t;
using BlitInt = std::int32_t;
using WholeBlit = BlitInt (__stdcall)(BlitByte*, BlitWord, BlitWord, BlitInt, const BlitByte*,
    BlitWord, BlitWord, BlitWord, BlitWord, BlitWord, BlitWord, BlitWord);
using MaskedBlit = BlitInt (__stdcall)(BlitByte*, BlitWord, BlitWord, BlitInt, const BlitByte*,
    BlitWord, const BlitByte*, BlitWord, BlitWord, BlitWord, BlitWord, BlitWord);
using AlphaBlit = BlitInt (__stdcall)(BlitByte*, BlitWord, BlitWord, BlitInt, const BlitByte*,
    BlitWord, BlitWord, BlitWord, BlitWord, BlitWord, BlitWord, const BlitByte*, BlitWord);
using MaskedAlphaBlit = BlitInt (__stdcall)(BlitByte*, BlitWord, BlitWord, BlitInt, const BlitByte*,
    BlitWord, const BlitByte*, BlitWord, BlitWord, BlitWord, BlitWord, const BlitByte*, BlitWord);

extern "C" {
WholeBlit YUV_blit_24bpp, YUV_blit_24rbpp, YUV_blit_32bpp, YUV_blit_32rbpp, YUV_blit_16bpp;
WholeBlit YUV_blit_YUY2, YUV_blit_UYVY;
MaskedBlit YUV_blit_24bpp_mask, YUV_blit_24rbpp_mask, YUV_blit_32bpp_mask, YUV_blit_32rbpp_mask;
MaskedBlit YUV_blit_16bpp_mask, YUV_blit_YUY2_mask, YUV_blit_UYVY_mask;
AlphaBlit YUV_blit_32abpp, YUV_blit_32rabpp, YUV_blit_16a4bpp, YUV_blit_16a1bpp;
MaskedAlphaBlit YUV_blit_32abpp_mask, YUV_blit_32rabpp_mask, YUV_blit_16a4bpp_mask, YUV_blit_16a1bpp_mask;
void __stdcall YUV_blit_YV12(BlitByte*, BlitWord, BlitWord, BlitInt, BlitWord, const BlitByte*,
    BlitWord, BlitWord, BlitWord, BlitWord, BlitWord, BlitWord, BlitWord);
}

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

constexpr Word alpha_plane = 0x00100000;
constexpr Word skip_chroma = 0x00020000;
constexpr Word no_luma_length = 0x00008000;

static_assert(sizeof(void*) == sizeof(Word));

template<class T = Word>
T& field(Byte* movie, unsigned offset) {
    return *reinterpret_cast<T*>(movie + offset);
}

Word packet_length(const Byte* packet) {
    Word count;
    std::memcpy(&count, packet, sizeof(count));
    return count;
}

Word round_eight(Word extent) { return (extent + 7u) & ~7u; }

// 30008930. Alpha and length-prefixed luma advance by the original size word.
void decode_picture_30008930(Byte* video, const Byte* reference, Byte* alpha,
        const Byte* alpha_reference, Byte* dirty, Word width, Word height, Word pitch, Word rows,
        const Byte* packet, Word key, void* scratch, Word flags, Word file_flags) {
    const auto luma_width = round_eight(width);
    const auto luma_height = round_eight(height);
    if (file_flags & alpha_plane) {
        if (flags & alpha_plane) {
            decode_bink_plane_30008ab0(alpha, alpha_reference, luma_width, luma_height,
                pitch, packet + 4, key, dirty, 1, scratch, flags);
        }
        packet += packet_length(packet);
    }
    const auto* length = packet;
    if ((flags & no_luma_length) == 0) packet += 4;
    auto* next = decode_bink_plane_30008ab0(video, reference, luma_width, luma_height,
        pitch, packet, key, dirty, 1, scratch, flags);
    if ((flags & no_luma_length) == 0) next = length + packet_length(length);
    if (flags & skip_chroma) return;

    const auto luma_bytes = pitch * rows;
    video += luma_bytes;
    reference += luma_bytes;
    pitch >>= 1;
    rows >>= 1;
    const auto chroma_bytes = pitch * rows;
    const auto chroma_width = round_eight((width + 1u) >> 1);
    const auto chroma_height = round_eight((height + 1u) >> 1);
    next = decode_bink_plane_30008ab0(video, reference, chroma_width, chroma_height,
        pitch, next, key, dirty, 2, scratch, flags);
    decode_bink_plane_30008ab0(video + chroma_bytes, reference + chroma_bytes,
        chroma_width, chroma_height, pitch, next, key, dirty, 2, scratch, flags);
}

void queue_pcm(Byte* movie, const Byte* pcm, Word bytes) {
    auto*& write = field<Byte*>(movie, 0x290);
    const auto end = field<Byte*>(movie, 0x28c);
    field(movie, 0x29c) += bytes;
    const auto tail = static_cast<Word>(end - write);
    if (tail < bytes) {
        if (tail) std::memcpy(write, pcm, tail);
        pcm += tail;
        bytes -= tail;
        write = field<Byte*>(movie, 0x288);
    }
    if (bytes) std::memcpy(write, pcm, bytes);
    write += bytes;
}

// 30005951. Count decoded bytes before truncating to the ring's free space.
void decode_sound_packet(Byte* movie, const Byte* packet) {
    auto remaining = packet_length(packet);
    packet += 4;
    auto* lock = reinterpret_cast<volatile char*>(movie + 0x2a0);
    _InterlockedExchangeAdd8(lock, 1);
    while (field<volatile Word>(movie, 0x2a0) != 1) Sleep(0);
    while (remaining != 0) {
        const auto free = field(movie, 0x284) - field(movie, 0x29c);
        if (!free) break;
        const std::int16_t* pcm;
        Word decoded;
        decode_audio_block_3001bb30(field<void*>(movie, 0x298), &pcm, &decoded, packet, &packet);
        decoded = (std::min)(decoded, remaining);
        remaining -= decoded;
        queue_pcm(movie, reinterpret_cast<const Byte*>(pcm), (std::min)(decoded, free));
    }
    _InterlockedExchangeAdd8(lock, -1);
}

void push_history(Byte* movie, unsigned history, unsigned source) {
    auto* samples = field<Word*>(movie, history);
    std::memmove(samples + 1, samples, field(movie, 0x25c));
    *samples = field(movie, source);
}

bool has_sound(Byte* movie) { return field(movie, 0x1ec) != UINT32_MAX; }

Word stream_percent(Byte* movie) {
    return (field(movie, 0x158) + 1u) * 100u / (field(movie, 0x154) + 1u);
}

void yield_to_input(Byte* movie) {
    if (!(field(movie, 0x20) & 0x08000000u) && !field(movie, 0x108) &&
            !field(movie, 0x130) && stream_percent(movie) < 75) Sleep(0);
}

bool is_late(Byte* movie) {
    begin_movie_clock_30005710(movie);
    const Word elapsed = RADTimerRead() - field(movie, 0x210);
    Word remainder;
    const Word frames = (field(movie, 0x200) - field(movie, 0x214)) * 1000u;
    const auto scheduled = _udiv64(__emulu(frames, field(movie, 0x18)), field(movie, 0x14), &remainder);
    const auto scaled = _udiv64(__emulu(scheduled, field(movie, 0x2d8)), 0x10000, &remainder);
    return elapsed >= scaled && elapsed - scaled > field(movie, 0x218);
}

using Idle = Word (__stdcall*)(void*);

// 30004D0D. A late frame can refill input and restart the real sound backend.
void skip_late_copy(Byte* movie) {
    field(movie, 0x368) = 1;
    ++field(movie, 0x36c);
    if (field(movie, 0x108) || stream_percent(movie) >= 10 || field(movie, 0xfc)) return;
    field(movie, 0x138) = 0;
    while (stream_percent(movie) < 40) {
        if (has_sound(movie)) service_movie_sound_30004710(movie);
        if (!field<Idle>(movie, 0x120)(movie + 0x110)) break;
    }
    if (field(movie, 0x2cc)) {
        const auto frame = field(movie, 0x0c);
        field(movie, 0x2cc) = 0;
        if (frame > 1 && static_cast<std::int32_t>(frame) <= field<std::int32_t>(movie, 0x374)) {
            BinkSetSoundOnOff(movie, 0);
            auto* lock = reinterpret_cast<volatile char*>(movie + 0x2a0);
            _InterlockedExchangeAdd8(lock, 1);
            while (stream_percent(movie) < 90 && field<Idle>(movie, 0x120)(movie + 0x110)) {}
            while (field<volatile Word>(movie, 0x2a0) != 1) Sleep(0);
            ++field(movie, 0x370);
            pad_movie_sound_30004970(movie);
            field(movie, 0x210) = 0;
            _InterlockedExchangeAdd8(lock, -1);
            BinkSetSoundOnOff(movie, 1);
        }
    }
    field(movie, 0x138) = 1;
}

struct BlitRoute {
    WholeBlit* whole;
    MaskedBlit* masked;
    AlphaBlit* alpha = nullptr;
    MaskedAlphaBlit* masked_alpha = nullptr;
};

// 30005694 / 300056D0. Planar format 15 always uses the full-copy route.
constexpr BlitRoute outputs[]{
    {YUV_blit_24bpp, YUV_blit_24bpp_mask},
    {YUV_blit_24rbpp, YUV_blit_24rbpp_mask},
    {YUV_blit_32bpp, YUV_blit_32bpp_mask},
    {YUV_blit_32rbpp, YUV_blit_32rbpp_mask},
    {YUV_blit_32bpp, YUV_blit_32bpp_mask, YUV_blit_32abpp, YUV_blit_32abpp_mask},
    {YUV_blit_32rbpp, YUV_blit_32rbpp_mask, YUV_blit_32rabpp, YUV_blit_32rabpp_mask},
    {YUV_blit_16bpp, YUV_blit_16bpp_mask, YUV_blit_16a4bpp, YUV_blit_16a4bpp_mask},
    {YUV_blit_16bpp, YUV_blit_16bpp_mask, YUV_blit_16a1bpp, YUV_blit_16a1bpp_mask},
    {YUV_blit_16bpp, YUV_blit_16bpp_mask},
    {YUV_blit_16bpp, YUV_blit_16bpp_mask},
    {YUV_blit_16bpp, YUV_blit_16bpp_mask},
    {YUV_blit_16bpp, YUV_blit_16bpp_mask},
    {YUV_blit_YUY2, YUV_blit_YUY2_mask},
    {YUV_blit_UYVY, YUV_blit_UYVY_mask},
};

void blit_picture(Byte* movie, Byte* destination, BlitInt pitch, Word target_height,
        Word x, Word y, Word flags) {
    const auto format = flags & 15u;
    if (!format) return;
    const auto bank = field(movie, 0xb8) * 4u;
    const auto* source = field<const Byte*>(movie, 0xbc + bank);
    const auto width = field(movie, 0x1e4);
    const auto height = field(movie, 0x1e8);
    const auto source_pitch = field(movie, 0xcc);
    const auto source_height = field(movie, 0xd0);
    if (format == 15) {
        YUV_blit_YV12(destination, x, y, pitch, target_height, source, 0, 0,
            width, height, source_pitch, source_height, flags);
        return;
    }

    const auto& route = outputs[format - 1];
    const bool use_alpha = route.alpha && field<void*>(movie, 0xc4);
    const auto* dirty = field<const Byte*>(movie, 0xdc);
    const auto full = (flags & 0x80000000u) ||
        std::strlen(reinterpret_cast<const char*>(dirty)) >= field(movie, 0xe4);
    if (full) {
        if (use_alpha) route.alpha(destination, x, y, pitch, source, 0, 0, width, height,
            source_pitch, source_height, field<const Byte*>(movie, 0xc4 + bank), flags);
        else route.whole(destination, x, y, pitch, source, 0, 0, width, height, source_pitch, source_height, flags);
    } else {
        const auto mask_pitch = field(movie, 0xe0);
        if (use_alpha) route.masked_alpha(destination, x, y, pitch, dirty, mask_pitch, source,
            width, height, source_pitch, source_height, field<const Byte*>(movie, 0xc4 + bank), flags);
        else route.masked(destination, x, y, pitch, dirty, mask_pitch, source, width, height, source_pitch, source_height, flags);
    }
}

} // namespace

// 30005740. A read error returns one and leaves the busy word set.
std::uint32_t __stdcall BinkDoFrame(void* stream) {
    if (!stream) return 0;
    auto* movie = static_cast<Byte*>(stream);
    if (field(movie, 0x280) == field(movie, 0x0c)) return 0;
    field(movie, 0x138) = 1;
    field(movie, 0x208) = RADTimerRead();
    push_history(movie, 0x260, 0x208);
    push_history(movie, 0x268, 0x23c);
    push_history(movie, 0x264, 0x240);
    push_history(movie, 0x26c, 0x244);
    push_history(movie, 0x270, 0x140);
    push_history(movie, 0x274, 0x144);
    push_history(movie, 0x278, 0x148);
    if (!field(movie, 0x204)) {
        Word remainder;
        const auto period = _udiv64(__emulu(1000, field(movie, 0x250)), field(movie, 0x24c), &remainder);
        field<Word*>(movie, 0x260)[1] = field(movie, 0x208) - period;
        field(movie, 0x204) = field(movie, 0x208);
        field(movie, 0x148) = field(movie, 0x144) = 0;
    } else if (has_sound(movie)) {
        service_movie_sound_30004710(movie);
    }
    field(movie, 0x21c) = field(movie, 0x208);
    auto* packet = field<const Byte*>(movie, 0x104);
    if (field(movie, 0x12c)) field(movie, 0x1c) = 1;
    if (field(movie, 0x1c)) return 1;

    for (std::int32_t track = 0; track < field<std::int32_t>(movie, 0xf0); ++track) {
        const auto size = packet_length(packet);
        packet += 4;
        if (static_cast<Word>(track) == field(movie, 0x1ec) && size) decode_sound_packet(movie, packet);
        packet += size;
    }
    const auto video_start = RADTimerRead();
    if (field(movie, 0x234)) {
        auto* dirty = field<Byte*>(movie, 0xdc);
        if (!field(movie, 0x368)) {
            const auto tiles = (field(movie, 0xcc) >> 4) * (field(movie, 0xd0) >> 4);
            if (tiles) std::memset(dirty, 0, tiles);
        }
        yield_to_input(movie);
        const auto flags = field(movie, 0x20);
        const auto bank = field(movie, 0xb8);
        const auto next = (bank ^ 1u) * 4;
        const auto prior = bank * 4;
        const auto frame = field(movie, 0x0c);
        const auto key = field<const Word*>(movie, 0x10c)[frame - 1] & 1u;
        decode_picture_30008930(field<Byte*>(movie, 0xbc + next), field<Byte*>(movie, 0xbc + prior),
            field<Byte*>(movie, 0xc4 + next), field<Byte*>(movie, 0xc4 + prior), dirty,
            field(movie, 0x1e4), field(movie, 0x1e8), field(movie, 0xcc), field(movie, 0xd0),
            packet, key, movie + 0x380, flags, field(movie, 0x24));
        field(movie, 0xb8) ^= 1u;
    }
    if (has_sound(movie)) service_movie_sound_30004710(movie);
    field(movie, 0xb4) = UINT32_MAX;
    ++field(movie, 0x200);
    begin_movie_clock_30005710(movie);
    const auto now = RADTimerRead();
    field(movie, 0x240) += video_start - field(movie, 0x208);
    field(movie, 0x20c) = now;
    field(movie, 0x23c) += now - video_start;
    field(movie, 0x280) = field(movie, 0x0c);
    field(movie, 0x10) = field(movie, 0x0c);
    field(movie, 0x138) = 0;
    return 0;
}

// 30004BA0. Return one for a late copy even if flag 0x80000 forces the blit.
std::uint32_t __stdcall BinkCopyToBuffer(void* stream, void* output, BlitInt pitch,
        BlitWord target_height, BlitWord x, BlitWord y, BlitWord flags) {
    if (!stream || !output) return 0;
    auto* movie = static_cast<Byte*>(stream);
    auto* destination = static_cast<Byte*>(output);
    field(movie, 0x138) = 1;
    flags |= field(movie, 0x20) & 0x70030000u;
    YUV_init(flags & 15u);
    if (pitch < 0) {
        const auto shift = (target_height - y - 1u) * static_cast<Word>(pitch);
        destination = reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(destination) - shift);
        y = 0;
    }
    bool late = false;
    if (has_sound(movie)) {
        service_movie_sound_30004710(movie);
        if (has_sound(movie) && field(movie, 0x14) && !field(movie, 0xfc)) {
            late = is_late(movie);
            if (!late) field(movie, 0x368) = 0;
            else if (((flags | field(movie, 0x20)) & 0x00080000u) == 0) {
                skip_late_copy(movie);
                field(movie, 0x138) = 0;
                return 1;
            }
        }
    }
    yield_to_input(movie);
    field(movie, 0x27c) = flags;
    blit_picture(movie, destination, pitch, target_height, x, y, flags);
    if (has_sound(movie)) service_movie_sound_30004710(movie);
    field(movie, 0x138) = 0;
    return late;
}

} // namespace bink
