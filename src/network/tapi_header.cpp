#include "tapi_pool.h"

namespace nr2003::network {

std::uint32_t __cdecl tapi_send_capacity_005c9b00(SocketObject* socket) {
    return read_tapi_field<std::uint32_t>(tapi_data(socket), 0xAF6) & 0xFFFF;
}

std::uint32_t __cdecl tapi_receive_size_005c9b20(SocketObject* socket) {
    return read_tapi_field<std::uint16_t>(tapi_data(socket), 0xAF8);
}

std::int32_t __cdecl tapi_send_interval_005c9b40(SocketObject* socket) {
    return tapi_data(socket)[0xAF3] & 0xF;
}

std::int32_t __cdecl tapi_receive_interval_005c9b60(SocketObject* socket) {
    return read_tapi_field<std::uint16_t>(tapi_data(socket), 0xAF2) >> 12;
}

void __cdecl write_tapi_header_005c9b80(SocketObject* socket, std::uint8_t* output) {
    auto* header = tapi_data(socket) + 0xAF2;
    for (unsigned offset = 0; offset != 16; offset += 4)
        write_tapi_field(output, offset, read_tapi_field<std::uint32_t>(header, offset));
}

void __cdecl read_tapi_header_005c9bb0(SocketObject* socket, std::uint8_t* header) {
    auto* data = tapi_data(socket);
    const auto requested_interval = (read_tapi_field<std::uint16_t>(header, 2) >> 4) & 0xF;
    const auto current_interval = data[0xAF3] & 0xF;
    if (requested_interval != current_interval && requested_interval >= (data[0xAF5] & 0xF)) {
        const auto word = read_tapi_field<std::uint16_t>(data, 0xAF2);
        write_tapi_field(data, 0xAF2, static_cast<std::uint16_t>((word & 0xF0FF) | (requested_interval << 8)));
    }
    const auto requested_capacity = read_tapi_field<std::uint16_t>(header, 0xA);
    const auto current_capacity = read_tapi_field<std::uint32_t>(data, 0xAF6) & 0xFFFF;
    if (requested_capacity != current_capacity && requested_capacity <= (read_tapi_field<std::uint32_t>(data, 0xAFE) & 0xFFFF))
        write_tapi_field(data, 0xAF6, requested_capacity);
}

}
