#include "rts_ring.h"
#include <cstdio>
#include <cstring>
#include <limits>

namespace nr2003::network {

bool check_rts_ring() {
    const auto fail = [](const char* operation) {
        std::fprintf(stderr, "RTS ring: %s failed\n", operation);
        return false;
    };
    struct GuardedStorage {
        unsigned char before;
        char bytes[15];
        unsigned char after;
    } storage{0xA5, {}, 0x5A};
    RtsRingDescriptor ring;
    std::memset(&ring, 0xA5, sizeof(ring));
    ringbufInit(&ring, 5, 3, storage.bytes);
    if (ring.head || ring.tail || ring.capacity != 5 || ring.item_size != 3 || ring.storage != storage.bytes)
        return fail("complete initializer fields");
    if (ringbufUsed(&ring) || ringbufAvail(&ring) != 4 || ringbufTail(&ring) || ringbufHead(&ring) != storage.bytes)
        return fail("empty ring and reserved slot");
    const char first[] = "ABCDEFGHI";
    ringbufWrite(&ring, 3, first);
    if (ring.head != 3 || ringbufUsed(&ring) != 3 || ringbufAvail(&ring) != 1 ||
        ringbufTail(&ring) != storage.bytes || ringbufHead(&ring) != storage.bytes + 9)
        return fail("three-item write");
    char prefix[6];
    ringbufRead(prefix, 2, &ring);
    if (std::memcmp(prefix, "ABCDEF", 6) || ring.tail != 2 || ringbufUsed(&ring) != 1 ||
        ringbufAvail(&ring) != 3 || ringbufTail(&ring) != storage.bytes + 6)
        return fail("output-first two-item read");
    const char second[] = "JKLMNOPQR";
    ringbufWrite(&ring, 3, second);
    if (ring.head != 1 || ringbufUsed(&ring) != 4 || ringbufAvail(&ring) || ringbufHead(&ring) ||
        std::memcmp(storage.bytes, "PQRDEFGHIJKLMNO", 15))
        return fail("wrapped full-capacity write");
    char suffix[12];
    ringbufRead(suffix, 4, &ring);
    if (std::memcmp(suffix, "GHIJKLMNOPQR", 12) || ring.tail != 1 || ringbufUsed(&ring) || ringbufTail(&ring))
        return fail("wrapped four-item read");
    ringbufAdvanceTail(&ring, 12);
    if (ring.tail != 3) return fail("repeated positive wrap");
    ringbufAdvanceTail(&ring, -4);
    if (ring.tail != -1) return fail("negative index remains negative");
    ringbufInit(&ring, 0, 3, storage.bytes);
    ringbufAdvanceTail(&ring, 7);
    if (ring.tail != 7) return fail("nonpositive capacity skips wrap");
    ringbufRead(nullptr, 0, nullptr);
    ringbufWrite(nullptr, -1, nullptr);
    ring_copy_memory_10012e50(nullptr, nullptr, 0, nullptr, nullptr, 0, 0);
    if (storage.before != 0xA5 || storage.after != 0x5A) return fail("storage guards");
    RtsRingDescriptor write_alias;
    ringbufInit(&write_alias, 5, 4, &write_alias);
    const std::int32_t replacement[] = {6, 0, 2};
    ringbufWrite(&write_alias, 3, replacement);
    if (write_alias.head != 4 || write_alias.tail || write_alias.capacity != 2 ||
        write_alias.item_size != 4 || write_alias.storage != &write_alias)
        return fail("write reloads copied head but retains original capacity");
    RtsRingDescriptor read_alias;
    std::int32_t alias_storage[5]{};
    ringbufInit(&read_alias, 5, 4, alias_storage);
    const std::int32_t read_replacement[] = {7, 2};
    ringbufWrite(&read_alias, 2, read_replacement);
    ringbufRead(&read_alias.tail, 2, &read_alias);
    if (read_alias.head != 2 || read_alias.tail != 4 || read_alias.capacity != 2 ||
        read_alias.item_size != 4 || read_alias.storage != alias_storage)
        return fail("read reloads copied tail but retains original capacity");
    const auto low = std::numeric_limits<std::int32_t>::min();
    const auto high = std::numeric_limits<std::int32_t>::max();
    const std::int32_t cases[][5] = {
        {0, 0, 5, 0, 4}, {4, 1, 5, 3, 1}, {1, 4, 5, 2, 2},
        {high, low, 5, -1, 5}, {low, high, 5, 6, -2}
    };
    for (const auto& value : cases)
        if (ring_used_indices_10012df0(value[0], value[1], value[2]) != value[3] ||
            ring_available_indices_10012e30(value[0], value[1], value[2]) != value[4])
            return fail("signed comparison and wrapping arithmetic");
    char source[] = "abcdefg";
    char destination[] = ".......";
    ring_copy_memory_10012e50(destination + 5, destination, 7, source + 3, source, 7, 7);
    if (std::memcmp(destination, "fgabcde", 7)) return fail("independent source and destination wraps");
    alignas(4) char overlap[12] = "ABCDEFGHIJK";
    ring_copy_memory_10012e50(overlap + 1, overlap + 1, 7, overlap, overlap, 7, 7);
    const char expected[] = {'A', 'A', 'B', 'C', 'D', 'D', 'D', 'D', 'I', 'J', 'K', 0};
    if (std::memcmp(overlap, expected, sizeof(overlap))) return fail("forward DWORD then byte overlap order");
    return true;
}

}
