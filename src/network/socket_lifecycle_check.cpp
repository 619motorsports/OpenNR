#include "socket_lifecycle.h"

#include <cassert>
#include <limits>

namespace nr2003::network {

void check_socket_lifecycle_primitives() {
    const auto saved_count = socket_count_00f48b58;
    const std::int32_t cases[] = {0, 1, 8, -1, (std::numeric_limits<std::int32_t>::min)(),
        (std::numeric_limits<std::int32_t>::max)()};
    for (const auto count : cases) {
        socket_count_00f48b58 = count;
        assert(socket_list_open_005c6ec0() == (count > 0));
        assert(socket_count_00f48b58 == count);
    }
    socket_count_00f48b58 = saved_count;
}

}
