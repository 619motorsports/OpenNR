#include "bink_movie_timing.h"
#include "bink_state.h"

#include <windows.h>

#include <algorithm>
#include <cstring>
#include <immintrin.h>
#include <intrin.h>

namespace bink {
namespace {

using Word = std::uint32_t;
using Byte = std::uint8_t;

static_assert(sizeof(void*) == sizeof(Word));

constexpr Word no_sound = UINT32_MAX;
constexpr Word skip_wait_yield = 0x08000000;
constexpr unsigned io_receiver = 0x110;
constexpr unsigned sound_receiver = 0x2a8;
constexpr unsigned sound_track = 0x1ec;
constexpr unsigned frames_played = 0x200;
constexpr unsigned clock_origin = 0x210;
constexpr unsigned clock_frame = 0x214;
constexpr unsigned sound_enabled = 0x230;
constexpr unsigned pending_rect_reset = 0x368;

using ReadFrame = Word (__stdcall*)(void*, Word, Word, void*, Word);
using IdleIO = Word (__stdcall*)(void*);
using SoundReady = Word (__stdcall*)(void*);
using SoundLock = Word (__stdcall*)(void*, Byte**, Word*);
using SoundUnlock = Word (__stdcall*)(void*, Word);
using SoundPause = Word (__stdcall*)(void*, Word);

template<class T = Word>
T& field(void* stream, unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<Byte*>(stream) + offset);
}

std::int32_t signed_word(Word value) {
    return static_cast<std::int32_t>(value);
}

// Keep x86 DIV's 32-bit quotient and fault behavior.
Word multiply_divide(Word value, Word factor, Word divisor) {
    Word remainder;
    return _udiv64(__emulu(value, factor), divisor, &remainder);
}

bool has_sound(void* stream) {
    return field(stream, sound_track) != no_sound;
}

// 30004940. Convert signed 16-bit PCM to unsigned 8-bit PCM.
Byte* copy_sound(Byte* destination, const Byte* source, Word bytes, bool convert) {
    if (convert) {
        for (Word samples = bytes >> 1; samples; --samples, source += 2) {
            *destination++ = static_cast<Byte>(source[1] ^ 0x80u);
        }
    } else if (bytes) {
        std::memcpy(destination, source, bytes);
        destination += bytes;
    }
    return destination;
}

struct MovieRect {
    Word x;
    Word y;
    Word width;
    Word height;
};

static_assert(sizeof(MovieRect) == 0x10);
constexpr unsigned rect_limit = 8;
constexpr unsigned rect_count = 0xb4;
constexpr unsigned rect_offset = 0x34;

struct TileMap {
    const Byte* dirty;
    Word pitch;
};

bool dirty_row(const Byte* row, int left, int right) {
    for (; left <= right; ++left) {
        if (row[left]) return true;
    }
    return false;
}

bool dirty_column(const Byte* cell, int rows, Word pitch) {
    for (; rows; --rows, cell += pitch) {
        if (*cell) return true;
    }
    return false;
}

// 30006830. Find the bounding rectangle of the marked 16-pixel tiles.
bool trim_rect(MovieRect& output, const TileMap& map, MovieRect region) {
    const int last_row = signed_word(region.height) / 16 - 1;
    const int last_column = signed_word(region.width) / 16 - 1;
    if (last_row < 0 || last_column < 0) return false;

    int top = 0;
    int bottom = last_row;
    int left = 0;
    int right = last_column;

    const auto* first_row = map.dirty + (signed_word(region.y) / 16) * map.pitch + signed_word(region.x) / 16;
    while (top <= bottom && !dirty_row(first_row + top * map.pitch, left, right)) ++top;
    if (top > bottom) return false;
    while (!dirty_row(first_row + bottom * map.pitch, left, right)) --bottom;
    const auto* top_row = first_row + top * map.pitch;
    const int rows = bottom - top + 1;
    while (!dirty_column(top_row + left, rows, map.pitch)) ++left;
    while (!dirty_column(top_row + right, rows, map.pitch)) --right;

    output = {region.x + 16u * left, region.y + 16u * top,
              region.width - 16u * (left + last_column - right),
              region.height - 16u * (top + last_row - bottom)};
    return true;
}

Word area(const MovieRect& rect) {
    return rect.width * rect.height;
}

struct RectSplit {
    MovieRect first;
    MovieRect second;
    std::int32_t saved_area;
};

// 30006990. Test a tile-aligned split on each axis. Keep the x split on a tie.
void split_rect(RectSplit& split, const TileMap& map, const MovieRect& rect) {
    // The rectangle was trimmed, so a split on either axis has marks on both sides.
    split.saved_area = 0;
    if (signed_word(rect.width) >= 32) {
        const Word width = (rect.width / 2 + 15) & ~15u;
        trim_rect(split.first, map, {rect.x, rect.y, width, rect.height});
        trim_rect(split.second, map, {rect.x + width, rect.y, rect.width - width, rect.height});
        split.saved_area = signed_word(area(rect) - area(split.first) - area(split.second));
    }
    if (signed_word(rect.height) >= 32) {
        const Word height = (rect.height / 2 + 15) & ~15u;
        MovieRect top;
        MovieRect bottom;
        trim_rect(top, map, {rect.x, rect.y, rect.width, height});
        trim_rect(bottom, map, {rect.x, rect.y + height, rect.width, rect.height - height});
        const auto saved = signed_word(area(rect) - area(top) - area(bottom));
        if (saved > split.saved_area) split = {top, bottom, saved};
    }
}

Word rect_order(const MovieRect& rect) {
    return (rect.y << 16) + rect.x;
}

void scale_and_clip(MovieRect& rect, Word mode, Word width, Word height) {
    if (mode == 0x30000000 || mode == 0x40000000 || mode == 0x50000000) {
        rect.x *= 2;
        rect.width *= 2;
    }
    if (mode == 0x10000000 || mode == 0x20000000 || mode == 0x40000000 || mode == 0x50000000) {
        rect.y *= 2;
        rect.height *= 2;
    }
    if (rect.x + rect.width > width) rect.width = width - rect.x;
    if (rect.y + rect.height > height) rect.height = height - rect.y;
}

} // namespace

