#include "rts_public_compressed.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;
using implode_detail::address;

// rts.dll 10015F60, 179 bytes. Hash counts and offsets retain their native WORD wrapping.
__declspec(noinline) void __cdecl rts_implode_index_10015f60(void*, const void*, const void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* work = reinterpret_cast<void*>(words[0]);
    for (std::uint32_t i = 0; i < 0x1200; i += 4) field<std::uint32_t>(work, 0xdc8 + i) = 0;
    const void* first = reinterpret_cast<void*>(words[1]);
    const void* last = reinterpret_cast<void*>(words[2]);
    auto* cursor = const_cast<void*>(first);
    do {
        auto* next = add(cursor, 1);
        const auto low = field<std::uint8_t>(cursor);
        const auto high = field<std::uint8_t>(next);
        const auto hash = high * 10u + low * 8u;
        ++field<std::uint16_t>(work, hash + 0xdc8);
        cursor = next;
    } while (address(last) > address(cursor));
    std::uint16_t total = 0;
    for (std::uint32_t i = 0; i < 0x1200; i += 2) {
        total = static_cast<std::uint16_t>(total + field<std::uint16_t>(work, 0xdc8 + i));
        field<std::uint16_t>(work, 0xdc8 + i) = total;
    }
    cursor = add(const_cast<void*>(last), 0xffffffffu);
    do {
        const auto high = field<std::uint8_t>(cursor, 1);
        const auto low = field<std::uint8_t>(cursor);
        const auto hash = low * 8u + high * 10u;
        const auto offset = static_cast<std::uint16_t>(address(cursor) - address(work) - 0x27cc);
        cursor = add(cursor, 0xffffffffu);
        const auto count = static_cast<std::uint16_t>(field<std::uint16_t>(work, hash + 0xdc8) - 1);
        field<std::uint16_t>(work, hash + 0xdc8) = count;
        field<std::uint16_t>(work, count * 2u + 0x49d0) = offset;
    } while (words[1] <= address(cursor));
}

namespace {
void extend_prefix(void* work, const void* text, std::int16_t& prefix, std::int16_t& position, std::uint32_t limit) {
    do {
        const auto left = field<std::uint8_t>(const_cast<void*>(text), static_cast<std::uint32_t>(static_cast<std::int32_t>(prefix)));
        const auto right = field<std::uint8_t>(const_cast<void*>(text), static_cast<std::uint32_t>(static_cast<std::int32_t>(position)));
        if (left != right) {
            prefix = field<std::int16_t>(work, static_cast<std::uint32_t>(static_cast<std::int32_t>(prefix) * 2) + 0x9bc);
            if (prefix != -1) continue;
        }
        position = static_cast<std::int16_t>(static_cast<std::uint16_t>(position) + 1);
        prefix = static_cast<std::int16_t>(static_cast<std::uint16_t>(prefix) + 1);
        field<std::int16_t>(work, static_cast<std::uint32_t>(static_cast<std::int32_t>(position) * 2) + 0x9bc) = prefix;
    } while (static_cast<std::int32_t>(position) < static_cast<std::int32_t>(limit));
}
}

