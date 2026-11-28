#include "crc32.h"
#include "runtime/rts_timestamp.h"

#include <cassert>
#include <initializer_list>
#include <limits>

namespace nr2003 {
namespace network {

void check_crc32() {
    assert(crc32_005f75c0(nullptr, 0, 0xFFFFFFFFu) == 0);
    const std::uint8_t text[]{'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    assert(crc32_005f75c0(text, 9, 0xFFFFFFFFu) == 0x340BC6D9u);
    const auto partial = crc32_005f75c0(text, 4, 0xFFFFFFFFu);
    assert(crc32_005f75c0(text + 4, 5, partial) == 0x340BC6D9u);
    const std::uint8_t packet[]{'1', '2', '3', '4', '5', '6', '7', '8', '9',
                              0x26, 0x39, 0xF4, 0xCB};
    assert(crc32_005f75c0(packet, 13, 0xFFFFFFFFu) == 0xDEBB20E3u);
    for (unsigned byte = 0; byte < 256; ++byte) {
        const auto input = static_cast<std::uint8_t>(byte);
        for (const auto seed : {0u, 0xFFFFFFFFu, 0x12345678u}) {
            auto expected = seed ^ input;
            for (int bit = 0; bit < 8; ++bit) {
                expected = (expected >> 1) ^ ((expected & 1) ? 0xEDB88320u : 0u);
            }
            assert(crc32_005f75c0(&input, 1, seed) == expected);
        }
    }

    packet_crc_stats_00f53fc0 = {};
    std::uint8_t buffer[15]{0xAA, '1', '2', '3', '4', '5', '6', '7', '8', '9',
                            0, 0, 0, 0, 0xBB};
    std::uint32_t length = 9;
    const auto timing_start = rts_timestamp_10012f00();
    append_packet_crc_005c5890(buffer + 1, &length);
    assert(packet_crc_stats_00f53fc0.writer_cycles <= rts_timestamp_10012f00() - timing_start);
    assert(length == 13);
    assert(buffer[0] == 0xAA && buffer[14] == 0xBB);
    assert(buffer[10] == 0x26 && buffer[11] == 0x39 && buffer[12] == 0xF4 && buffer[13] == 0xCB);
    assert(packet_crc_stats_00f53fc0.writer_calls == 1);
    assert(packet_crc_stats_00f53fc0.writer_bytes == 9);
    const auto reader_start = rts_timestamp_10012f00();
    assert((accept_packet_crc_005c5a00(buffer + 1, &length) & 0xFFu));
    assert(packet_crc_stats_00f53fc0.reader_cycles <= rts_timestamp_10012f00() - reader_start);
    assert(length == 9);
    assert(packet_crc_stats_00f53fc0.reader_calls == 1);
    assert(packet_crc_stats_00f53fc0.reader_bytes == 13);
    assert(packet_crc_stats_00f53fc0.rejected_packets == 0);
    buffer[4] ^= 1;
    length = 13;
    assert(!(accept_packet_crc_005c5a00(buffer + 1, &length) & 0xFFu));
    assert(length == 13);
    assert(packet_crc_stats_00f53fc0.reader_calls == 2);
    assert(packet_crc_stats_00f53fc0.reader_bytes == 26);
    assert(packet_crc_stats_00f53fc0.rejected_packets == 1);

    packet_crc_stats_00f53fc0.writer_calls = std::numeric_limits<std::uint64_t>::max();
    packet_crc_stats_00f53fc0.writer_bytes = std::numeric_limits<std::uint64_t>::max() - 8;
    length = 9;
    append_packet_crc_005c5890(buffer + 1, &length);
    assert(packet_crc_stats_00f53fc0.writer_calls == 0);
    assert(packet_crc_stats_00f53fc0.writer_bytes == 0);
    packet_crc_stats_00f53fc0.reader_calls = std::numeric_limits<std::uint64_t>::max();
    packet_crc_stats_00f53fc0.rejected_packets = std::numeric_limits<std::uint64_t>::max();
    length = 0;
    assert(!(accept_packet_crc_005c5a00(nullptr, &length) & 0xFFu));
    assert(length == 0);
    assert(packet_crc_stats_00f53fc0.reader_calls == 0);
    assert(packet_crc_stats_00f53fc0.rejected_packets == 0);

    length = 0;
    append_packet_crc_005c5890(buffer + 1, &length);
    assert(length == 4);
    assert(buffer[1] == 0xFF && buffer[2] == 0xFF && buffer[3] == 0xFF && buffer[4] == 0xFF);
    assert(!(accept_packet_crc_005c5a00(buffer + 1, &length) & 0xFFu));
    assert(length == 4);
}

}
}
