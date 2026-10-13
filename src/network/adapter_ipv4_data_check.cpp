#include "adapter_ipv4.h"

#include <cassert>

namespace nr2003::network {

void check_ipv4_discovery_data() {
    assert(host_addresses_00f48e9c.count == 0);
    for (auto address : host_addresses_00f48e9c.addresses) assert(address == 0);
    for (auto character : hostname_00f54030) assert(character == 0);
    assert(hostname_discovery_00f53ffc == 0);
    assert(force_modem_0075318c == 1);
    assert(hostname_timeout_00753190 == 8);
}

}
