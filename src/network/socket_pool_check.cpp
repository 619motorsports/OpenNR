#include "socket_pool.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_socket_pool() {
    SocketData saved_data[42];
    SocketObject saved_objects[42];
    std::memcpy(saved_data, socket_data_storage_00f48eb8, sizeof(saved_data));
    std::memcpy(saved_objects, socket_object_storage_00f540c8, sizeof(saved_objects));
    const auto saved_count = socket_count_00f48b58;
    for (const auto byte : reinterpret_cast<const std::uint8_t (&)[0xAFB6]>(socket_data_storage_00f48eb8))
        assert(byte == 0);
    for (const auto byte : reinterpret_cast<const std::uint8_t (&)[0x1F8]>(socket_object_storage_00f540c8))
        assert(byte == 0);
    assert(!active_socket_object_005c6d20() && !active_state1_socket_005c6cf0());
    for (unsigned index = 0; index < 42; ++index) {
        auto* object = acquire_socket_object_005c6ca0();
        auto& data = socket_data_storage_00f48eb8[index];
        assert(object == &socket_object_storage_00f540c8[index] && object->data == &data);
        assert(object->unknown == nullptr && object->dispatch == nullptr);
        assert(data.unknown_00f4 == 0);
        assert(acquire_socket_object_005c6ca0() == object);
        data.unknown_00f4 = 1;
    }
    assert(acquire_socket_object_005c6ca0() == nullptr);
    assert(active_socket_object_005c6d20() && !active_state1_socket_005c6cf0());
    for (auto& data : socket_data_storage_00f48eb8) data.unknown_00f4 = 0;
    for (auto& data : socket_data_storage_00f48eb8) {
        data.state = 1;
        data.mode = 1;
        assert(!active_state1_socket_005c6cf0());
        data.unknown_00f4 = 0x80;
        assert(active_socket_object_005c6d20() && active_state1_socket_005c6cf0());
        data.mode = 0;
        assert(!active_state1_socket_005c6cf0());
        data.mode = 0x80;
        data.state = 2;
        assert(!active_state1_socket_005c6cf0());
        data.state = -1;
        assert(!active_state1_socket_005c6cf0());
        data.state = 1;
        assert(active_state1_socket_005c6cf0());
        data.unknown_00f4 = 0;
    }
    auto& last = socket_data_storage_00f48eb8[41];
    last.unknown_00f4 = 1;
    socket_count_00f48b58 = 0;
    release_socket_object_005c53b0(&socket_object_storage_00f540c8[41]);
    assert(last.unknown_00f4 == 0 && socket_count_00f48b58 == 0);
    assert(!active_socket_object_005c6d20());
    auto& first = socket_data_storage_00f48eb8[0];
    first.unknown_00f4 = 1;
    last.unknown_00f4 = 1;
    socket_count_00f48b58 = 1;
    release_socket_object_005c53b0(&socket_object_storage_00f540c8[41]);
    assert(last.unknown_00f4 == 0 && first.unknown_00f4 == 1 && socket_count_00f48b58 == 1);
    assert(active_socket_object_005c6d20());
    std::memcpy(socket_data_storage_00f48eb8, saved_data, sizeof(saved_data));
    std::memcpy(socket_object_storage_00f540c8, saved_objects, sizeof(saved_objects));
    socket_count_00f48b58 = saved_count;
}

}
