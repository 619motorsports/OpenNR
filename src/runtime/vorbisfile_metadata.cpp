#include "vorbisfile_native.h"

namespace {
using namespace vorbisfile_native;

struct Pair { u32 low, high; };

Pair load_pair(const void* pointer) {
    const auto* value = words(pointer);
    const u32 low = value[0];
    return {low, value[1]};
}
Pair subtract_pair(Pair left, Pair right) {
    return {left.low - right.low, left.high - right.high - (left.low < right.low)};
}
Pair add_pair(Pair left, Pair right) {
    const u32 low = left.low + right.low;
    return {low, left.high + right.high + (low < left.low)};
}
Pair times_eight(Pair value) {
    return {value.low << 3, (value.high << 3) | (value.low >> 29)};
}
i64 signed_pair(Pair value) {
    return static_cast<i64>((static_cast<u64>(value.high) << 32) | value.low);
}
const void* pair_at(const void* pointer, i32 link) {
    return offset(pointer, multiply(link, 8));
}
volatile VorbisInfo* info_at(VorbisInfo* pointer, i32 link) {
#if defined(_WIN32) && !defined(_WIN64)
    return reinterpret_cast<volatile VorbisInfo*>(offset(pointer, multiply(link, 32)));
#else
    return static_cast<volatile VorbisInfo*>(&pointer[link]);
#endif
}
// The next low word precedes the current low word; the high words follow.
Pair raw_difference(const void* offsets, i32 link) {
    const auto* current = words(pair_at(offsets, link));
    const u32 next_low = current[2];
    const u32 low = current[0];
    const u32 next_high = current[3];
    const u32 high = current[1];
    return subtract_pair({next_low, next_high}, {low, high});
}
Pair data_bits(const void* offsets, const void* data_offsets, i32 link) {
    const auto* next = words(pair_at(offsets, add(link, 1)));
    const auto* data = words(pair_at(data_offsets, link));
    const u32 next_low = next[0];
    const u32 data_low = data[0];
    const u32 next_high = next[1];
    const u32 data_high = data[1];
    return times_eight(subtract_pair({next_low, next_high}, {data_low, data_high}));
}
} // namespace

extern "C" {
// Native 10001B20..10001B27 and 10001B30..10001B37.
i32 NR_VF_CDECL ov_streams(VorbisFile* file) {
    return static_cast<volatile VorbisFile*>(file)->links;
}
i32 NR_VF_CDECL ov_seekable(VorbisFile* file) {
    return static_cast<volatile VorbisFile*>(file)->seekable;
}

// Native 10001B40..10001C8B: qword numerator store, real floor, then _ftol.
i32 NR_VF_CDECL ov_bitrate(VorbisFile* file, i32 link) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (state->ready_state < 2) return -131;
    const i32 links = state->links;
    for (;;) {
        if (link >= links) return -131;
        if (state->seekable) {
            if (link < 0) {
                Pair bits{0, 0};
                if (links > 0) {
                    const auto* offsets = state->offsets;
                    const auto* data_offsets = state->data_offsets;
                    for (i32 index = 0; index < links; index = add(index, 1))
                        bits = add_pair(bits, data_bits(offsets, data_offsets, index));
                }
                volatile double numerator = static_cast<double>(static_cast<Extended>(signed_pair(bits)));
                const Extended duration = ov_time_total(file, -1);
                volatile double argument = static_cast<double>(static_cast<Extended>(numerator) / duration + 0.5L);
                const Extended rounded = vorbisfile_native::floor(argument);
                return static_cast<i32>(truncate_extended_10003300(rounded));
            }
        } else if (link != 0) {
            link = 0;
            continue;
        }
        // Native reloads seekable here rather than retaining the earlier test.
        if (state->seekable) {
            const auto* offsets = state->offsets;
            const auto* data_offsets = state->data_offsets;
            const Pair bits = data_bits(offsets, data_offsets, link);
            volatile double numerator = static_cast<double>(static_cast<Extended>(signed_pair(bits)));
            const Extended duration = ov_time_total(file, link);
            volatile double argument = static_cast<double>(static_cast<Extended>(numerator) / duration + 0.5L);
            const Extended rounded = vorbisfile_native::floor(argument);
            return static_cast<i32>(truncate_extended_10003300(rounded));
        }
        const auto* info = info_at(state->info, link);
        i32 bitrate = static_cast<i32>(info->bitrate_nominal);
        if (bitrate > 0) return bitrate;
        bitrate = static_cast<i32>(info->bitrate_upper);
        if (bitrate <= 0) return -1;
        const i32 lower = static_cast<i32>(info->bitrate_lower);
        if (lower <= 0) return bitrate;
        // ADD wraps before the signed division; overflow is not repaired.
        return add(bitrate, lower) / 2;
    }
}