// 30004970. Insert silence before the queued data and report its duration in milliseconds.
Word __cdecl pad_movie_sound_30004970(void* stream) {
    const Word target = field(stream, 0x378);
    auto& queued = field(stream, 0x29c);
    if (queued >= target) return 0;

    const Word missing = target - queued;
    const Word bytes_per_second = (field(stream, 0x2dc) * field(stream, 0x2e0) * field(stream, 0x2e4)) >> 3;
    const Word duration = missing * 1000u / bytes_per_second;
    auto& read = field<Byte*>(stream, 0x294);
    auto* base = field<Byte*>(stream, 0x288);
    const auto address = reinterpret_cast<std::uintptr_t>(read) - missing;
    const auto start = reinterpret_cast<std::uintptr_t>(base);
    read = reinterpret_cast<Byte*>(address);
    if (address < start) {
        const Word wrapped = start - address;
        read = reinterpret_cast<Byte*>(address + field(stream, 0x284));
        std::memset(base, 0, missing - wrapped);
        std::memset(read, 0, wrapped);
    } else {
        std::memset(read, 0, missing);
    }
    queued += missing;
    return duration;
}

// 30004710. Pump the device from the decoded sound ring without waiting for ownership.
void __stdcall service_movie_sound_30004710(void* stream) {
    if (!field<SoundReady>(stream, 0x2a8)) return;
    auto* sound = static_cast<Byte*>(stream) + sound_receiver;
    auto* lock_count = reinterpret_cast<volatile char*>(static_cast<Byte*>(stream) + 0x2a0);
    _InterlockedExchangeAdd8(lock_count, 1);
    if (field<volatile Word>(stream, 0x2a0) == 1 && field<SoundReady>(stream, 0x2a8)(sound)) {
        do {
            auto& queued = field(stream, 0x29c);
            if (queued <= field(stream, 0x2c8) &&
                (signed_word(field(stream, 0x0c)) <= signed_word(field(stream, 0x374)) || !queued)) break;

            if (field(stream, 0x2cc)) {
                field(stream, 0x2cc) = 0;
                const Word frame = field(stream, 0x0c);
                if (frame > 1 && signed_word(frame) <= signed_word(field(stream, 0x374))) {
                    const Word now = RADTimerRead();
                    if (now > field(stream, 0x37c)) {
                        ++field(stream, 0x370);
                        pad_movie_sound_30004970(stream);
                        field(stream, clock_origin) = 0;
                        field(stream, 0x37c) = now + 750u;
                    }
                }
            }

            Byte* destination;
            Word bytes;
            if (field<SoundLock>(stream, 0x2ac)(sound, &destination, &bytes)) {
                const bool convert = field(stream, 0x2a4) != 0;
                if (convert) bytes *= 2;
                bytes = (std::min)(bytes, queued);
                queued -= bytes;

                auto& read = field<Byte*>(stream, 0x294);
                const auto* end = field<const Byte*>(stream, 0x28c);
                const Word tail = reinterpret_cast<std::uintptr_t>(end) - reinterpret_cast<std::uintptr_t>(read);
                if (bytes > tail) {
                    destination = copy_sound(destination, read, tail, convert);
                    const auto rest = bytes - tail;
                    auto* base = field<Byte*>(stream, 0x288);
                    copy_sound(destination, base, rest, convert);
                    read = base + rest;
                } else {
                    copy_sound(destination, read, bytes, convert);
                    read = reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(read) + bytes);
                }
                field<SoundUnlock>(stream, 0x2b0)(sound, field(stream, 0x2a4) ? bytes >> 1 : bytes);
            }
        } while (field<SoundReady>(stream, 0x2a8)(sound));
    }
    _InterlockedExchangeAdd8(lock_count, -1);
}