// rts.dll 10015A60, 819 bytes. The long-match search retains signed WORD prefix links and unsigned pointer bounds.
std::uint32_t __cdecl rts_implode_match_10015a60(void* work, const void* input) {
    auto* text = const_cast<void*>(input);
    const auto first = field<std::uint8_t>(text);
    const auto second = field<std::uint8_t>(text, 1);
    const auto hash = second * 10u + first * 8u;
    const auto capacity = field<std::uint32_t>(work, 0x18);
    const auto minimum = address(text) - capacity - address(work) - 0x27cb;
    auto index = static_cast<std::uint32_t>(field<std::uint16_t>(work, hash + 0xdc8));
    auto offset = field<std::uint16_t>(work, index * 2 + 0x49d0);
    if (offset < minimum) {
        do {
            ++index;
            offset = field<std::uint16_t>(work, index * 2 + 0x49d0);
        } while (offset < minimum);
        field<std::uint16_t>(work, hash + 0xdc8) = static_cast<std::uint16_t>(index);
    }
    const auto last = address(text) - 1;
    auto candidate = add(work, static_cast<std::uint32_t>(field<std::uint16_t>(work, index * 2 + 0x49d0)) + 0x27cc);
    if (last <= address(candidate)) return 0;
    std::uint32_t best = 1;
    for (;;) {
        if (field<std::uint8_t>(candidate, best - 1) == field<std::uint8_t>(text, best - 1) &&
            field<std::uint8_t>(candidate) == field<std::uint8_t>(text)) {
            auto* probe = add(candidate, 1);
            auto* source = add(text, 1);
            std::uint32_t length = 2;
            do {
                const auto byte = field<std::uint8_t>(source, 1);
                probe = add(probe, 1);
                source = add(source, 1);
                if (field<std::uint8_t>(probe) != byte) break;
                ++length;
            } while (static_cast<std::int32_t>(length) < 0x204);
            if (static_cast<std::int32_t>(length) >= static_cast<std::int32_t>(best)) {
                field<std::uint32_t>(work) = address(text) - address(probe) + length - 1;
                best = length;
                if (static_cast<std::int32_t>(length) > 10) break;
            }
        }
        ++index;
        candidate = add(work, static_cast<std::uint32_t>(field<std::uint16_t>(work, index * 2 + 0x49d0)) + 0x27cc);
        if (last <= address(candidate)) return best < 2 ? 0 : best;
    }
    if (best == 0x204) {
        --field<std::uint32_t>(work);
        return best;
    }
    const auto next = field<std::uint16_t>(work, index * 2 + 0x49d2);
    if (address(add(work, next + 0x27ccu)) >= last) return best;
    std::int16_t prefix = 0;
    std::int16_t position = 1;
    field<std::uint16_t>(work, 0x9bc) = 0xffff;
    field<std::uint16_t>(work, 0x9be) = 0;
    extend_prefix(work, text, prefix, position, best);
    auto matched = best;
    auto* candidate_end = add(work, static_cast<std::uint32_t>(field<std::uint16_t>(work, index * 2 + 0x49d0)) + best + 0x27cc);
    for (;;) {
        auto common = static_cast<std::int32_t>(field<std::int16_t>(work, matched * 2 + 0x9bc));
        if (common == -1) common = 0;
        do {
            ++index;
            candidate = add(work, static_cast<std::uint32_t>(field<std::uint16_t>(work, index * 2 + 0x49d0)) + 0x27cc);
            if (address(candidate) >= last) return best;
        } while (address(add(candidate, static_cast<std::uint32_t>(common))) < address(candidate_end));
        const auto byte = field<std::uint8_t>(text, best - 2);
        if (field<std::uint8_t>(candidate, best - 2) == byte) {
            if (address(add(candidate, static_cast<std::uint32_t>(common))) != address(candidate_end)) {
                common = 0;
                candidate_end = candidate;
            }
        } else {
            for (;;) {
                ++index;
                candidate = add(work, static_cast<std::uint32_t>(field<std::uint16_t>(work, index * 2 + 0x49d0)) + 0x27cc);
                if (address(candidate) >= last) return best;
                if (field<std::uint8_t>(candidate, best - 2) == byte &&
                    field<std::uint8_t>(candidate) == field<std::uint8_t>(text)) break;
            }
            common = 2;
            candidate_end = add(candidate, 2);
        }
        if (field<std::uint8_t>(text, static_cast<std::uint32_t>(common)) == field<std::uint8_t>(candidate_end)) {
            do {
                ++common;
                if (common >= 0x204) break;
                candidate_end = add(candidate_end, 1);
            } while (field<std::uint8_t>(text, static_cast<std::uint32_t>(common)) == field<std::uint8_t>(candidate_end));
        }
        matched = static_cast<std::uint32_t>(common);
        if (common >= static_cast<std::int32_t>(best)) {
            field<std::uint32_t>(work) = address(text) - address(candidate) - 1;
            if (common > static_cast<std::int32_t>(best)) {
                best = static_cast<std::uint32_t>(common);
                if (common == 0x204) return best;
                extend_prefix(work, text, prefix, position, best);
            }
        }
    }
}

}
