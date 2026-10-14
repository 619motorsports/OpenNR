#include "tapi_callback.h"
#include "socket_pool.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_tapi_state() {
    SocketData saved_data[42];
    SocketObject saved_objects[42];
    std::memcpy(saved_data, socket_data_storage_00f48eb8, sizeof(saved_data));
    std::memcpy(saved_objects, socket_object_storage_00f540c8, sizeof(saved_objects));
    auto* socket = acquire_socket_object_005c6ca0();
    assert(socket);
    const auto acquired_object = *socket;
    auto expected = *socket->data;
    const std::uint32_t values[] = {0, 4, UINT32_MAX};
    for (const auto value : values) {
        socket->data->phase = -1;
        std::memcpy(&expected.state, &value, sizeof(value));
        expected.phase = 0;
        set_tapi_state_005ca1f0(socket, value);
        assert(std::memcmp(socket->data, &expected, sizeof(expected)) == 0);
        assert(std::memcmp(socket, &acquired_object, sizeof(acquired_object)) == 0);
    }
    const std::uint32_t phases[] = {0, 1, 2, 3, UINT32_MAX};
    for (const auto value : phases) {
        std::memcpy(&expected.phase, &value, sizeof(value));
        set_tapi_phase_005ca210(socket, value);
        assert(std::memcmp(socket->data, &expected, sizeof(expected)) == 0);
        assert(std::memcmp(socket, &acquired_object, sizeof(acquired_object)) == 0);
    }
    std::memcpy(socket_data_storage_00f48eb8, saved_data, sizeof(saved_data));
    std::memcpy(socket_object_storage_00f540c8, saved_objects, sizeof(saved_objects));
}

}
