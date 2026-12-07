#include "vorbisfile_native.h"

using namespace vorbisfile_native;

namespace {
i64 read_pair(const void* pointer) {
    const u32 low = words(pointer)[0];
    const u32 high = words(pointer)[1];
    return static_cast<i64>((static_cast<u64>(high) << 32) | low);
}

i64 read_index(const i64* pointer, i32 index) {
    return read_pair(offset(pointer, multiply(index, 8)));
}

i64 add64(i64 left, i64 right) {
    return static_cast<i64>(static_cast<u64>(left) + static_cast<u64>(right));
}

i64 sub64(i64 left, i64 right) {
    return static_cast<i64>(static_cast<u64>(left) - static_cast<u64>(right));
}

void store_pair(void* pointer, i64 value) {
    words(pointer)[0] = static_cast<u32>(value);
    words(pointer)[1] = static_cast<u32>(static_cast<u64>(value) >> 32);
}

// ADD/store-low/load-high/ADC/store-high is observable for aliased state.
void advance_pcm(VorbisFile* file, i64 amount) {
    const u32 low = words(&file->pcm_offset)[0];
    const u32 sum = low + static_cast<u32>(amount);
    words(&file->pcm_offset)[0] = sum;
    const u32 high = words(&file->pcm_offset)[1];
    words(&file->pcm_offset)[1] = high + static_cast<u32>(static_cast<u64>(amount) >> 32)
        + static_cast<u32>(sum < low);
}

// Use the signed helper; keep its wrapped MIN/-1 result defined in C++.
i64 divide64(i64 numerator, i64 denominator) {
    constexpr i64 minimum = -9223372036854775807LL - 1;
    if (numerator == minimum && denominator == -1) return minimum;
    return numerator / denominator;
}

int seek_failure(VorbisFile* file, int error) {
    store_pair(&file->pcm_offset, -1);
    decode_clear_10002160(file);
    return error;
}
}

// 100021a0..10002577; native offsets and search bounds are signed 32-bit.
extern "C" i32 NR_VF_CDECL ov_pcm_seek_page(VorbisFile* file, i64 position) {
    i64 pcm_base = ov_pcm_total(file, -1);
    if (file->ready_state < 2) return -131;
    if (!file->seekable) return -138;
    if (position < 0 || position > pcm_base) return -131;

    i32 link = sub(file->links, 1);
    for (; link >= 0; link = sub(link, 1)) {
        pcm_base = sub64(pcm_base, read_index(file->pcm_lengths, link));
        if (position >= pcm_base) break;
    }
    const i64 target = sub64(position, pcm_base);
    i32 end = static_cast<i32>(words(offset(file->offsets, multiply(add(link, 1), 8)))[0]);
    i32 begin = static_cast<i32>(words(offset(file->offsets, multiply(link, 8)))[0]);
    i32 best = begin;
    i64 begin_time = 0;
    i64 end_time = read_index(file->pcm_lengths, link);
    OggPage search_page;
    while (begin < end) {
        const i32 span = sub(end, begin);
        i32 bisect = begin;
        if (span >= 8500) {
            const i64 product = static_cast<i64>(static_cast<u64>(sub64(target, begin_time))
                * static_cast<u64>(static_cast<i64>(span)));
            bisect = sub(add(static_cast<i32>(divide64(product, sub64(end_time, begin_time))), begin), 8500);
            if (bisect <= begin) bisect = add(begin, 1);
        }
        seek_helper_100016d0(file, bisect);
        bool interpolate = false;
        while (begin < end) {
            const i32 page_offset = get_next_page_100013a0(file, &search_page, sub(end, bisect));
            if (page_offset == -128) return seek_failure(file, page_offset);
            if (page_offset < 0) {
                if (bisect <= add(begin, 1)) break;
                if (bisect == 0) return seek_failure(file, page_offset);
                bisect = sub(bisect, 8500);
                if (bisect <= begin) bisect = add(begin, 1);
                seek_helper_100016d0(file, bisect);
                continue;
            }
            const i64 granule = ogg_page_granulepos(&search_page);
            if (granule < target) {
                begin = static_cast<i32>(words(&file->offset)[0]);
                begin_time = granule;
                best = page_offset;
                // The old DLL compares against the byte offset here, not the granule.
                if (sub64(target, static_cast<i64>(begin)) > 44100) {
                    interpolate = true;
                    break;
                }
                bisect = begin;
                continue;
            }
            if (bisect <= add(begin, 1)) break;
            if (static_cast<i64>(end) == read_pair(&file->offset)) {
                bisect = sub(bisect, 8500);
                end = page_offset;
                if (bisect <= begin) bisect = add(begin, 1);
                seek_helper_100016d0(file, bisect);
                continue;
            }
            end = page_offset;
            end_time = granule;
            interpolate = true;
            break;
        }
        if (!interpolate) break;
    }

    decode_clear_10002160(file);
    seek_helper_100016d0(file, best);
    OggPage page;
    if (get_next_page_100013a0(file, &page, -1) < 0) return -2;
    const i32 serial = ogg_page_serialno(&page);
    file->current_serial = serial;
    file->current_link = link;
    ogg_stream_init(&file->stream, serial);
    ogg_stream_reset(&file->stream);
    file->ready_state = 3;
    ogg_stream_pagein(&file->stream, &page);
    OggPacket packet;
    for (;;) {
        const i32 result = ogg_stream_packetpeek(&file->stream, &packet);
        if (result == 0) {
            for (;;) {
                const i32 previous = get_prev_page_100015f0(file, &page);
                if (previous < 0) return seek_failure(file, previous);
                const i64 granule = ogg_page_granulepos(&page);
                if (granule > -1 || !ogg_page_continued(&page)) return ov_raw_seek(file, previous);
                store_pair(&file->offset, static_cast<i64>(previous));
            }
        }
        if (result < 0) return seek_failure(file, result);
        const i64 granule = read_pair(&packet.granule_position);
        if (granule != -1) {
            store_pair(&file->pcm_offset, add64(granule, pcm_base));
            if (read_pair(&file->pcm_offset) <= position && position <= ov_pcm_total(file, -1)) return 0;
            return seek_failure(file, -129);
        }
        ogg_stream_packetout(&file->stream, nullptr);
    }
}

