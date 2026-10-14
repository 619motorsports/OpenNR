#include "session_queues.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_session_queue_data() {
    for (const auto& record : context_send_storage_00f023c8)
        for (auto byte : record) assert(byte == 0);
    for (const auto& record : context_receive_storage_00ee10b8)
        for (auto byte : record) assert(byte == 0);
    for (auto& context : socket_context_storage_00f0d698) {
        SocketObject* saved;
        std::memcpy(&saved, context + 9, sizeof(saved));
        std::uint8_t before[0x128D];
        std::memcpy(before, context, sizeof(before));
        assert(context_socket_005c2e30(context) == saved);
        assert(std::memcmp(context, before, sizeof(before)) == 0);
    }
}

}
