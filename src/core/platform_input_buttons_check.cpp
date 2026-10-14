#include "platform_input.h"
#include <cassert>
#include <cstring>

namespace nr2003::core {
namespace {
void put(std::uint8_t* bytes, unsigned offset, std::uint32_t value) { std::memcpy(bytes + offset, &value, 4); }
}

void check_platform_input_buttons() {
    alignas(4) std::uint8_t record[0x262 + 8], saved[sizeof(record)];
    auto* const data = record + 4;
    const std::uint32_t starts[] = {0, 7, 31, 32, 63, 0xffffffffu};
    const std::uint32_t masks[] = {0, 0xffffffffu, 0x55555555u, 0x80000001u};
    for (const auto first : starts) {
        for (unsigned count = 0; count <= 32; ++count) {
            for (const auto mask : masks) {
                std::memset(record, 0xa5, sizeof(record));
                put(data, 0xfe, count);
                put(data, 0x102, first);
                put(data, 0x10a, 0);
                std::uint32_t expected = 0;
                for (unsigned index = 0; index < 32; ++index) {
                    data[0x38 + index] = static_cast<std::uint8_t>(index % 3 == 0 ? 0x80 : 0x7f);
                    const auto bit = 1u << ((first + index) & 31);
                    if (index < count && index % 3 == 0 && (mask & bit)) expected |= bit;
                }
                std::memcpy(saved, record, sizeof(record));
                assert(reinterpret_cast<PlatformInputDevice*>(data)->read_buttons_005d2ae0(mask) == expected);
                assert(std::memcmp(record, saved, sizeof(record)) == 0);
            }
        }
    }
    struct Pov { std::uint32_t angle, direction; };
    const Pov angles[] = {{0, 0}, {4500, 0}, {4501, 1}, {13500, 1}, {13501, 2}, {22500, 2},
        {22501, 3}, {31500, 3}, {31501, 0}, {35999, 0}, {36000, 4}, {0xffffffffu, 4}};
    const unsigned counts[] = {0, 1, 2, 4};
    for (unsigned first = 0; first < 36; ++first) {
        for (const auto sample : angles) {
            for (const auto count : counts) {
                std::memset(record, 0xa5, sizeof(record));
                put(data, 0xfe, 0);
                put(data, 0x10a, count);
                put(data, 0x10e, first);
                std::uint32_t expected = 0;
                for (unsigned index = 0; index < 4; ++index) {
                    put(data, 0x28 + index * 4, sample.angle);
                    if (index < count && sample.direction < 4) expected |= 1u << ((first + index * 4 + sample.direction) & 31);
                }
                std::memcpy(saved, record, sizeof(record));
                assert(reinterpret_cast<PlatformInputDevice*>(data)->read_buttons_005d2ae0(0) == expected);
                assert(std::memcmp(record, saved, sizeof(record)) == 0);
            }
        }
    }
}

}