// 10002580..100027d8; codec setup is captured even when page seeking fails.
extern "C" i32 NR_VF_CDECL ov_pcm_seek(VorbisFile* file, i64 position) {
    const i32 result = ov_pcm_seek_page(file, position);
#if defined(_WIN32) && !defined(_WIN64)
    auto* setup = reinterpret_cast<const volatile i32*>(
        static_cast<std::uintptr_t>(words(offset(file->info, 28))[0]));
#else
    auto* setup = reinterpret_cast<const volatile long*>(file->info->codec_setup);
#endif
    if (result < 0) return result;
    i32 last_block = 0;
    OggPacket packet;
    OggPage page;
    for (;;) {
        const i32 peek = ogg_stream_packetpeek(&file->stream, &packet);
        if (peek > 0) {
#if defined(_WIN32) && !defined(_WIN64)
            auto* info = reinterpret_cast<VorbisInfo*>(offset(file->info, multiply(file->current_link, 32)));
            const i32 block = vorbis_packet_blocksize(info, &packet);
#else
            auto* info = &file->info[file->current_link];
            const i32 block = static_cast<i32>(vorbis_packet_blocksize(info, &packet));
#endif
            if (last_block != 0) advance_pcm(file, static_cast<i64>(add(last_block, block) >> 2));
            const i32 half_window = add(static_cast<i32>(setup[1]), block) >> 2;
            if (add64(read_pair(&file->pcm_offset), static_cast<i64>(half_window)) >= position) break;
            ogg_stream_packetout(&file->stream, nullptr);
            const i64 granule = read_pair(&packet.granule_position);
            if (granule >= 0) {
                store_pair(&file->pcm_offset, granule);
                i32 remaining = file->current_link;
                const i64* length = file->pcm_lengths;
                while (remaining > 0) {
                    const i64 amount = read_pair(length);
                    advance_pcm(file, amount);
                    length = reinterpret_cast<const i64*>(offset(length, 8));
                    remaining = sub(remaining, 1);
                }
            }
            last_block = block;
            continue;
        }
        if (peek < 0 && peek != -3) break;
        if (get_next_page_100013a0(file, &page, -1) < 0) break;
        const i32 serial = ogg_page_serialno(&page);
        if (file->current_serial != serial) decode_clear_10002160(file);
        if (file->ready_state < 3) {
            const i32 new_serial = ogg_page_serialno(&page);
            const i32 links = file->links;
            i32 link = 0;
            file->current_serial = new_serial;
            while (link < links) {
                if (*reinterpret_cast<const volatile i32*>(offset(file->serial_numbers, multiply(link, 4))) == new_serial) break;
                link = add(link, 1);
            }
            if (link == links) return -137;
            file->current_link = link;
            ogg_stream_init(&file->stream, new_serial);
            ogg_stream_reset(&file->stream);
            file->ready_state = 3;
            last_block = 0;
        }
        ogg_stream_pagein(&file->stream, &page);
    }
    make_decode_ready_100027e0(file);
    while (read_pair(&file->pcm_offset) < position) {
        // Only the low word is used to choose the read count, even for 64-bit gaps.
        const i32 gap = sub(static_cast<i32>(position), static_cast<i32>(words(&file->pcm_offset)[0]));
        float** pcm;
        i32 samples = vorbis_synthesis_pcmout(&file->dsp, &pcm);
        if (samples > gap) samples = gap;
        vorbis_synthesis_read(&file->dsp, samples);
        advance_pcm(file, static_cast<i64>(samples));
        if (samples < gap && process_packet_10002830(file, 1) <= 0) {
            const i64 total = ov_pcm_total(file, -1);
            store_pair(&file->pcm_offset, total);
        }
    }
    return 0;
}

