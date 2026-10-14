#include "tapi_pool.h"
#include <initializer_list>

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
