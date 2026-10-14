#include "tapi_connection_begin.h"
#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_tapi_dcb() {
    const std::uint32_t rates[] = {0x5460, 0x5DC0, 0x6720, 0x7080, 0x79E0,
        0x8340, 0x9600, 0xE100, 0x1C200, 0, 0xFFFFFFFF};
    const std::uint32_t initial_flags[] = {0, 0xFFFFFFFF, 0xA5B61234};
    for (auto rate : rates) for (auto initial : initial_flags)
    for (auto flow : {0u, 1u, 2u}) for (auto parity : {0u, 1u, 2u, 4u, 8u})
    for (auto stop : {0u, 1u, 2u, 4u}) {
        std::array<std::uint8_t, 24> parameters{};
        write_tapi_field(parameters.data(), 4, rate);
        write_tapi_field(parameters.data(), 8, flow);
        write_tapi_field(parameters.data(), 0xC, parity);
        write_tapi_field(parameters.data(), 0x10, stop);
        const auto saved_parameters = parameters;
        std::array<std::uint8_t, 36> actual;
        actual.fill(0xD6);
        write_tapi_field(actual.data() + 4, 8, initial);
        auto expected = actual;
        auto* const dcb = expected.data() + 4;
        dcb[0x12] = 8;
        bool success = false;
        if (rate != 0 && rate != 0xFFFFFFFF) {
            auto flags = (initial & 0xFFFFFC97u) | 0x10;
            write_tapi_field(dcb, 4, std::uint32_t{0x9600});
            write_tapi_field(dcb, 8, flags);
            if (flow != 0) {
                flags = flow == 2 ? (flags & 0xFFFFEFFFu) | 0x2004 : (flags & 0xFFFFDFFBu) | 0x1000;
                flags &= 0xFFFFFFFDu;
                write_tapi_field(dcb, 8, flags);
                if (parity != 0) {
                    dcb[0x13] = parity == 1 ? 2 : parity == 2 ? 3 : parity == 4 ? 0 : 1;
                    if (stop != 0) {
                        write_tapi_field(dcb, 8, flags | 0x4000);
                        dcb[0x14] = stop == 1 ? 0 : stop == 2 ? 1 : 2;
                        success = true;
                    }
                }
            }
        }
        assert(set_tapi_dcb_005c9f60(parameters.data(), actual.data() + 4) == static_cast<int>(success));
        assert(actual == expected && parameters == saved_parameters);
    }
}

}