// 10002ab0..10002b9f; FSTP qword snapshots separate recursive time totals.
extern "C" i32 NR_VF_CDECL ov_time_seek(VorbisFile* file, double seconds) {
    i64 pcm_base = ov_pcm_total(file, -1);
    volatile double time_base = static_cast<double>(ov_time_total(file, -1));
    if (file->ready_state < 2) return -131;
    if (!file->seekable) return -138;
    if (!(seconds >= 0.0) || seconds > time_base) return -131;
    i32 link = sub(file->links, 1);
    for (; link >= 0; link = sub(link, 1)) {
        pcm_base = sub64(pcm_base, read_index(file->pcm_lengths, link));
        const Extended duration = ov_time_total(file, link);
        time_base = static_cast<double>(static_cast<Extended>(time_base) - duration);
        // Native C0 also continues on unordered comparisons.
        if (seconds >= time_base) break;
    }
#if defined(_WIN32) && !defined(_WIN64)
    const i32 rate = *reinterpret_cast<const volatile i32*>(offset(file->info, add(multiply(link, 32), 8)));
#else
    const i32 rate = static_cast<i32>(file->info[link].rate);
#endif
    const Extended delta = static_cast<Extended>(seconds) - static_cast<Extended>(time_base);
    const Extended samples = delta * static_cast<Extended>(rate);
    const i64 position = truncate_extended_10003300(samples + static_cast<Extended>(pcm_base));
    return ov_pcm_seek(file, position);
}

// 10002ba0..10002c8f; identical arithmetic, but dispatches to the page seek.
extern "C" i32 NR_VF_CDECL ov_time_seek_page(VorbisFile* file, double seconds) {
    i64 pcm_base = ov_pcm_total(file, -1);
    volatile double time_base = static_cast<double>(ov_time_total(file, -1));
    if (file->ready_state < 2) return -131;
    if (!file->seekable) return -138;
    if (!(seconds >= 0.0) || seconds > time_base) return -131;
    i32 link = sub(file->links, 1);
    for (; link >= 0; link = sub(link, 1)) {
        pcm_base = sub64(pcm_base, read_index(file->pcm_lengths, link));
        const Extended duration = ov_time_total(file, link);
        time_base = static_cast<double>(static_cast<Extended>(time_base) - duration);
        if (seconds >= time_base) break;
    }
#if defined(_WIN32) && !defined(_WIN64)
    const i32 rate = *reinterpret_cast<const volatile i32*>(offset(file->info, add(multiply(link, 32), 8)));
#else
    const i32 rate = static_cast<i32>(file->info[link].rate);
#endif
    const Extended delta = static_cast<Extended>(seconds) - static_cast<Extended>(time_base);
    const Extended samples = delta * static_cast<Extended>(rate);
    const i64 position = truncate_extended_10003300(samples + static_cast<Extended>(pcm_base));
    return ov_pcm_seek_page(file, position);
}
