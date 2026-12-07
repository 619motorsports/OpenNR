#include "ogg_native.h"

namespace {
using i32 = std::int32_t;
using u32 = std::uint32_t;
using u8 = std::uint8_t;

inline i32 add(i32 a, i32 b) { return static_cast<i32>(static_cast<u32>(a) + static_cast<u32>(b)); }
inline i32 sub(i32 a, i32 b) { return static_cast<i32>(static_cast<u32>(a) - static_cast<u32>(b)); }
inline u8* offset(void* p, i32 n) {
    return reinterpret_cast<u8*>(
        reinterpret_cast<std::uintptr_t>(p) +
        static_cast<std::uintptr_t>(static_cast<std::ptrdiff_t>(n)));
}
inline volatile u32* words(void* p) { return reinterpret_cast<volatile u32*>(p); }
inline const volatile u32* words(const void* p) { return reinterpret_cast<const volatile u32*>(p); }
inline void clear_words(void* p, u32 n) {
    auto* d = words(p);
    while (n--) *d++ = 0;
}
// 10001896/100018A4 and 10002197/100021A1: forward DWORDs, then bytes.
inline void copy_forward(void* to, const void* from, u32 size) {
    auto* d = words(to);
    auto* s = words(from);
    u32 count = size >> 2;
    while (count--) *d++ = *s++;
    auto* db = reinterpret_cast<volatile u8*>(d);
    auto* sb = reinterpret_cast<const volatile u8*>(s);
    count = size & 3;
    while (count--) *db++ = *sb++;
}
inline void copy_pair(void* to, const void* from) {
    words(to)[0] = words(from)[0];
    words(to)[1] = words(from)[1];
}
inline void increment_packet(OggStreamState* s) {
    u32 previous = words(&s->packet_number)[0];
    words(&s->packet_number)[0] = previous + 1;
    words(&s->packet_number)[1] = words(&s->packet_number)[1] + (previous == 0xffffffffu);
}

// Native 10001980: capacity changes before realloc, including failure.
void grow_body_10001980(OggStreamState* s, i32 amount) {
    if (s->body_storage <= add(s->body_fill, amount)) {
        s->body_storage = add(add(s->body_storage, 1024), amount);
        s->body_data = static_cast<u8*>(ogg_native::realloc(s->body_data, static_cast<u32>(s->body_storage)));
    }
}

// Native 100019B0: lacing realloc precedes granule realloc.
void grow_lacing_100019b0(OggStreamState* s, i32 amount) {
    if (s->lacing_storage <= add(s->lacing_fill, amount)) {
        s->lacing_storage = add(add(s->lacing_storage, 32), amount);
        s->lacing_values = static_cast<i32*>(ogg_native::realloc(s->lacing_values, static_cast<u32>(s->lacing_storage) << 2));
        s->granule_values = static_cast<std::int64_t*>(ogg_native::realloc(s->granule_values, static_cast<u32>(s->lacing_storage) << 3));
    }
}

// Native 10002310: a hole advances even when called through packetpeek.
i32 packet_extract_10002310(OggStreamState* s, OggPacket* p, i32 advance) {
    i32 index = s->lacing_returned;
    if (s->lacing_packet <= index) return 0;
    const u32 first = static_cast<u32>(s->lacing_values[index]);
    if (first & 0x400) {
        const u32 previous = words(&s->packet_number)[0];
        words(&s->packet_number)[0] = previous + 1;
        const u32 high = words(&s->packet_number)[1] + (previous == 0xffffffffu);
        s->lacing_returned = add(index, 1);
        words(&s->packet_number)[1] = high;
        return -1;
    }
    if (!p && !advance) return 1;
    u32 bytes = first & 255;
    u32 part = bytes;
    i32 eos = static_cast<i32>(first & 0x200);
    while (part == 255) {
        index = add(index, 1);
        const u32 value = static_cast<u32>(s->lacing_values[index]);
        part = value & 255;
        if (value & 0x200) eos = 0x200;
        bytes += part;
    }
    if (p) {
        p->end_stream = eos;
        p->begin_stream = static_cast<i32>(first & 0x100);
        p->packet = offset(s->body_data, s->body_returned);
        copy_pair(&p->packet_number, &s->packet_number);
        words(&p->granule_position)[0] = words(&s->granule_values[index])[0];
        const u32 high = words(&s->granule_values[index])[1];
        p->bytes = static_cast<i32>(bytes);
        words(&p->granule_position)[1] = high;
    }
    if (advance) {
        const u32 previous = words(&s->packet_number)[0];
        s->body_returned = add(s->body_returned, static_cast<i32>(bytes));
        words(&s->packet_number)[0] = previous + 1;
        const u32 high = words(&s->packet_number)[1] + (previous == 0xffffffffu);
        s->lacing_returned = add(index, 1);
        words(&s->packet_number)[1] = high;
    }
    return 1;
}
}

