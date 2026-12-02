#include "tapi_connection_begin.h"
#include "tapi_pool.h"
#include <initializer_list>

// === src/network/tapi_connection_begin.cpp ===
namespace nr2003::network {

void __cdecl begin_tapi_connection_005c8b20(SocketObject* socket) {
    set_tapi_state_005ca1f0(socket, 1);
    auto* data = tapi_data(socket);
    const auto device_offset = read_tapi_field<std::uint32_t>(data, 0x5D) * 0xC0;
    auto* device = tapi_device_storage_00f54300 + device_offset;
    const auto result = tapi_open_line_006c1321(tapi_application_00f5759c,
        read_tapi_field<std::uint32_t>(device, 0), data + 0x99,
        read_tapi_field<std::uint32_t>(device, 0xBC), 0,
        reinterpret_cast<std::uintptr_t>(socket), 4, 0x10, nullptr);
    if (result == 0) {
        data = tapi_data(socket);
        data[0xA] = 1;
        const auto line = read_tapi_field<std::uint32_t>(data, 0x99);
        if (tapi_set_status_messages_006c1fe1(line, 1, 0) != 0) {
            tapi_close_line_006bf5fc(line);
            write_tapi_field(data, 0x99, std::uint32_t{0});
            data[0xA] = 0;
        } else if (!tapi_line_unavailable_005c9ce0(line) &&
                   acquire_tapi_comm_handle_005c9c60(socket) == 1 &&
                   configure_tapi_comm_005c9d50(socket) == 1) {
            if (tapi_data(socket)[0xA6] == 0) {
                if (dial_tapi_call_005c8c60(socket) != 1) {
                    restore_tapi_comm_005c9ec0(socket);
                } else {
                    report_socket_005c2ff0(socket, 0x414, nullptr);
                    return;
                }
            } else {
                if (connection_log_flag_00f45ed9 != 0)
                    report_socket_005c2ff0(socket, 0x414, nullptr);
                return;
            }
        }
    }
    if (report_tapi_events(socket)) report_socket_005c2ff0(socket, 0x41F, nullptr);
    set_socket_error_005c3170(socket, 0x41F);
    set_tapi_state_005ca1f0(socket, 4);
    tapi_data(socket)[0xC] = 1;
}

}

// === src/network/tapi_connection_create.cpp ===
namespace nr2003::network {

std::int32_t __cdecl create_tapi_connection_005c8990(SocketObject** output, const std::uint8_t* configuration) {
    const auto device = read_tapi_field<std::uint32_t>(configuration, 0);
    if (device >= tapi_device_count_00f575a0) return 0;
    *output = nullptr;
    auto* socket = acquire_tapi_object_005ca1a0();
    if (!socket) return 0;
    const auto event = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    auto* data = tapi_data(socket);
    write_tapi_field(data, 0xC1, event);
    if (!event) return 0;

    write_tapi_field(data, 0x5D, device);
    write_tapi_field(data, 0x19, std::uint32_t{0x44});
    write_tapi_field(data, 0x1D, std::uint32_t{0x44});
    data[0xA5] = 1;
    data[8] = 1;
    data[9] = 0;
    data[0xA] = 0;
    write_tapi_field(data, 0, std::uint32_t{0});
    write_tapi_field(data, 4, std::uint32_t{0});
    data[0xC] = 0;
    write_tapi_field(data, 0x99, std::uint32_t{0});
    data[0xB] = 0;
    data[0xAC] = 0;
    for (const auto offset : {0xAD, 0xB1, 0xB5, 0xB9})
        write_tapi_field(data, offset, std::uint32_t{0});
    write_tapi_field(data, 0xBD, read_tapi_field<HANDLE>(data, 0xC1));
    for (const auto offset : {0x4C9, 0x4CD, 0x4D1, 0x4D5, 0x4D9})
        write_tapi_field(data, offset, std::uint32_t{0});
    write_tapi_field(data, 0x4C5, std::uint32_t{0});
    socket->unknown = reinterpret_cast<void*>(std::uintptr_t{4});
    std::memset(data + 0xC5, 0xFF, 0x400);
    socket->dispatch = &tapi_dispatch_00753928;
    write_tapi_field(data, 0x8DD, std::uint32_t{0});
    write_tapi_field(data, 0x8EA, std::uint32_t{0});
    write_tapi_field(data, 0x8EE, std::uint32_t{0});
    data[0x8E9] = 0;
    std::memset(data + 0x4DD, 0xFF, 0x400);
    for (unsigned offset = 0; offset != 60; offset += 4)
        write_tapi_field(data, 0x21 + offset, read_tapi_field<std::uint32_t>(configuration, offset));
    *output = socket;
    return 1;
}

}

// === src/network/tapi_connection_destroy.cpp ===
namespace nr2003::network {

void __cdecl destroy_tapi_connection_005c8ac0(SocketObject* socket) {
    auto* data = tapi_data(socket);
    data[8] = 0;
    write_tapi_field(data, 0x99, std::uint32_t{0});
    CloseHandle(read_tapi_field<HANDLE>(data, 0xC1));
    write_tapi_field(data, 0xC1, static_cast<HANDLE>(nullptr));
}

}
