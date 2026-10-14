#include "socket_factory.h"

#include <cassert>
#include <limits>

namespace nr2003::network {

void check_socket_availability() {
    const auto saved_started = network_started_00f542cc;
    const auto saved_ipv4_ready = ipv4_ready_00f542cd;
    const auto saved_ipx_ready = ipx_ready_00f542d4;
    const auto saved_ipv4_count = ipv4_count_00f542d0;
    const auto saved_ipx_count = ipx_count_00f542d8;
    const std::uint8_t flags[] = {0, 1, 0x80, 0xFF};
    const std::int32_t counts[] = {
        (std::numeric_limits<std::int32_t>::min)(), -1, 0, 1, 2,
        (std::numeric_limits<std::int32_t>::max)()
    };
    for (const auto started : flags) {
        for (const auto ready : flags) {
            for (const auto count : counts) {
                network_started_00f542cc = started;
                ipv4_ready_00f542cd = ready;
                ipx_ready_00f542d4 = ready;
                ipv4_count_00f542d0 = count;
                ipx_count_00f542d8 = count;
                const int expected = started != 0 && ready != 0 && count > 0;
                assert(ipv4_available_005c7d30() == expected);
                assert(ipx_available_005c7e70() == expected);
                assert(network_started_00f542cc == started);
                assert(ipv4_ready_00f542cd == ready && ipx_ready_00f542d4 == ready);
                assert(ipv4_count_00f542d0 == count && ipx_count_00f542d8 == count);
            }
        }
    }
    network_started_00f542cc = saved_started;
    ipv4_ready_00f542cd = saved_ipv4_ready;
    ipx_ready_00f542d4 = saved_ipx_ready;
    ipv4_count_00f542d0 = saved_ipv4_count;
    ipx_count_00f542d8 = saved_ipx_count;
}

}