// Native 10001C90..10001CF3: unordered samptrack compares equal to zero.
i32 NR_VF_CDECL ov_bitrate_instant(VorbisFile* file) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    const i32 link = state->seekable ? state->current_link : 0;
    if (state->ready_state < 2) return -131;
    const double samples = state->samptrack;
    if (!(samples < 0.0 || samples > 0.0)) return -1;
    const Extended rate = info_at(state->info, link)->rate;
    const Extended bits = state->bittrack;
    const Extended sample_count = state->samptrack;
    const i32 result = static_cast<i32>(truncate_extended_10003300(rate * (bits / sample_count) + 0.5L));
#if defined(_WIN32) && !defined(_WIN64)
    auto* fields = words(file);
    fields[26] = 0; // Native low bittrack, low samptrack, then their high words.
    fields[28] = 0;
    fields[27] = 0;
    fields[29] = 0;
#else
    state->bittrack = 0.0;
    state->samptrack = 0.0;
#endif
    return result;
}

// Native 10001D00..10001D32: retry clamping, not a ready-state check.
i32 NR_VF_CDECL ov_serialnumber(VorbisFile* file, i32 link) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    for (;;) {
        const i32 links = state->links;
        if (link >= links) {
            link = sub(links, 1);
            continue;
        }
        if (!state->seekable) {
            if (link < 0) return state->current_serial;
            link = -1;
            continue;
        }
        if (link < 0) return state->current_serial;
        return static_cast<i32>(*words(offset(state->serial_numbers, multiply(link, 4))));
    }
}

// Native 10001D40..10001DAB: all-links intentionally discards every high word.
i64 NR_VF_CDECL ov_raw_total(VorbisFile* file, i32 link) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (state->ready_state < 2 || !state->seekable || link >= state->links) return -131;
    if (link >= 0) return signed_pair(raw_difference(state->offsets, link));
    u32 total = 0;
    for (i32 index = 0; index < state->links; index = add(index, 1))
        total += static_cast<u32>(ov_raw_total(file, index));
    return static_cast<i32>(total);
}

// Native 10001DB0..10001E12: unlike raw_total, this sum retains both words.
i64 NR_VF_CDECL ov_pcm_total(VorbisFile* file, i32 link) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (state->ready_state < 2 || !state->seekable || link >= state->links) return -131;
    if (link >= 0) return signed_pair(load_pair(pair_at(state->pcm_lengths, link)));
    Pair total{0, 0};
    for (i32 index = 0; index < state->links; index = add(index, 1)) {
        const u64 value = static_cast<u64>(ov_pcm_total(file, index));
        total = add_pair(total, {static_cast<u32>(value), static_cast<u32>(value >> 32)});
    }
    return signed_pair(total);
}

// Native 10001E20..10001EA4: each recursive sum is rounded through a qword.
Extended NR_VF_CDECL ov_time_total(VorbisFile* file, i32 link) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (state->ready_state < 2 || !state->seekable || link >= state->links) return -131.0L;
    if (link >= 0) {
        const auto* lengths = state->pcm_lengths;
        auto* infos = state->info;
        const Extended samples = signed_pair(load_pair(pair_at(lengths, link)));
        return samples / static_cast<Extended>(info_at(infos, link)->rate);
    }
    volatile double total = 0.0;
    for (i32 index = 0; index < state->links; index = add(index, 1)) {
        const Extended duration = ov_time_total(file, index);
        total = static_cast<double>(duration + static_cast<Extended>(total));
    }
    return total;
}

// Native 10002C90..10002CA9 and 10002CB0..10002CC9: EDX:EAX returns.
i64 NR_VF_CDECL ov_raw_tell(VorbisFile* file) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (state->ready_state < 2) return -131;
#if defined(_WIN32) && !defined(_WIN64)
    return signed_pair(load_pair(offset(file, 8)));
