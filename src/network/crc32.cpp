#include "crc32.h"
#include "core/game_main.h"

#include <array>
#include <cstddef>
#include <cstring>
#include <intrin.h>

namespace nr2003 {
namespace network {

static_assert(sizeof(PacketCrcStats) == 0x38, "Packet CRC counter block size");
static_assert(offsetof(PacketCrcStats, reader_calls) == 0x18, "Reader counter offset");
static_assert(offsetof(PacketCrcStats, rejected_packets) == 0x30, "Rejection counter offset");

PacketCrcStats packet_crc_stats_00f53fc0{};

namespace {

constexpr std::array<std::uint32_t, 256> make_crc_table() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t index = 0; index < table.size(); ++index) {
        auto value = index;
        for (int bit = 0; bit < 8; ++bit) {
            value = (value >> 1) ^ ((value & 1) ? 0xEDB88320u : 0u);
        }
        table[index] = value;
    }
    return table;
}

constexpr auto crc_table = make_crc_table();

}

std::uint64_t rdtsc_10012f00() {
    return __rdtsc();
}

std::uint32_t crc32_005f75c0(const std::uint8_t* bytes, std::uint32_t length,
                           std::uint32_t seed) {
    if (length == 0) {
        return 0;
    }
    do {
        seed = (seed >> 8) ^ crc_table[static_cast<std::uint8_t>(*bytes++ ^ seed)];
    } while (--length != 0);
    return seed;
}

void append_packet_crc_005c5890(std::uint8_t* bytes, std::uint32_t* length) {
    const auto start = rdtsc_10012f00();
    const auto size = *length;
    packet_crc_stats_00f53fc0.writer_bytes +=
        static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(size)));
    ++packet_crc_stats_00f53fc0.writer_calls;
    const auto trailer = ~crc32_005f75c0(bytes, size, 0xFFFFFFFFu);
    std::memcpy(bytes + size, &trailer, sizeof(trailer));
    *length = size + 4;
    packet_crc_stats_00f53fc0.writer_cycles += rdtsc_10012f00() - start;
}

// Retain the genuine Main timestamp import and its public read epochs.
// Main 005C5A00, 222 bytes. The caller consumes the complete result word.
__declspec(noinline) std::uint32_t accept_packet_crc_005c5a00(const std::uint8_t*, std::uint32_t*) {
    using Word = std::uint32_t;
    const auto* incoming = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* counters = reinterpret_cast<volatile Word*>(&packet_crc_stats_00f53fc0);
    const auto start = core::rdtsc_005cfcfc();
    auto* length = reinterpret_cast<volatile Word*>(incoming[1]);
    const Word bytes_low = counters[8];
    const Word size = *length;
    const Word next_bytes_low = bytes_low + size;
    const Word bytes_high = counters[9];
    const Word next_bytes_high = bytes_high + (0u - (size >> 31)) + (next_bytes_low < bytes_low);
    const Word calls_low = counters[6];
    counters[8] = next_bytes_low;
    const Word calls_high = counters[7];
    counters[9] = next_bytes_high;
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(incoming[0]);
    const Word next_calls_low = calls_low + 1u;
    counters[6] = next_calls_low;
    counters[7] = calls_high + (next_calls_low == 0);
    if (crc32_005f75c0(bytes, size, 0xFFFFFFFFu) == 0xDEBB20E3u) {
        *length = size - 4u;
        const auto now = core::rdtsc_005cfcfc();
        const Word cycles_low = counters[10];
        const Word delta_low = static_cast<Word>(now) - static_cast<Word>(start);
        const Word delta_high = static_cast<Word>(now >> 32) - static_cast<Word>(start >> 32)
            - (static_cast<Word>(now) < static_cast<Word>(start));
        const Word next_cycles_low = cycles_low + delta_low;
        const Word cycles_high = counters[11];
        const Word next_cycles_high = cycles_high + delta_high + (next_cycles_low < cycles_low);
        counters[11] = next_cycles_high;
        counters[10] = next_cycles_low;
        return (next_cycles_high & 0xFFFFFF00u) | 1u;
    }
    const auto now = core::rdtsc_005cfcfc();
    const Word cycles_high = counters[11];
    const Word rejected_low = counters[12];
    const Word delta_low = static_cast<Word>(now) - static_cast<Word>(start);
    const Word cycles_low = counters[10];
    const Word delta_high = static_cast<Word>(now >> 32) - static_cast<Word>(start >> 32)
        - (static_cast<Word>(now) < static_cast<Word>(start));
    const Word next_cycles_low = cycles_low + delta_low;
    const Word rejected_high = counters[13];
    counters[10] = next_cycles_low;
    const Word next_cycles_high = cycles_high + delta_high + (next_cycles_low < cycles_low);
    const Word next_rejected_low = rejected_low + 1u;
    counters[11] = next_cycles_high;
    const Word next_rejected_high = rejected_high + (next_rejected_low == 0);
    counters[13] = next_rejected_high;
    counters[12] = next_rejected_low;
    return next_rejected_high & 0xFFFFFF00u;
}

}
}
