#include "rts_public_compressed.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;
using implode_detail::address;
namespace {
void emit_literal(void* work, void*& cursor) {
    const auto byte = field<std::uint8_t>(cursor);
    const auto code = field<std::uint16_t>(work, byte * 2u + 0x3a2);
    cursor = add(cursor, 1);
    const auto bits = field<std::uint8_t>(work, byte + 0x9c);
    rts_implode_bits_10015da0(work, bits, code);
}
void finish_output(void* work) {
    const auto code = field<std::uint16_t>(work, 0x9ac);
    const auto bits = field<std::uint8_t>(work, 0x3a1);
    rts_implode_bits_10015da0(work, bits, code);
    if (field<std::uint32_t>(work, 8)) ++field<std::uint32_t>(work, 4);
    auto* data = field<void*>(work, 0x9b0);
    auto* count = reinterpret_cast<std::uint32_t*>(add(work, 4));
    auto* output = add(work, 0x1fca);
    field<RtsExplodeOutput>(work, 0x9b8)(output, count, data);
}
}

// rts.dll 100156E0, 884 bytes. The refill count remains adjacent to the live phase and end words.
__declspec(noinline) void __cdecl rts_implode_encode_100156e0(void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    void* volatile captured_work = reinterpret_cast<void*>(words[0]);
    auto* work = captured_work;
    struct Scratch {
        volatile std::uint32_t previous;
        void* volatile limit;
        volatile std::uint32_t end, count, phase;
    } scratch;
    static_assert(sizeof(Scratch) == 20);
    static_assert(offsetof(Scratch, count) == 12);
    static_assert(offsetof(Scratch, phase) == 16);
    scratch.phase = 0;
    scratch.end = 0;
    const auto dictionary = field<std::uint32_t>(work, 0x18);
    const auto mode = field<std::uint8_t>(work, 0x14);
    field<std::uint8_t>(work, 0x1fca) = mode;
    void* cursor = add(work, dictionary + 0x29d0);
    const auto header = field<std::uint8_t>(work, 12);
    field<std::uint8_t>(work, 0x1fcb) = header;
    field<std::uint32_t>(work, 4) = 2;
    rts_implode_fill_10015e70(add(work, 0x1fcc), 0, 0x800);
    field<std::uint32_t>(work, 8) = 0;
    for (;;) {
        std::uint32_t remaining = 0x1000;
        std::uint32_t total = 0;
        for (;;) {
            auto* data = field<void*>(work, 0x9b0);
            scratch.count = remaining;
            const auto capacity = field<std::uint32_t>(work, 0x18);
            auto* input = add(work, capacity + total + 0x29d0);
            const auto amount = field<RtsExplodeInput>(work, 0x9b4)(input,
                const_cast<std::uint32_t*>(&scratch.count), data);
            if (!amount) {
                if (!total && !scratch.phase) { finish_output(work); return; }
                scratch.end = 1;
                break;
            }
            total += amount;
            remaining -= amount;
            if (!remaining) break;
        }
        const auto capacity = field<std::uint32_t>(work, 0x18);
        scratch.limit = add(work, total + capacity + 0x27cc);
        if (scratch.end) scratch.limit = add(scratch.limit, 0x204);
        const auto phase = scratch.phase;
        if (!phase) {
            rts_implode_index_10015f60(work, cursor, add(scratch.limit, 1));
            ++scratch.phase;
            if (field<std::uint32_t>(work, 0x18) != 0x1000) ++scratch.phase;
        } else if (phase == 1) {
            rts_implode_index_10015f60(work, add(cursor, 0x204 - capacity), add(scratch.limit, 1));
            ++scratch.phase;
        } else rts_implode_index_10015f60(work, add(cursor, 0u - capacity), add(scratch.limit, 1));
        while (address(cursor) < address(scratch.limit)) {
            auto length = rts_implode_match_10015a60(work, cursor);
            bool literal = false;
            for (;;) {
                if (!length || (length == 2 && field<std::uint32_t>(work) >= 0x100)) { literal = true; break; }
                if (scratch.end && address(add(cursor, length)) > address(scratch.limit)) {
                    length = address(scratch.limit) - address(cursor);
                    if (length < 2 || (length == 2 && field<std::uint32_t>(work) >= 0x100)) literal = true;
                    break;
                }
                if (length >= 8 || address(add(cursor, 1)) >= address(scratch.limit)) break;
                const auto distance = field<std::uint32_t>(work);
                scratch.previous = length;
                length = rts_implode_match_10015a60(work, add(cursor, 1));
                if (scratch.previous >= length || (scratch.previous + 1 >= length && distance <= 0x80)) {
                    length = scratch.previous;
                    field<std::uint32_t>(work) = distance;
                    break;
                }
                emit_literal(work, cursor);
            }
            if (literal) { emit_literal(work, cursor); continue; }
            const auto code = field<std::uint16_t>(work, length * 2 + 0x59e);
            const auto bits = field<std::uint8_t>(work, length + 0x19a);
            rts_implode_bits_10015da0(work, bits, code);
            auto distance = field<std::uint32_t>(work);
            if (length == 2) {
                distance >>= 2;
                const auto upper = field<std::uint8_t>(work, distance + 0x5c);
                const auto upper_bits = field<std::uint8_t>(work, distance + 0x1c);
                rts_implode_bits_10015da0(work, upper_bits, upper);
                const auto low = field<std::uint32_t>(work) & 3;
                cursor = add(cursor, length);
                rts_implode_bits_10015da0(work, 2, low);
            } else {
                const auto shift = field<std::uint8_t>(work, 12);
                distance >>= shift & 31;
                const auto upper = field<std::uint8_t>(work, distance + 0x5c);
                const auto upper_bits = field<std::uint8_t>(work, distance + 0x1c);
                rts_implode_bits_10015da0(work, upper_bits, upper);
                const auto mask = field<std::uint32_t>(work, 16);
                const auto low = mask & field<std::uint32_t>(work);
                const auto low_bits = field<std::uint32_t>(work, 12);
                cursor = add(cursor, length);
                rts_implode_bits_10015da0(work, low_bits, low);
            }
        }
        if (!scratch.end) {
            const auto count = field<std::uint32_t>(work, 0x18) + 0x204;
            auto* input = add(work, 0x37cc);
            auto* output = add(work, 0x27cc);
            cursor = add(cursor, 0xfffff000u);
            rts_implode_copy_10015e30(output, input, count);
            if (!scratch.end) continue;
        }
        finish_output(work);
        return;
    }
}

}
