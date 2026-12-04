#include "tapi_pool.h"
#include "context_protocol.h"

namespace nr2003::network {

std::int32_t __cdecl create_tapi_client_005c8870(SocketObject** output, const std::uint8_t* configuration) {
    const auto result = create_tapi_connection_005c8990(output, configuration);
    if (result != 1) return result;
    auto* data = tapi_data(*output);
    auto* header = data + 0xAF2;
    data[0xA6] = 0;
    set_packet_count_005c3670(header, 0x11);
    const auto low = header[0];
    write_tapi_field(header, 2, std::uint16_t{0x2222});
    write_tapi_field(header, 0, static_cast<std::uint16_t>(low | 0x2200));
    write_tapi_field(header, 4, read_tapi_field<std::uint16_t>(data, 0x1D));
    write_tapi_field(header, 6, read_tapi_field<std::uint16_t>(data, 0x19));
    write_tapi_field(header, 8, read_tapi_field<std::uint16_t>(data, 0x1D));
    write_tapi_field(header, 0xA, read_tapi_field<std::uint16_t>(data, 0x19));
    write_tapi_field(header, 0xC, std::uint16_t{0x200});
    write_tapi_field(header, 0xE, std::uint16_t{0x200});
    return result;
}

std::int32_t __cdecl create_tapi_server_005c8900(SocketObject** output, const std::uint8_t* configuration) {
    const auto result = create_tapi_connection_005c8990(output, configuration);
    if (result != 1) return result;
    auto* data = tapi_data(*output);
    auto* header = data + 0xAF2;
    data[0xA6] = static_cast<std::uint8_t>(result);
    set_packet_count_005c3670(header, 0x11);
    const auto low = header[0];
    write_tapi_field(header, 2, std::uint16_t{0x2222});
    write_tapi_field(header, 0, static_cast<std::uint16_t>(low | 0x2200));
    write_tapi_field(header, 4, read_tapi_field<std::uint16_t>(data, 0x19));
    write_tapi_field(header, 6, read_tapi_field<std::uint16_t>(data, 0x1D));
    write_tapi_field(header, 8, read_tapi_field<std::uint16_t>(data, 0x19));
    write_tapi_field(header, 0xA, read_tapi_field<std::uint16_t>(data, 0x1D));
    write_tapi_field(header, 0xC, std::uint16_t{0x200});
    write_tapi_field(header, 0xE, std::uint16_t{0x200});
    return result;
}

}