extern "C" {
// Native 10001520..100016C7. Packet count deliberately counts zero laces only.
i32 NR_OGG_CDECL ogg_page_version(OggPage* p) { return p->header[4]; }
i32 NR_OGG_CDECL ogg_page_continued(OggPage* p) { return p->header[5] & 1; }
i32 NR_OGG_CDECL ogg_page_bos(OggPage* p) { return p->header[5] & 2; }
i32 NR_OGG_CDECL ogg_page_eos(OggPage* p) { return p->header[5] & 4; }
std::int64_t NR_OGG_CDECL ogg_page_granulepos(OggPage* p) {
    const volatile u8* h = p->header;
    u32 low = h[13], high = 0;
    for (i32 i = 12; i >= 6; --i) {
        high = (high << 8) | (low >> 24);
        low = (low << 8) | h[i];
    }
    return static_cast<std::int64_t>((static_cast<std::uint64_t>(high) << 32) | low);
}
i32 NR_OGG_CDECL ogg_page_serialno(OggPage* p) {
    const volatile u8* h = p->header;
    u32 value = static_cast<u32>(h[17]) << 8;
    const u32 middle = h[15];
    value |= h[16];
    value = (value << 8) | middle;
    return static_cast<i32>((value << 8) | h[14]);
}
i32 NR_OGG_CDECL ogg_page_pageno(OggPage* p) {
    const volatile u8* h = p->header;
    u32 value = static_cast<u32>(h[21]) << 8;
    const u32 middle = h[19];
    value |= h[20];
    value = (value << 8) | middle;
    return static_cast<i32>((value << 8) | h[18]);
}
i32 NR_OGG_CDECL ogg_page_packets(OggPage* p) {
    i32 count = 0;
    const i32 segments = p->header[26];
    for (i32 i = 0; i < segments; ++i) if (p->header[27 + i] == 0) ++count;
    return count;
}

// Native 100016D0..1000181C.
i32 NR_OGG_CDECL ogg_stream_init(OggStreamState* s, i32 serial) {
    if (!s) return -1;
#if defined(_WIN32) && !defined(_WIN64)
    clear_words(s, 90);
#else
    std::memset(s, 0, sizeof(*s));
#endif
    s->body_storage = 16384;
    s->body_data = static_cast<u8*>(ogg_native::malloc(16384));
    s->lacing_storage = 1024;
    s->lacing_values = static_cast<i32*>(ogg_native::malloc(4096));
    s->granule_values = static_cast<std::int64_t*>(ogg_native::malloc(static_cast<u32>(s->lacing_storage) << 3));
    ogg_native::initialize_crc_10001740();
    s->serial_number = serial;
    return 0;
}
i32 NR_OGG_CDECL ogg_stream_clear(OggStreamState* s) {
    if (s) {
        if (s->body_data) ogg_native::free(s->body_data);
        if (s->lacing_values) ogg_native::free(s->lacing_values);
        if (s->granule_values) ogg_native::free(s->granule_values);
#if defined(_WIN32) && !defined(_WIN64)
        clear_words(s, 90);
#else
        std::memset(s, 0, sizeof(*s));
#endif
    }
    return 0;
}
i32 NR_OGG_CDECL ogg_stream_destroy(OggStreamState* s) {
    if (s) { ogg_stream_clear(s); ogg_native::free(s); }
    return 0;
}

// Native 10001820: signed division, forward copies and word-ordered counters.
i32 NR_OGG_CDECL ogg_stream_packetin(OggStreamState* s, OggPacket* p) {
    const i32 quotient = p->bytes / 255;
    const i32 laces = add(quotient, 1);
    const i32 returned = s->body_returned;
    if (returned) {
        s->body_fill = sub(s->body_fill, returned);
        if (s->body_fill) ogg_native::memmove(s->body_data, offset(s->body_data, returned), static_cast<u32>(s->body_fill));
        s->body_returned = 0;
    }
    grow_body_10001980(s, p->bytes);
    grow_lacing_100019b0(s, laces);
    copy_forward(offset(s->body_data, s->body_fill), p->packet, static_cast<u32>(p->bytes));
    s->body_fill = add(s->body_fill, p->bytes);
    i32 i = 0;
    for (; i < quotient; ++i) {
        s->lacing_values[add(s->lacing_fill, i)] = 255;
        copy_pair(&s->granule_values[add(s->lacing_fill, i)], &s->granule_position);
    }
    s->lacing_values[add(s->lacing_fill, i)] = p->bytes % 255;
    copy_pair(&s->granule_values[add(s->lacing_fill, i)], &p->granule_position);
    copy_pair(&s->granule_position, &s->granule_values[add(s->lacing_fill, i)]);
    s->lacing_values[s->lacing_fill] |= 0x100;
    s->lacing_fill = add(s->lacing_fill, laces);
    increment_packet(s);
    if (p->end_stream) s->end_stream = 1;
    return 0;
}

// Native 10001A00: output page is mandatory once a page is emitted.
i32 NR_OGG_CDECL ogg_stream_flush(OggStreamState* s, OggPage* p) {
    i32 limit = s->lacing_fill;
    if (limit > 255) limit = 255;
    u32 low = words(s->granule_values)[0];
    u32 high = words(s->granule_values)[1];
    if (!limit) return 0;
    i32 count = 0;
    i32 accumulated = 0;
    if (!s->begin_stream) {
        low = high = 0;
        while (count < limit) {
            const u32 part = static_cast<u32>(s->lacing_values[count]) & 255;
            ++count;
            if (part < 255) break;
        }
    } else {
        while (count < limit) {
            if (accumulated > 4096) break;
            accumulated = add(accumulated, static_cast<i32>(static_cast<u32>(s->lacing_values[count]) & 255));
            high = words(&s->granule_values[count])[1];
            low = words(&s->granule_values[count])[0];
            ++count;
        }
    }
    volatile u8* h = s->header;
    h[4] = 0;
    h[5] = 0;
    words(s->header)[0] = ogg_native::capture_pattern_10004094;
    if (!(s->lacing_values[0] & 0x100)) h[5] = 1;
    if (!s->begin_stream) h[5] = h[5] | 2;
    if (s->end_stream && s->lacing_fill == count) h[5] = h[5] | 4;
    s->begin_stream = 1;
    for (i32 i = 6; i < 14; ++i) {
        h[i] = static_cast<u8>(low);
        low = (low >> 8) | (high << 24);
        high = static_cast<u32>(static_cast<i32>(high) >> 8);
    }
    i32 value = s->serial_number;
    for (i32 i = 14; i < 18; ++i) { h[i] = static_cast<u8>(value); value >>= 8; }
    if (s->page_number == -1) s->page_number = 0;
    value = s->page_number;
    s->page_number = add(value, 1);
    for (i32 i = 18; i < 22; ++i) { h[i] = static_cast<u8>(value); value >>= 8; }
    h[22] = 0; h[23] = 0; h[24] = 0; h[25] = 0;
    h[26] = static_cast<u8>(count);
    i32 body_bytes = 0;
    for (i32 i = 0; i < count; ++i) {
        const u8 part = *reinterpret_cast<volatile u8*>(&s->lacing_values[i]);
        h[27 + i] = part;
        body_bytes = add(body_bytes, part);
    }
    p->header = s->header;
    s->header_fill = add(count, 27);
    p->header_bytes = add(count, 27);
    p->body_bytes = body_bytes;
    p->body = offset(s->body_data, s->body_returned);
    s->lacing_fill = sub(s->lacing_fill, count);
    ogg_native::memmove(s->lacing_values, offset(s->lacing_values, static_cast<i32>(static_cast<u32>(count) << 2)), static_cast<u32>(s->lacing_fill) << 2);
    ogg_native::memmove(s->granule_values, offset(s->granule_values, static_cast<i32>(static_cast<u32>(count) << 3)), static_cast<u32>(s->lacing_fill) << 3);
    s->body_returned = add(s->body_returned, body_bytes);
    ogg_native::checksum_page_10001c00(p);
    return 1;
}
i32 NR_OGG_CDECL ogg_stream_pageout(OggStreamState* s, OggPage* p) {
    if ((s->end_stream && s->lacing_fill) || sub(s->body_fill, s->body_returned) > 4096 ||
        s->lacing_fill >= 255 || (s->lacing_fill && !s->begin_stream)) return ogg_stream_flush(s, p);
    return 0;
}
i32 NR_OGG_CDECL ogg_stream_eos(OggStreamState* s) { return s->end_stream; }

// Native 10001CF0..10001DFD.
i32 NR_OGG_CDECL ogg_sync_init(OggSyncState* s) {
    if (s) {
#if defined(_WIN32) && !defined(_WIN64)
        clear_words(s, 7);
#else
        std::memset(s, 0, sizeof(*s));
#endif
        ogg_native::initialize_crc_10001740();
    }
    return 0;
}
i32 NR_OGG_CDECL ogg_sync_clear(OggSyncState* s) {
    if (s) { if (s->data) ogg_native::free(s->data); ogg_sync_init(s); }
    return 0;
}
i32 NR_OGG_CDECL ogg_sync_destroy(OggSyncState* s) {
    if (s) { ogg_sync_clear(s); ogg_native::free(s); }
    return 0;
}
u8* NR_OGG_CDECL ogg_sync_buffer(OggSyncState* s, i32 amount) {
    const i32 returned = s->returned;
    if (returned) {
        s->fill = sub(s->fill, returned);
        if (s->fill > 0) ogg_native::memmove(s->data, offset(s->data, returned), static_cast<u32>(s->fill));
        s->returned = 0;
    }
    if (sub(s->storage, s->fill) < amount) {
        const i32 size = add(add(s->fill, 4096), amount);
        void* data;
        if (s->data) data = ogg_native::realloc(s->data, static_cast<u32>(size));
        else data = ogg_native::malloc(static_cast<u32>(size));
        s->storage = size;
        s->data = static_cast<u8*>(data);
    }
    return offset(s->data, s->fill);
}
i32 NR_OGG_CDECL ogg_sync_wrote(OggSyncState* s, i32 amount) {
    const i32 fill = add(s->fill, amount);
    if (s->storage < fill) return -1;
    s->fill = fill;
    return 0;
}

// Native 10001E00: save/zero/check/restore only on checksum mismatch.
i32 NR_OGG_CDECL ogg_sync_pageseek(OggSyncState* s, OggPage* p) {
    u8* page = offset(s->data, s->returned);
    const i32 bytes = sub(s->fill, s->returned);
    bool bad = false;
    if (!s->header_bytes) {
        if (bytes < 27) return 0;
        if (words(page)[0] != ogg_native::capture_pattern_10004094) bad = true;
        else {
            const i32 header_bytes = page[26] + 27;
            if (bytes < header_bytes) return 0;
            for (i32 i = 0; i < page[26]; ++i) s->body_bytes = add(s->body_bytes, page[27 + i]);
            s->header_bytes = header_bytes;
        }
    }
    if (!bad) {
        if (bytes < add(s->header_bytes, s->body_bytes)) return 0;
        const u32 saved = words(page + 22)[0];
        words(page + 22)[0] = 0;
        OggPage check;
        check.header_bytes = s->header_bytes;
        check.header = page;
        check.body = offset(page, s->header_bytes);
        check.body_bytes = s->body_bytes;
        ogg_native::checksum_page_10001c00(&check);
        if (saved == words(page + 22)[0]) {
            if (p) {
                p->header = offset(s->data, s->returned);
                p->header_bytes = s->header_bytes;
                p->body = offset(p->header, s->header_bytes);
                p->body_bytes = s->body_bytes;
            }
            const i32 size = add(s->header_bytes, s->body_bytes);
            s->unsynced = 0;
            s->returned = add(s->returned, size);
            s->header_bytes = 0;
            s->body_bytes = 0;
            return size;
        }
        words(page + 22)[0] = saved;
    }
    s->header_bytes = 0;
    s->body_bytes = 0;
    auto* next = static_cast<u8*>(ogg_native::memchr(offset(page, 1), 0x4f, static_cast<u32>(sub(bytes, 1))));
    if (!next) next = offset(s->data, s->fill);
    s->returned = static_cast<i32>(reinterpret_cast<std::uintptr_t>(next) - reinterpret_cast<std::uintptr_t>(s->data));
    return static_cast<i32>(reinterpret_cast<std::uintptr_t>(page) - reinterpret_cast<std::uintptr_t>(next));
}
i32 NR_OGG_CDECL ogg_sync_pageout(OggSyncState* s, OggPage* p) {
    for (;;) {
        const i32 result = ogg_sync_pageseek(s, p);
        if (result > 0) return 1;
        if (!result) return 0;
        if (!s->unsynced) { s->unsynced = 1; return -1; }
    }
}

// Native 10001F90: compact consumed input before serial/version rejection.
i32 NR_OGG_CDECL ogg_stream_pagein(OggStreamState* s, OggPage* p) {
    i32 segment = 0;
    u8* header = p->header;
    u8* body = p->body;
    i32 body_bytes = p->body_bytes;
    const i32 version = ogg_page_version(p);
    const i32 continued = ogg_page_continued(p);
    i32 bos = ogg_page_bos(p);
    const i32 eos = ogg_page_eos(p);
    const std::int64_t granule = ogg_page_granulepos(p);
    const i32 serial = ogg_page_serialno(p);
    const i32 page_number = ogg_page_pageno(p);
    const i32 segments = header[26];
    const i32 returned = s->body_returned;
    const i32 lacing_returned = s->lacing_returned;
    if (returned) {
        s->body_fill = sub(s->body_fill, returned);
        if (s->body_fill) ogg_native::memmove(s->body_data, offset(s->body_data, returned), static_cast<u32>(s->body_fill));
        s->body_returned = 0;
    }
    if (lacing_returned) {
        if (s->lacing_fill != lacing_returned) {
            ogg_native::memmove(s->lacing_values, offset(s->lacing_values, static_cast<i32>(static_cast<u32>(lacing_returned) << 2)), static_cast<u32>(sub(s->lacing_fill, lacing_returned)) << 2);
            ogg_native::memmove(s->granule_values, offset(s->granule_values, static_cast<i32>(static_cast<u32>(lacing_returned) << 3)), static_cast<u32>(sub(s->lacing_fill, lacing_returned)) << 3);
        }
        s->lacing_fill = sub(s->lacing_fill, lacing_returned);
        s->lacing_packet = sub(s->lacing_packet, lacing_returned);
        s->lacing_returned = 0;
    }
    if (serial != s->serial_number) return -1;
    if (version > 0) return -1;
    grow_lacing_100019b0(s, segments + 1);
    if (page_number != s->page_number) {
        const i32 complete = s->lacing_packet;
        for (i32 i = complete; i < s->lacing_fill; ++i)
            s->body_fill = sub(s->body_fill, static_cast<i32>(static_cast<u32>(s->lacing_values[i]) & 255));
        s->lacing_fill = complete;
        if (s->page_number != -1) {
            s->lacing_values[complete] = 0x400;
            s->lacing_fill = add(s->lacing_fill, 1);
            s->lacing_packet = add(s->lacing_packet, 1);
        }
        if (continued) {
            bos = 0;
            while (segment < segments) {
                const i32 part = header[27 + segment];
                body = offset(body, part);
                body_bytes = sub(body_bytes, part);
                ++segment;
                if (part < 255) break;
            }
        }
    }
    if (body_bytes) {
        grow_body_10001980(s, body_bytes);
        copy_forward(offset(s->body_data, s->body_fill), body, static_cast<u32>(body_bytes));
        s->body_fill = add(s->body_fill, body_bytes);
    }
    i32 last = -1;
    while (segment < segments) {
        const i32 part = header[27 + segment];
        s->lacing_values[s->lacing_fill] = part;
        words(&s->granule_values[s->lacing_fill])[0] = 0xffffffffu;
        words(&s->granule_values[s->lacing_fill])[1] = 0xffffffffu;
        if (bos) { bos = 0; s->lacing_values[s->lacing_fill] |= 0x100; }
        if (part < 255) last = s->lacing_fill;
        s->lacing_fill = add(s->lacing_fill, 1);
        ++segment;
        if (part < 255) s->lacing_packet = s->lacing_fill;
    }
    if (last != -1) copy_pair(&s->granule_values[last], &granule);
    if (eos) {
        s->end_stream = 1;
        if (s->lacing_fill > 0) s->lacing_values[s->lacing_fill - 1] |= 0x200;
    }
    s->page_number = add(page_number, 1);
    return 0;
}
i32 NR_OGG_CDECL ogg_sync_reset(OggSyncState* s) {
#if defined(_WIN32) && !defined(_WIN64)
    words(s)[2] = 0;
    words(s)[3] = 0;
    words(s)[4] = 0;
    words(s)[5] = 0;
    words(s)[6] = 0;
#else
    s->fill = 0;
    s->returned = 0;
    s->unsynced = 0;
    s->header_bytes = 0;
    s->body_bytes = 0;
#endif
    return 0;
}
i32 NR_OGG_CDECL ogg_stream_reset(OggStreamState* s) {
#if defined(_WIN32) && !defined(_WIN64)
    words(&s->packet_number)[0] = 0;
    words(&s->granule_position)[0] = 0;
    words(s)[2] = 0;
    words(s)[3] = 0;
    words(s)[7] = 0;
    words(s)[8] = 0;
    words(s)[9] = 0;
    words(s)[81] = 0;
    words(s)[82] = 0;
    words(s)[83] = 0;
    words(s)[85] = 0xffffffffu;
    words(&s->packet_number)[1] = 0;
    words(&s->granule_position)[1] = 0;
#else
    s->body_fill = 0;
    s->body_returned = 0;
    s->lacing_fill = 0;
    s->lacing_packet = 0;
    s->lacing_returned = 0;
    s->header_fill = 0;
    s->end_stream = 0;
    s->begin_stream = 0;
    s->page_number = -1;
    s->packet_number = 0;
    s->granule_position = 0;
#endif
    return 0;
}
i32 NR_OGG_CDECL ogg_stream_packetout(OggStreamState* s, OggPacket* p) { return packet_extract_10002310(s, p, 1); }
i32 NR_OGG_CDECL ogg_stream_packetpeek(OggStreamState* s, OggPacket* p) { return packet_extract_10002310(s, p, 0); }
}
