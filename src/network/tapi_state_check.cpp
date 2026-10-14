#include "tapi_teardown.h"
#include "tapi_service.h"
#include "tapi_identity.h"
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
    const std::uint32_t shutdown_states[] = {0, 1, 2, 3, 4, UINT32_MAX};
    for (const auto state : shutdown_states) {
        set_tapi_state_005ca1f0(socket, state);
        set_tapi_phase_005ca210(socket, 7);
        tapi_data(socket)[tapi_field::terminal_flag] = 0x5A;
        expected = *socket->data;
        assert(tapi_state_005c9af0(socket) == state);
        reinterpret_cast<std::uint8_t*>(&expected)[tapi_field::terminal_flag] = 1;
        if (state != 4) {
            write_tapi_field(reinterpret_cast<std::uint8_t*>(&expected), tapi_field::state, std::uint32_t{3});
            write_tapi_field(reinterpret_cast<std::uint8_t*>(&expected), tapi_field::phase, std::uint32_t{0});
        }
        request_tapi_shutdown_005c8d00(socket);
        assert(tapi_state_005c9af0(socket) == (state == 4 ? 4u : 3u));
        assert(std::memcmp(socket->data, &expected, sizeof(expected)) == 0);
        assert(std::memcmp(socket, &acquired_object, sizeof(acquired_object)) == 0);
    }
    const std::uint32_t phases[] = {0, 1, 2, 3, UINT32_MAX};
    for (const auto value : phases) {
        std::memcpy(&expected.phase, &value, sizeof(value));
        set_tapi_phase_005ca210(socket, value);
        assert(tapi_phase_005ca220(socket) == value);
        assert(std::memcmp(socket->data, &expected, sizeof(expected)) == 0);
        assert(std::memcmp(socket, &acquired_object, sizeof(acquired_object)) == 0);
    }
    for (const auto state : shutdown_states) {
        set_comm_state_005cbb90(socket, state);
        write_tapi_field(reinterpret_cast<std::uint8_t*>(&expected), 0, state);
        write_tapi_field(reinterpret_cast<std::uint8_t*>(&expected), 4, std::uint32_t{0});
        assert(std::memcmp(socket->data, &expected, sizeof(expected)) == 0);
        for (const auto phase : phases) {
            set_comm_phase_005cbbb0(socket, phase);
            write_tapi_field(reinterpret_cast<std::uint8_t*>(&expected), 4, phase);
            assert(comm_phase_005cbbc0(socket) == phase);
            assert(std::memcmp(socket->data, &expected, sizeof(expected)) == 0);
            assert(std::memcmp(socket, &acquired_object, sizeof(acquired_object)) == 0);
        }
    }
    const auto saved_status = tapi_call_status_api_00f9db04;
    const auto saved_error = GetLastError();
    tapi_call_status_api_00f9db04 = UINTPTR_MAX;
    std::uint8_t guarded_idle[] = {0xA5, 0xC3, 0x5A};
    assert(read_tapi_idle_state_005ca0b0(socket, &guarded_idle[1]) == 0);
    assert(guarded_idle[0] == 0xA5 && guarded_idle[1] == 0xC3 && guarded_idle[2] == 0x5A);
    assert(std::memcmp(socket->data, &expected, sizeof(expected)) == 0);
    assert(std::memcmp(socket, &acquired_object, sizeof(acquired_object)) == 0);
    tapi_call_status_api_00f9db04 = saved_status;
    SetLastError(saved_error);
    std::memcpy(socket_data_storage_00f48eb8, saved_data, sizeof(saved_data));
    std::memcpy(socket_object_storage_00f540c8, saved_objects, sizeof(saved_objects));
}

}