// 30004650. Select a frame and leave its input ready for the decoder.
void __cdecl select_movie_frame_30004650(void* stream, Word frame) {
    const Word index = frame ? frame - 1 : 0;
    if (has_sound(stream)) service_movie_sound_30004710(stream);
    field(stream, 0x10) = field(stream, 0x0c);
    if (index == 0) {
        if (field(stream, sound_enabled)) {
            BinkSetSoundOnOff(stream, 0);
            BinkSetSoundOnOff(stream, 1);
        }
        field(stream, clock_origin) = 0;
    }

    const auto* offsets = field<const Word*>(stream, 0x10c);
    const Word offset = offsets[index] & ~1u;
    if (auto* preload = field<Byte*>(stream, 0x108)) {
        field<Byte*>(stream, 0x104) = preload + (offset - (offsets[0] & ~1u));
    } else {
        const Word bytes = (offsets[index + 1] & ~1u) - offset;
        field<ReadFrame>(stream, 0x114)(static_cast<Byte*>(stream) + io_receiver,
                                       index, offset, field<void*>(stream, 0x104), bytes);
    }
    if (has_sound(stream)) service_movie_sound_30004710(stream);
    field(stream, 0x0c) = index + 1;
}

// 30005710. Start the schedule at the most recently processed frame.
void __cdecl begin_movie_clock_30005710(void* stream) {
    if (!field(stream, clock_origin)) {
        field(stream, clock_origin) = RADTimerRead();
        field(stream, clock_frame) = field(stream, frames_played) - 1;
    }
}

// 30005C90. Charge elapsed time to the pending blit.
void __cdecl finish_movie_blit_30005c90(void* stream, Word now) {
    auto& started = field(stream, 0x20c);
    if (started) {
        field(stream, 0x244) += now - started;
        started = 0;
    }
}

// 300060D0. Keep the two longest frame intervals and their frame numbers.
void __cdecl finish_movie_frame_300060d0(void* stream, Word now) {
    auto& started = field(stream, 0x21c);
    if (!started) return;
    const Word elapsed = now - started;
    started = 0;
    if (elapsed > field(stream, 0x220)) {
        field(stream, 0x228) = field(stream, 0x220);
        field(stream, 0x220) = elapsed;
        field(stream, 0x22c) = field(stream, 0x224);
        field(stream, 0x224) = field(stream, 0x0c);
    } else if (elapsed > field(stream, 0x228)) {
        field(stream, 0x228) = elapsed;
        field(stream, 0x22c) = field(stream, 0x0c);
    }
}

// 30005C40.
void __stdcall BinkNextFrame(void* stream) {
    if (!stream) return;
    auto& changing_frame = field(stream, 0x138);
    changing_frame = 1;
    finish_movie_blit_30005c90(stream, RADTimerRead());
    const Word frame = field(stream, 0x0c);
    select_movie_frame_30004650(stream, frame < field(stream, 0x08) ? frame + 1 : 1);
    changing_frame = 0;
}

// 30005DA0. Flag 1 selects a frame without replaying from a key frame.
void __stdcall BinkGoto(void* stream, Word target, Word flags) {
    if (!stream) return;
    auto& changing_frame = field(stream, 0x138);
    changing_frame = 1;
    target = (std::min)(target, field(stream, 0x08));
    if ((flags & 1u) != 0) {
        select_movie_frame_30004650(stream, target);
    } else if (field(stream, 0x0c) != target) {
        const auto key = BinkGetKeyFrame(stream, target, 0);
        const auto current = field(stream, 0x0c);
        if (target < current || key > current) {
            select_movie_frame_30004650(stream, key);
            if (key == target) {
                changing_frame = 0;
                return;
            }
        }
        BinkPause(stream, 1);
        if (field(stream, 0x0c) != field(stream, 0x280)) BinkDoFrame(stream);
        BinkNextFrame(stream);
        while (field(stream, 0x0c) != target) {
            BinkDoFrame(stream);
            BinkNextFrame(stream);
        }
        BinkPause(stream, 0);
    }
    changing_frame = 0;
}

