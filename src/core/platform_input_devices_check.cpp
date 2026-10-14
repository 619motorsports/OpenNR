#include "platform_input.h"

#include <cassert>
#include <cstring>

namespace nr2003::core {
namespace {
void put(std::uint8_t* bytes, unsigned offset, std::uint32_t value) { std::memcpy(bytes + offset, &value, 4); }
std::uint32_t get(const std::uint8_t* bytes, unsigned offset) { std::uint32_t value; std::memcpy(&value, bytes + offset, 4); return value; }
}

void check_platform_input_devices() {
    alignas(4) std::uint8_t record[0x262 + 8], expected[sizeof(record)];
    auto* const data = record + 4;
    auto* const expected_data = expected + 4;
    const unsigned counts[] = {0, 1, 3, 8};
    const unsigned clear_offsets[] = {0x162, 0x1a2, 0x1e2, 0x222};
    for (unsigned first = 0; first <= 32; ++first) {
        for (unsigned count : counts) {
            std::memset(record, 0xa5, sizeof(record));
            put(data, 0x106, count);
            std::memcpy(expected, record, sizeof(record));
            const auto occupied = first == 32 ? 0xffffffffu : (1u << first) - 1;
            auto buttons = occupied;
            auto expected_buttons = occupied;
            unsigned accepted = 0, bit = first;
            for (unsigned i = 0; i < count; ++i) {
                if (bit < 29) { expected_buttons |= 15u << bit; bit += 4; ++accepted; }
            }
            put(expected_data, 0x10a, accepted);
            put(expected_data, 0x10e, first);
            expected_data[0xa9] = 1;
            reinterpret_cast<PlatformInputDevice*>(data)->begin_poll_005d2920(&buttons);
            assert(buttons == expected_buttons && std::memcmp(record, expected, sizeof(record)) == 0);
        }
    }
    alignas(4) std::uint32_t saved_x87[27];
    __asm { fnsave saved_x87 }
    std::uint8_t object[0x128];
    std::memset(object, 0x5a, sizeof(object));
    put(object, 0x14, 0x12345678);
    put(object, 0x124, 0xffffffffu);
    for (unsigned index = 0; index < 16; ++index) {
        for (unsigned flag = 0; flag < 2; ++flag) {
            std::memset(record, 0xa5, sizeof(record));
            std::uint32_t mask = 0x42;
            put(data, 0xaa, 16);
            put(data, 0xae, index);
            put(data, 0xf2, 31);
            put(data, 0xf6, reinterpret_cast<std::uintptr_t>(&mask));
            object[0x1c] = static_cast<std::uint8_t>(flag);
            std::memcpy(expected, record, sizeof(record));
            put(expected_data, 0xb2 + index * 4, 0x12345678);
            for (unsigned offset : clear_offsets) put(expected_data, offset + index * 4, 0);
            if (flag) { expected_data[0x112 + index] = 1; put(expected_data, 0x122 + index * 4, 0x4f800000); }
            put(expected_data, 0xae, index + 1);
            assert(input_axis_enumeration_005d2870(object, data) == 1);
            assert(mask == (0x42u | (1u << ((31 + index) & 31))));
            assert(std::memcmp(record, expected, sizeof(record)) == 0);
            assert(get(data, 0xae) == index + 1);
        }
    }
    put(data, 0xae, 16);
    std::memcpy(expected, record, sizeof(record));
    assert(input_axis_enumeration_005d2870(nullptr, data) == 0);
    assert(std::memcmp(record, expected, sizeof(record)) == 0);
    __asm { frstor saved_x87 }
    std::uint32_t output[34], expected_output[34];
    const std::uint32_t masks[] = {0u, 0xffffffffu, 0x55555555u, 0x80000001u};
    for (unsigned first = 0; first < 32; ++first) {
        for (unsigned count = 0; count <= 16 && first + count <= 32; ++count) {
            for (std::uint32_t mask : masks) {
                std::memset(record, 0xa5, sizeof(record));
                put(data, 0xae, count);
                put(data, 0xf2, first);
                for (unsigned index = 0; index < 20; ++index)
                    put(data, 8 + index * 4, index % 3 == 0 ? 0xffffffffu : index * 317);
                for (unsigned index = 0; index < count; ++index) put(data, 0xb2 + index * 4, (19 - index) * 4);
                std::memcpy(expected, record, sizeof(record));
                for (unsigned index = 0; index < 34; ++index) output[index] = expected_output[index] = 0xabcdef12u;
                for (unsigned index = 0; index < count; ++index) {
                    if (mask & (1u << (first + index))) {
                        const auto value = get(data, 8 + (19 - index) * 4);
                        expected_output[1 + first + index] = value == 0xffffffffu ? 0 : value;
                    }
                }
                reinterpret_cast<PlatformInputDevice*>(data)->read_axes_005d2a80(output + 1, mask);
                assert(std::memcmp(output, expected_output, sizeof(output)) == 0);
                assert(std::memcmp(record, expected, sizeof(record)) == 0);
            }
        }
    }
}

}
