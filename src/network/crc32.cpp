#include "crc32.h"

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

bool accept_packet_crc_005c5a00(const std::uint8_t* bytes, std::uint32_t* length) {
    const auto start = rdtsc_10012f00();
    const auto size = *length;
    packet_crc_stats_00f53fc0.reader_bytes +=
        static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(size)));
    ++packet_crc_stats_00f53fc0.reader_calls;
    if (crc32_005f75c0(bytes, size, 0xFFFFFFFFu) == 0xDEBB20E3u) {
        *length = size - 4;
        packet_crc_stats_00f53fc0.reader_cycles += rdtsc_10012f00() - start;
        return true;
    }
    packet_crc_stats_00f53fc0.reader_cycles += rdtsc_10012f00() - start;
    ++packet_crc_stats_00f53fc0.rejected_packets;
    return false;
}

}
}