#else
    return state->offset;
#endif
}
i64 NR_VF_CDECL ov_pcm_tell(VorbisFile* file) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (state->ready_state < 2) return -131;
#if defined(_WIN32) && !defined(_WIN64)
    return signed_pair(load_pair(offset(file, 80)));
#else
    return state->pcm_offset;
#endif
}

// Native 10002CD0..10002D9A: backwards selection; unseekable uses info[-1].
Extended NR_VF_CDECL ov_time_tell(VorbisFile* file) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    i32 link = -1;
    Pair pcm_base{0, 0};
    volatile double time_base = 0.0;
    if (state->ready_state < 2) return -131.0L;
    if (state->seekable) {
        const u64 total = static_cast<u64>(ov_pcm_total(file, -1));
        pcm_base = {static_cast<u32>(total), static_cast<u32>(total >> 32)};
        time_base = static_cast<double>(ov_time_total(file, -1));
        link = sub(state->links, 1);
        while (link >= 0) {
            pcm_base = subtract_pair(pcm_base, load_pair(pair_at(state->pcm_lengths, link)));
            const Extended duration = ov_time_total(file, link);
            time_base = static_cast<double>(static_cast<Extended>(time_base) - duration);
#if defined(_WIN32) && !defined(_WIN64)
            const u32 pcm_high = words(offset(file, 80))[1];
            if (static_cast<i32>(pcm_high) > static_cast<i32>(pcm_base.high)) break;
            if (pcm_high == pcm_base.high && words(offset(file, 80))[0] >= pcm_base.low) break;
#else
            const u32 pcm_high = words(&file->pcm_offset)[1];
            if (static_cast<i32>(pcm_high) > static_cast<i32>(pcm_base.high)) break;
            if (pcm_high == pcm_base.high && words(&file->pcm_offset)[0] >= pcm_base.low) break;
#endif
            link = sub(link, 1);
        }
    }
    // Native loads pcm low, info pointer, then pcm high.
#if defined(_WIN32) && !defined(_WIN64)
    const u32 pcm_low = words(offset(file, 80))[0];
    auto* infos = state->info;
    const u32 pcm_high = words(offset(file, 80))[1];
#else
    const u32 pcm_low = words(&file->pcm_offset)[0];
    auto* infos = state->info;
    const u32 pcm_high = words(&file->pcm_offset)[1];
#endif
    const Extended delta = signed_pair(subtract_pair({pcm_low, pcm_high}, pcm_base));
    return delta / static_cast<Extended>(info_at(infos, link)->rate) + static_cast<Extended>(time_base);
}

// Native 10002DA0..10002DD9 and 10002DE0..10002E19.
VorbisInfo* NR_VF_CDECL ov_info(VorbisFile* file, i32 link) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (!state->seekable) return state->info;
    if (link < 0) {
        if (state->ready_state < 3) return state->info;
        const i32 current = state->current_link;
#if defined(_WIN32) && !defined(_WIN64)
        return reinterpret_cast<VorbisInfo*>(offset(state->info, multiply(current, 32)));
#else
        return &state->info[current];
#endif
    }
    if (link >= state->links) return nullptr;
#if defined(_WIN32) && !defined(_WIN64)
    return reinterpret_cast<VorbisInfo*>(offset(state->info, multiply(link, 32)));
#else
    return &state->info[link];
#endif
}
VorbisComment* NR_VF_CDECL ov_comment(VorbisFile* file, i32 link) {
    auto* state = static_cast<volatile VorbisFile*>(file);
    if (!state->seekable) return state->comments;
    if (link < 0) {
        if (state->ready_state < 3) return state->comments;
        const i32 current = state->current_link;
#if defined(_WIN32) && !defined(_WIN64)
        return reinterpret_cast<VorbisComment*>(offset(state->comments, multiply(current, 16)));
#else
        return &state->comments[current];
#endif
    }
    if (link >= state->links) return nullptr;
#if defined(_WIN32) && !defined(_WIN64)
    return reinterpret_cast<VorbisComment*>(offset(state->comments, multiply(link, 16)));
#else
    return &state->comments[link];
#endif
}
}
