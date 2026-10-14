#include "comm_frame.h"
#include "tapi_fields.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_comm_frame() {
    alignas(4) std::uint8_t search[36];
    for (unsigned index = 0; index != sizeof(search); ++index) search[index] = static_cast<std::uint8_t>(index * 7);
    assert(core::find_byte_006c7500(nullptr, 0, 0) == nullptr);
    for (unsigned offset = 0; offset != 4; ++offset)
        for (unsigned size = 0; size <= 32; ++size)
            for (unsigned value = 0; value != 256; ++value) {
                std::uint8_t* expected = nullptr;
                for (unsigned index = 0; index != size; ++index)
                    if (search[offset + index] == value) { expected = search + offset + index; break; }
                assert(core::find_byte_006c7500(search + offset, value, size) == expected);
            }
    assert(core::find_byte_006c7500(search, 0x100, sizeof(search)) == search);
    const std::uint8_t digits[] = {'1','2','3','4','5','6','7','8','9'};
    assert(crc16_005f7610(nullptr, 0, 0x12345678) == 0x5678);
    assert(crc16_005f7610(digits, sizeof(digits), 0xFFFF) == 0x6F91);
    const std::uint8_t normal[] = {0x7E,'1','2','3','4','5','6','7','8','9',0x6E,0x90,0x7E};
    const std::uint8_t escaped[] = {0x7E,0x7D,0x5E,0x7D,0x5D,0,0xAA,0x2E,0x7D,0x5D,0x7E};
    const std::uint8_t escaped_payload[] = {0x7E,0x7D,0,0xAA};
    // Only the proven parser field footprint is input storage, not a native modem object.
    std::uint8_t frame[0x415];
    std::uint8_t output[18];
    auto reset = [&]() {
        std::memset(frame, 0, sizeof(frame));
        std::memset(frame, 0xFF, 0x400);
        std::memset(output, 0xA5, sizeof(output));
    };
    auto append = [&](const std::uint8_t* bytes, std::uint32_t size) {
        const auto used = read_tapi_field<std::uint32_t>(frame, 0x400);
        assert(used + size <= 0x400);
        std::memcpy(frame + used, bytes, size);
        advance_comm_frame_005cc0b0(frame, nullptr, size);
    };
    auto decode = [&](std::uint32_t capacity, std::uint32_t& size) {
        return decode_comm_frame_005cbf50(frame, nullptr, &size, output + 1, capacity);
    };
    std::uint32_t size = 0xDEADBEEF;
    reset();
    const auto before = read_tapi_field<std::uint32_t>(frame, 0x400);
    assert(decode(16, size) == 0 && size == 0);
    assert(read_tapi_field<std::uint32_t>(frame, 0x400) == before);
    for (unsigned index = 1; index != 17; ++index) assert(output[index] == 0xFF);
    assert(output[0] == 0xA5 && output[17] == 0xA5);

    reset(); append(normal, sizeof(normal));
    assert(frame[0x40C] == 1);
    assert(decode(16, size) == 1 && size == sizeof(digits));
    assert(std::memcmp(output + 1, digits, size) == 0);
    assert(read_tapi_field<std::uint32_t>(frame, 0x400) == 1 && frame[0] == 0x7E);
    assert(read_tapi_field<std::uint32_t>(frame, 0x40D) == sizeof(normal));
    assert(read_tapi_field<std::uint32_t>(frame, 0x411) == sizeof(normal) - 1);
    assert(output[0] == 0xA5 && output[17] == 0xA5);

    reset(); append(escaped, sizeof(escaped));
    assert(decode(16, size) == 1 && size == sizeof(escaped_payload));
    assert(std::memcmp(output + 1, escaped_payload, size) == 0);

    reset(); append(normal, 6);
    assert(frame[0x40C] == 0 && decode(16, size) == 0);
    assert(read_tapi_field<std::uint32_t>(frame, 0x400) == 6);
    append(normal + 6, sizeof(normal) - 6);
    assert(decode(16, size) == 1 && size == sizeof(digits));

    reset(); append(normal, sizeof(normal)); frame[1] ^= 1;
    assert(decode(16, size) == 0 && size == 0);
    assert(read_tapi_field<std::uint32_t>(frame, 0x400) == 1);
    reset(); append(normal, sizeof(normal));
    assert(decode(8, size) == 0 && size == 0);
    for (unsigned index = 1; index != 9; ++index) assert(output[index] == 0xFF);
    assert(output[0] == 0xA5 && output[9] == 0xA5);

    const std::uint8_t empty[] = {0x7E,0,0,0x7E};
    reset(); append(empty, sizeof(empty));
    assert(decode(0, size) == 1 && size == 0 && output[1] == 0xA5);
    const std::uint8_t short_frame[] = {0x7E,1,0x7E};
    reset(); append(short_frame, sizeof(short_frame));
    assert(decode(16, size) == 0 && size == 0);
    const std::uint8_t dangling_escape[] = {0x7E,'1','2','3','4','5','6','7','8','9',0x6E,0x90,0x7D,0x7E};
    reset(); append(dangling_escape, sizeof(dangling_escape));
    assert(decode(16, size) == 1 && size == sizeof(digits));

    const std::uint8_t garbage[] = {0xAA,0x55};
    reset(); append(garbage, sizeof(garbage));
    assert(frame[0x40C] == 0 && read_tapi_field<std::uint32_t>(frame, 0x400) == 0);
    assert(read_tapi_field<std::uint32_t>(frame, 0x411) == sizeof(garbage));
    for (unsigned index = 0; index != 0x400; ++index) assert(frame[index] == 0xFF);
    const std::uint8_t delimiters[] = {0x7E,0x7E,0x7E};
    reset(); append(delimiters, sizeof(delimiters));
    assert(frame[0x40C] == 0 && read_tapi_field<std::uint32_t>(frame, 0x400) == 1);

    reset();
    std::memcpy(frame, garbage, sizeof(garbage));
    std::memcpy(frame + sizeof(garbage), normal, sizeof(normal));
    advance_comm_frame_005cc0b0(frame, nullptr, sizeof(garbage) + sizeof(normal));
    assert(decode(16, size) == 1 && size == sizeof(digits));
    assert(read_tapi_field<std::uint32_t>(frame, 0x411) == sizeof(garbage) + sizeof(normal) - 1);

    reset();
    std::memcpy(frame, normal, sizeof(normal));
    std::memcpy(frame + sizeof(normal), escaped, sizeof(escaped));
    frame[sizeof(normal) + sizeof(escaped)] = 3;
    advance_comm_frame_005cc0b0(frame, nullptr, sizeof(normal) + sizeof(escaped) + 1);
    assert(decode(16, size) == 1 && size == sizeof(escaped_payload));
    assert(std::memcmp(output + 1, escaped_payload, size) == 0);
    assert(read_tapi_field<std::uint32_t>(frame, 0x400) == 2 && frame[0] == 0x7E && frame[1] == 3);

    std::uint8_t encoded[0x406];
    auto encode = [&](const std::uint8_t* bytes, std::uint32_t length) {
        std::memset(encoded, 0xA5, sizeof(encoded));
        const auto result = encode_comm_frame_005cbe30(encoded + 1, nullptr, bytes, length);
        assert(encoded[0] == 0xA5 && encoded[0x405] == 0xA5);
        return result;
    };
    assert(encode(digits, sizeof(digits)) == 1);
    assert(read_tapi_field<std::uint32_t>(encoded + 1, 0x400) == sizeof(normal));
    assert(std::memcmp(encoded + 1, normal, sizeof(normal)) == 0);
    assert(encode(escaped_payload, sizeof(escaped_payload)) == 1);
    assert(read_tapi_field<std::uint32_t>(encoded + 1, 0x400) == sizeof(escaped));
    assert(std::memcmp(encoded + 1, escaped, sizeof(escaped)) == 0);
    reset(); append(encoded + 1, sizeof(escaped));
    assert(decode(16, size) == 1 && size == sizeof(escaped_payload));
    assert(std::memcmp(output + 1, escaped_payload, size) == 0);
    assert(encode(digits, 0) == 1);
    assert(read_tapi_field<std::uint32_t>(encoded + 1, 0x400) == sizeof(empty));
    assert(std::memcmp(encoded + 1, empty, sizeof(empty)) == 0);

    std::uint8_t large_payload[0x400]{};
    assert(encode(large_payload, 1018) == 1);
    const auto encoded_size = read_tapi_field<std::uint32_t>(encoded + 1, 0x400);
    assert(encoded_size <= 0x400);
    reset(); append(encoded + 1, encoded_size);
    std::uint8_t large_output[0x400];
    assert(decode_comm_frame_005cbf50(frame, nullptr, &size, large_output, sizeof(large_output)) == 1);
    assert(size == 1018 && std::memcmp(large_output, large_payload, size) == 0);
    assert(encode(large_payload, 1019) == 0);
    assert(read_tapi_field<std::uint32_t>(encoded + 1, 0x400) == 0 && encoded[1] == 0x7E);
    assert(encode(large_payload, 1023) == 0);
    assert(read_tapi_field<std::uint32_t>(encoded + 1, 0x400) == 0);
    std::memset(large_payload, 0x7E, 512);
    assert(encode(large_payload, 512) == 0);
    assert(read_tapi_field<std::uint32_t>(encoded + 1, 0x400) == 0 && encoded[0x400] == 0x7D);
}

}