// 30005F40.
Word __stdcall BinkWait(void* stream) {
    if (!stream || (!field(stream, frames_played) && !field(stream, 0xfc)) || field(stream, 0x1c)) return 0;

    begin_movie_clock_30005710(stream);
    const Word origin = field(stream, clock_origin);
    if (has_sound(stream)) service_movie_sound_30004710(stream);
    const Word now = RADTimerRead();
    finish_movie_blit_30005c90(stream, now);
    finish_movie_frame_300060d0(stream, now);

    if (!field(stream, 0xfc) && (!has_sound(stream) || field(stream, sound_enabled))) {
        const Word rate = field(stream, 0x14);
        if (!rate) return 0;
        const Word frames = field(stream, frames_played) - field(stream, clock_frame);
        const Word scheduled = multiply_divide(frames * 1000u, field(stream, 0x18), rate);
        const Word scaled = multiply_divide(scheduled, field(stream, 0x2d8), 0x10000);
        const Word elapsed = now - origin;
        if (signed_word(elapsed) >= signed_word(scaled)) {
            if (signed_word(elapsed - scaled) > signed_word(field(stream, 0x218)) && !has_sound(stream)) {
                field(stream, clock_origin) = now;
                field(stream, clock_frame) = field(stream, frames_played) - 1;
            }
            return 0;
        }
    }

    if (!field<void*>(stream, 0x108) && field<IdleIO>(stream, 0x120)(static_cast<Byte*>(stream) + io_receiver) &&
        !(field(stream, 0x20) & skip_wait_yield)) {
        Sleep(0);
    }
    return 1;
}

// 30006140.
Word __stdcall BinkPause(void* stream, Word pause) {
    if (!stream) return 0;
    const Word now = RADTimerRead();
    finish_movie_blit_30005c90(stream, now);
    finish_movie_frame_300060d0(stream, now);
    auto& paused = field(stream, 0xfc);
    if (!pause && paused) field(stream, clock_origin) = 0;
    paused = pause;
    if (has_sound(stream)) field<SoundPause>(stream, 0x2bc)(static_cast<Byte*>(stream) + sound_receiver, pause);
    field(stream, pending_rect_reset) = 0;
    if (field(stream, frames_played) && has_sound(stream)) service_movie_sound_30004710(stream);
    return paused;
}

// 300061D0. The summary has 31 four-byte fields.
void __stdcall BinkGetSummary(void* stream, void* summary) {
    if (!stream || !summary) return;
    const Word now = RADTimerRead();
    finish_movie_blit_30005c90(stream, now);
    finish_movie_frame_300060d0(stream, now);
    std::memset(summary, 0, 0x7c);
    field(summary, 0x14) = field(stream, 0x14);
    field(summary, 0x18) = field(stream, 0x18);
    field(summary, 0x2c) = field(stream, 0x36c);
    field(summary, 0x30) = field(stream, 0x370);
    field(summary, 0x0c) = field(stream, 0x24c);
    field(summary, 0x10) = field(stream, 0x250);
    field(summary, 0x20) = field(stream, 0x08);
    field(summary, 0x24) = field(stream, frames_played);
    const Word end = RADTimerRead();
    field(summary, 0x08) = end - field(stream, 0x204);
    field(summary, 0x1c) = field(stream, 0x248);
    field(summary, 0x40) = field(stream, 0x240);
    field(summary, 0x3c) = field(stream, 0x23c);
    field(summary, 0x34) = field(stream, 0x244);
    field(summary, 0x68) = field(stream, 0x238);
    field(summary, 0x4c) = multiply_divide(field(stream, 0x134), 1000, field(stream, 0x13c) + 1);
    field(summary, 0x38) = field(stream, 0x140);
    field(summary, 0x44) = field(stream, 0x144);
    field(summary, 0x48) = field(stream, 0x148);

    const Word frames = field(stream, 0x08);
    const Word bytes = field(stream, 0x28) - (field<const Word*>(stream, 0x10c)[0] & ~1u);
    field(summary, 0x60) = multiply_divide(bytes, field(stream, 0x24c), field(stream, 0x250) * frames);
    field(summary, 0x64) = bytes / frames;
    field(summary, 0x74) = field(stream, 0xf4);
    field(summary, 0x78) = field(stream, 0xf8) + 1;
    field(summary, 0x00) = field(stream, 0x00);
    field(summary, 0x04) = field(stream, 0x04);
    field(summary, 0x50) = field(stream, 0x220);
    field(summary, 0x54) = field(stream, 0x228);
    field(summary, 0x58) = field(stream, 0x224);
    field(summary, 0x5c) = field(stream, 0x22c);
    field(summary, 0x6c) = field(stream, 0x14c);
    field(summary, 0x70) = field(stream, 0x150);
}

