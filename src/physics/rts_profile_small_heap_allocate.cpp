#include "rts_ptr32_compat.h"
#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {

// RTS 1001D1F8..1001D500, 777 bytes. The size home becomes an entry pointer and BYTE snapshot.
#pragma runtime_checks("", off)
#pragma optimize("", off)
__declspec(noinline) void* __cdecl rts_profile_small_heap_allocate_1001d1f8(std::uint32_t) {
    using Word = std::uint32_t;
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word count = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_count_1005923c);
    const Word entries = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_entries_10059240);
    const Word end = entries + count * 20u;
    const Word requested = home[0];
    const Word allocation_size = (requested + 23u) & 0xfffffff0u;
    const Word first_bin = static_cast<Word>(static_cast<std::int32_t>(allocation_size) >> 4) - 1u;
    const Word low_mask = static_cast<std::int32_t>(first_bin) < 32 ? 0xffffffffu >> (first_bin & 31u) : 0u;
    const Word high_mask = static_cast<std::int32_t>(first_bin) < 32 ? 0xffffffffu : 0xffffffffu >> ((first_bin - 32u) & 31u);
    const Word cursor = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_cursor_10059230);
    Word entry = cursor;
    home[0] = entry;
    while (entry < end) {
        const Word high = *reinterpret_cast<const volatile Word*>(entry + 4u);
        const Word low = *reinterpret_cast<const volatile Word*>(entry);
        if (((high & high_mask) | (low & low_mask)) != 0) break;
        entry += 20u;
        home[0] = entry;
    }
    bool commit = false;
    if (entry == end) {
        entry = entries;
        for (;;) {
            home[0] = entry;
            if (entry >= cursor) break;
            const Word high = *reinterpret_cast<const volatile Word*>(entry + 4u);
            const Word low = *reinterpret_cast<const volatile Word*>(entry);
            if (((high & high_mask) | (low & low_mask)) != 0) break;
            entry += 20u;
        }
        if (entry == cursor) {
            while (entry < end) {
                if (*reinterpret_cast<const volatile Word*>(entry + 8u) != 0) break;
                entry += 20u;
                home[0] = entry;
            }
            if (entry == end) {
                entry = entries;
                for (;;) {
                    home[0] = entry;
                    if (entry >= cursor) break;
                    if (*reinterpret_cast<const volatile Word*>(entry + 8u) != 0) break;
                    entry += 20u;
                }
                if (entry == cursor) {
                    entry = nr::physics::rts_ptr_to_u32(rts_profile_create_small_region_1001d501());
                    home[0] = entry;
                    if (entry == 0) return nullptr;
                }
            }
            commit = true;
        }
    }
    if (commit) {
        const Word group = static_cast<Word>(rts_profile_commit_small_group_1001d5b2(reinterpret_cast<void*>(entry)));
        const Word first_heap = *reinterpret_cast<const volatile Word*>(entry + 16u);
        *reinterpret_cast<volatile Word*>(first_heap) = group;
        const Word second_heap = *reinterpret_cast<const volatile Word*>(entry + 16u);
        if (*reinterpret_cast<const volatile Word*>(second_heap) == 0xffffffffu) return nullptr;
    }
    *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_cursor_10059230) = entry;
    const Word heap = *reinterpret_cast<const volatile Word*>(entry + 16u);
    Word group = *reinterpret_cast<const volatile Word*>(heap);
    bool cached = false;
    if (group != 0xffffffffu) {
        const Word high = *reinterpret_cast<const volatile Word*>(heap + group * 4u + 196u);
        const Word low = *reinterpret_cast<const volatile Word*>(heap + group * 4u + 68u);
        cached = ((high & high_mask) | (low & low_mask)) != 0;
    }
    if (!cached) {
        Word high = *reinterpret_cast<const volatile Word*>(heap + 196u);
        Word low = *reinterpret_cast<const volatile Word*>(heap + 68u);
        group = 0;
        Word current = heap + 68u;
        while (((high & high_mask) | (low & low_mask)) == 0) {
            high = *reinterpret_cast<const volatile Word*>(current + 132u);
            ++group;
            current += 4u;
            low = *reinterpret_cast<const volatile Word*>(current);
        }
    }
    const Word bins = heap + group * 516u + 324u;
    Word bin = 0;
    Word bitmap = *reinterpret_cast<const volatile Word*>(heap + group * 4u + 68u) & low_mask;
    if (bitmap == 0) {
        bitmap = *reinterpret_cast<const volatile Word*>(heap + group * 4u + 196u) & high_mask;
        bin = 32;
    }
    while (static_cast<std::int32_t>(bitmap) >= 0) {
        bitmap <<= 1;
        ++bin;
    }
    const Word block = *reinterpret_cast<const volatile Word*>(bins + bin * 8u + 4u);
    const Word remainder = *reinterpret_cast<const volatile Word*>(block) - allocation_size;
    Word remainder_bin = static_cast<Word>(static_cast<std::int32_t>(remainder) >> 4) - 1u;
    if (static_cast<std::int32_t>(remainder_bin) > 63) remainder_bin = 63;
    if (remainder_bin != bin) {
        const Word before = *reinterpret_cast<const volatile Word*>(block + 4u);
        const Word after = *reinterpret_cast<const volatile Word*>(block + 8u);
        if (before == after) {
            const Word bit = ~(0x80000000u >> ((bin < 32 ? bin : bin - 32u) & 31u));
            const Word map = heap + group * 4u + (static_cast<std::int32_t>(bin) < 32 ? 68u : 196u);
            *reinterpret_cast<volatile Word*>(map) &= bit;
            const auto previous = *reinterpret_cast<const volatile std::uint8_t*>(heap + bin + 4u);
            const auto next = static_cast<std::uint8_t>(previous - 1u);
            *reinterpret_cast<volatile std::uint8_t*>(heap + bin + 4u) = next;
            entry = home[0];
            if (next == 0) {
                *reinterpret_cast<volatile Word*>(entry + (static_cast<std::int32_t>(bin) < 32 ? 0u : 4u)) &= bit;
            }
        }
        const Word following = *reinterpret_cast<const volatile Word*>(block + 8u);
        const Word preceding = *reinterpret_cast<const volatile Word*>(block + 4u);
        *reinterpret_cast<volatile Word*>(following + 4u) = preceding;
        const Word next_preceding = *reinterpret_cast<const volatile Word*>(block + 4u);
        const Word next_following = *reinterpret_cast<const volatile Word*>(block + 8u);
        *reinterpret_cast<volatile Word*>(next_preceding + 8u) = next_following;
        if (remainder != 0) {
            const Word head = bins + remainder_bin * 8u;
            const Word first = *reinterpret_cast<const volatile Word*>(head + 4u);
            *reinterpret_cast<volatile Word*>(block + 4u) = first;
            *reinterpret_cast<volatile Word*>(block + 8u) = head;
            *reinterpret_cast<volatile Word*>(head + 4u) = block;
            const Word inserted_next = *reinterpret_cast<const volatile Word*>(block + 4u);
            *reinterpret_cast<volatile Word*>(inserted_next + 8u) = block;
            const Word inserted_first = *reinterpret_cast<const volatile Word*>(block + 4u);
            const Word inserted_last = *reinterpret_cast<const volatile Word*>(block + 8u);
            if (inserted_first == inserted_last) {
                const auto previous = *reinterpret_cast<const volatile std::uint8_t*>(heap + remainder_bin + 4u);
                auto* snapshot = reinterpret_cast<volatile std::uint8_t*>(home) + 3;
                *snapshot = previous;
                const bool was_zero = *snapshot == 0;
                *reinterpret_cast<volatile std::uint8_t*>(heap + remainder_bin + 4u) = static_cast<std::uint8_t>(previous + 1u);
                const Word bit = 0x80000000u >> ((static_cast<std::int32_t>(remainder_bin) < 32 ? remainder_bin : remainder_bin - 32u) & 31u);
                if (was_zero) {
                    *reinterpret_cast<volatile Word*>(entry + (static_cast<std::int32_t>(remainder_bin) < 32 ? 0u : 4u)) |= bit;
                }
                *reinterpret_cast<volatile Word*>(heap + group * 4u + (static_cast<std::int32_t>(remainder_bin) < 32 ? 68u : 196u)) |= bit;
            }
        }
    }
    if (remainder != 0) {
        *reinterpret_cast<volatile Word*>(block) = remainder;
        *reinterpret_cast<volatile Word*>(block + remainder - 4u) = remainder;
    }
    const Word allocated = block + remainder;
    *reinterpret_cast<volatile Word*>(allocated) = allocation_size + 1u;
    *reinterpret_cast<volatile Word*>(allocated + allocation_size - 4u) = allocation_size + 1u;
    const Word live = *reinterpret_cast<const volatile Word*>(bins);
    *reinterpret_cast<volatile Word*>(bins) = live + 1u;
    if (live == 0) {
        const Word unused = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_unused_10059238);
        if (entry == unused) {
            const Word unused_group = *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_group_1005922c);
            if (group == unused_group) *reinterpret_cast<volatile Word*>(&rts_profile_small_heap_unused_10059238) &= 0u;
        }
    }
    *reinterpret_cast<volatile Word*>(heap) = group;
    return reinterpret_cast<void*>(allocated + 4u);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
