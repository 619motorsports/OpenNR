#include "socket_handshake.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_socket_handshake_primitives() {
    SocketData saved_data[42];
    SocketObject saved_objects[42];
    PendingSocketAddress saved_queue[4];
    std::memcpy(saved_data, socket_data_storage_00f48eb8, sizeof(saved_data));
    std::memcpy(saved_objects, socket_object_storage_00f540c8, sizeof(saved_objects));
    std::memcpy(saved_queue, pending_socket_addresses_00f48418, sizeof(saved_queue));
    const auto saved_address = socket_received_address_00f48b80;
    const auto saved_size = socket_received_address_size_00f48b90;
    const auto saved_index = current_socket_index_00f48b94;
    const auto saved_pending = network_counter_00f48e98;
    const auto saved_sockets = socket_count_00f48b58;
    for (const auto& data : socket_data_storage_00f48eb8) assert(data.unknown_00f4 == 0);
    socket_received_address_00f48b80.sa_family = AF_INET;
    for (unsigned byte = 0; byte < 14; ++byte)
        socket_received_address_00f48b80.sa_data[byte] = static_cast<char>(0x20 + byte);
    socket_received_address_size_00f48b90 = 16;
    network_counter_00f48e98 = 0;
    for (int index = 0; index < 4; ++index) {
        current_socket_index_00f48b94 = index;
        socket_received_address_00f48b80.sa_data[0] = static_cast<char>(0x30 + index);
        assert(queue_socket_handshake_005c7330() == 1 && network_counter_00f48e98 == index + 1);
        const auto& queued = pending_socket_addresses_00f48418[index];
        assert(queued.socket_index == index);
        assert(std::memcmp(&queued.address, &socket_received_address_00f48b80, 16) == 0);
    }
    PendingSocketAddress full_queue[4];
    std::memcpy(full_queue, pending_socket_addresses_00f48418, sizeof(full_queue));
    current_socket_index_00f48b94 = 7;
    socket_received_address_00f48b80.sa_data[0] = 0x70;
    assert(queue_socket_handshake_005c7330() == 1 && network_counter_00f48e98 == 4);
    assert(std::memcmp(full_queue, pending_socket_addresses_00f48418, sizeof(full_queue)) == 0);
    assert(!socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
    for (unsigned index = 0; index < 42; ++index) {
        auto* object = acquire_socket_object_005c6ca0();
        auto& data = socket_data_storage_00f48eb8[index];
        assert(object == &socket_object_storage_00f540c8[index] && object->data == &data);
        data.destination = socket_received_address_00f48b80;
        data.unknown_00f4 = 1;
        data.mode = 0;
        set_socket_state_005c6b70(object, 2);
        assert(!socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
        data.mode = 1;
        data.unknown_00f4 = 0;
        assert(!socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
        data.unknown_00f4 = 1;
        set_socket_state_005c6b70(object, 0);
        assert(!socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
        set_socket_state_005c6b70(object, 1);
        assert(!socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
        set_socket_phase_005c6b90(object, 1);
        assert(socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
        for (int state = 2; state <= 4; ++state) {
            set_socket_state_005c6b70(object, state);
            assert(socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
        }
        data.destination.sa_data[13] ^= 1;
        assert(!socket_address_exists_005c7050(&socket_received_address_00f48b80, 16));
        assert(socket_address_exists_005c7050(&socket_received_address_00f48b80, 2));
        data.mode = 0;
        set_socket_state_005c6b70(object, 0);
    }
    assert(socket_count_00f48b58 == saved_sockets);
    std::memcpy(socket_data_storage_00f48eb8, saved_data, sizeof(saved_data));
    std::memcpy(socket_object_storage_00f540c8, saved_objects, sizeof(saved_objects));
    std::memcpy(pending_socket_addresses_00f48418, saved_queue, sizeof(saved_queue));
    socket_received_address_00f48b80 = saved_address;
    socket_received_address_size_00f48b90 = saved_size;
    current_socket_index_00f48b94 = saved_index;
    network_counter_00f48e98 = saved_pending;
}

}