// 30006380. Read deltas from the stored history and the raw frame offsets.
void __stdcall BinkGetRealtime(void* stream, void* realtime, Word frames) {
    const Word now = RADTimerRead();
    finish_movie_blit_30005c90(stream, now);
    finish_movie_frame_300060d0(stream, now);
    const Word history = field(stream, 0x258);
    if (!frames || frames >= history) frames = history - 1;
    const Word frame = field(stream, 0x0c);
    if (frames > frame) {
        frames = frame - 1;
        if (!frames) frames = 1;
    }

    field(realtime, 0x00) = field(stream, 0x10);
    field(realtime, 0x04) = field(stream, 0x14);
    field(realtime, 0x08) = field(stream, 0x14);
    field(realtime, 0x2c) = field(stream, 0x154);
    field(realtime, 0x30) = field(stream, 0x158);
    const auto* offsets = field<const Word*>(stream, 0x10c);
    const Word bytes = offsets[frame] - offsets[frame - frames];
    field(realtime, 0x34) = multiply_divide(bytes, field(stream, 0x24c), field(stream, 0x250) * frames);
    field(realtime, 0x0c) = frames;

    const auto elapsed = [stream, frames](unsigned offset) {
        const auto* samples = field<const Word*>(stream, offset);
        return samples[0] - samples[frames];
    };
    const Word total = elapsed(0x260);
    field(realtime, 0x10) = total ? total : 1;
    field(realtime, 0x14) = elapsed(0x268);
    field(realtime, 0x18) = elapsed(0x264);
    field(realtime, 0x28) = elapsed(0x26c);
    field(realtime, 0x1c) = elapsed(0x270);
    field(realtime, 0x20) = elapsed(0x274);
    field(realtime, 0x24) = elapsed(0x278);
}

// 300064B0. Rebuild and cache the dirty rectangles only when the decoder invalidates them.
Word __stdcall BinkGetRects(void* stream, Word flags) {
    if (flags & 0x04000000) return 0;
    if (!(flags & 0x00080000) && !(field(stream, 0x20) & 0x00080000) && field(stream, pending_rect_reset)) return 0;
    auto& count = field(stream, rect_count);
    if (count != UINT32_MAX) return count;

    auto* output = reinterpret_cast<MovieRect*>(static_cast<Byte*>(stream) + rect_offset);
    const TileMap map{field<const Byte*>(stream, 0xdc), field(stream, 0xe0)};
    const MovieRect full_frame{0, 0, field(stream, 0xcc), field(stream, 0xd0)};
    count = trim_rect(output[0], map, full_frame);
    if (!count) return 0;

    MovieRect rects[rect_limit];
    const bool single_rect = (flags & 0x08000000) != 0;
    rects[0] = single_rect ? full_frame : output[0];
    if (!single_rect) {
        RectSplit splits[rect_limit];
        split_rect(splits[0], map, rects[0]);
        for (;;) {
            Word best = count;
            std::int32_t savings = 0;
            for (Word i = 0; i < count; ++i) {
                if (splits[i].saved_area > savings) {
                    best = i;
                    savings = splits[i].saved_area;
                }
            }
            if (best == count) break;
            const Word added = count;
            rects[best] = splits[best].second;
            rects[added] = splits[best].first;
            if (++count == rect_limit) break;
            split_rect(splits[best], map, rects[best]);
            split_rect(splits[added], map, rects[added]);
        }
    }

    for (Word i = 0; i < count; ++i) {
        Word first = 0;
        Word order = 0x7fff0000;
        for (Word candidate = 0; candidate < count; ++candidate) {
            const Word key = rect_order(rects[candidate]);
            if (key < order) {
                first = candidate;
                order = key;
            }
        }
        auto& rect = rects[first];
        scale_and_clip(rect, field(stream, 0x27c) & 0x70000000, field(stream, 0x00), field(stream, 0x04));
        output[i] = rect;
        rect.x = 0;
        rect.y = 0x7fffffff;
    }
    return count;
}

// 30006B40.
void __stdcall BinkService(void* stream) {
    if (has_sound(stream)) service_movie_sound_30004710(stream);
}

} // namespace bink
