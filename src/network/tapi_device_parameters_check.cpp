#include "tapi_devices.h"
#include <array>
#include <cassert>

namespace nr2003::network {

void check_tapi_device_parameters() {
    constexpr std::uint32_t untouched = 0xA5A5A5A5;
    std::array<std::uint32_t, 32> output;
    std::uint8_t properties[0x1000]{};
    std::uint8_t capabilities[0x1000]{};
    std::uint8_t dcb[28]{};
    for (const auto maximum : {0u, 0x545Fu, 0x5460u, 0x5DBFu, 0x5DC0u, 0x671Fu,
            0x6720u, 0x707Fu, 0x7080u, 0x79DFu, 0x79E0u, 0x833Fu, 0x8340u,
            0x95FFu, 0x9600u, 0xE0FFu, 0xE100u, UINT32_MAX}) {
        output.fill(untouched);
        write_tapi_field(capabilities, 0x38, maximum);
        tapi_supported_rates_005ca2d0(output.data() + 1, nullptr, capabilities);
        unsigned count = 0;
        for (const auto rate : {21600u, 24000u, 26400u, 28800u, 31200u, 33600u}) {
            if (maximum >= rate) assert(output[13 + count++] == rate);
        }
        assert(output[12] == count && output[22] == 21600);
        for (unsigned slot = count; slot != 6; ++slot) assert(output[13 + slot] == untouched);
        assert(output[1] == (maximum >= 57600 ? 3u : maximum >= 38400 ? 2u : 1u));
        assert(output[2] == 38400 && output[11] == 38400);
        assert(output[3] == (maximum >= 38400 ? 57600u : untouched));
        assert(output[4] == (maximum >= 57600 ? 115200u : untouched));
        assert(output.front() == untouched && output.back() == untouched);
    }
    for (unsigned flags = 0; flags != 256; ++flags) {
        write_tapi_field(properties, 0x40, std::uint32_t{flags});
        output.fill(untouched);
        tapi_supported_flags_005ca4e0(output.data() + 1, properties);
        assert(output[29] == ((flags & 2 ? 1u : 0u) | (flags & 0x81 ? 2u : 0u)));
        assert(output[30] == 0 && output[28] == untouched && output[31] == untouched);
        for (unsigned control = 0; control != 4; ++control) {
            for (unsigned cts = 0; cts != 2; ++cts) {
                write_tapi_field(dcb, 8, std::uint32_t{control * 0x1000 + cts * 4});
                tapi_supported_flow_005ca380(output.data() + 1, dcb, properties);
                assert(output[23] == (flags & 0x10 ? 3u : 1u));
                assert(output[24] == ((flags & 0x10) && cts && (control == 0 || control == 2) ? 2u : 1u));
            }
        }
    }
    for (unsigned supported = 0; supported != 32; ++supported) {
        write_tapi_field(properties, 0x2A, std::uint16_t{static_cast<std::uint16_t>(supported << 8)});
        for (unsigned selected = 0; selected != 256; ++selected) {
            dcb[0x13] = static_cast<std::uint8_t>(selected);
            tapi_supported_parity_005ca3e0(output.data() + 1, properties, dcb);
            assert(output[25] == ((supported & 4 ? 1u : 0u) | (supported & 8 ? 2u : 0u) |
                (supported & 1 ? 4u : 0u) | (supported & 2 ? 8u : 0u) | (supported & 16 ? 16u : 0u)));
            const unsigned selections[] = {4, 8, 1, 2, 16};
            assert(output[26] == (selected < 5 ? selections[selected] : 0));
        }
    }
    for (unsigned supported = 0; supported != 8; ++supported) {
        write_tapi_field(properties, 0x2A, std::uint16_t{static_cast<std::uint16_t>(supported)});
        for (unsigned selected = 0; selected != 256; ++selected) {
            dcb[0x14] = static_cast<std::uint8_t>(selected);
            tapi_supported_stop_bits_005ca470(output.data() + 1, properties, dcb);
            assert(output[27] == supported);
            assert(output[28] == (selected < 3 ? 1u << selected : 0));
        }
    }
    assert(output.front() == untouched && output.back() == untouched);
}

}
