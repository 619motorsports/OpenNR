#include "comm_frame.h"
#include "tapi_fields.h"

namespace nr2003::network {

std::int32_t __fastcall encode_comm_frame_005cbe30(std::uint8_t* frame, void*,
                                                 const std::uint8_t* bytes, std::uint32_t size) {
    write_tapi_field(frame, 0x400, std::uint32_t{0});
    std::memset(frame, 0xFF, 0x400);
    const auto checksum = static_cast<std::uint16_t>(~crc16_005f7610(bytes, size, 0xFFFF));
    auto* output = frame + 1;
    auto* limit = frame + 0x400;
    const auto* end = bytes + size;
    frame[0] = 0x7E;
    while (output != limit) {
        if (bytes == end) break;
        auto byte = *bytes;
        if (byte == 0x7E || byte == 0x7D) {
            *output++ = 0x7D;
            if (output == limit) return 0;
            byte ^= 0x20;
        }
        *output++ = byte;
        ++bytes;
    }
    if (output == limit || limit - output < 5) return 0;
    auto low = static_cast<std::uint8_t>(checksum);
    if (low == 0x7E || low == 0x7D) {
        *output++ = 0x7D;
        low ^= 0x20;
    }
    *output++ = low;
    auto high = static_cast<std::uint8_t>(checksum >> 8);
    if (high == 0x7E || high == 0x7D) {
        *output++ = 0x7D;
        high ^= 0x20;
    }
    *output++ = high;
    *output++ = 0x7E;
    write_tapi_field(frame, 0x400, static_cast<std::uint32_t>(output - frame));
    return 1;
}

}
