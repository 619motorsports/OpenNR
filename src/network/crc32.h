#pragma once

#include <cstdint>

namespace nr2003 {
namespace network {

struct PacketCrcStats {
    std::uint64_t writer_calls;
    std::uint64_t writer_bytes;
    std::uint64_t writer_cycles;
    std::uint64_t reader_calls;
    std::uint64_t reader_bytes;
    std::uint64_t reader_cycles;
    std::uint64_t rejected_packets;
};

extern PacketCrcStats packet_crc_stats_00f53fc0;

std::uint64_t rdtsc_10012f00();
std::uint32_t crc32_005f75c0(const std::uint8_t* bytes, std::uint32_t length,
                           std::uint32_t seed);
void append_packet_crc_005c5890(std::uint8_t* bytes, std::uint32_t* length);
std::uint32_t accept_packet_crc_005c5a00(const std::uint8_t* bytes, std::uint32_t* length);
void check_crc32();

}
}
