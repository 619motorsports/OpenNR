#include "loopback_fields.h"
#include "core/game_server.h"

namespace nr2003::network {
// NR2003.exe 005CEEB0, 148 bytes. The size comparisons are unsigned.
__declspec(noinline) void __cdecl configure_loopback_005ceeb0() {
    if (loopback_server_frequency_00753e8c < 1) loopback_server_frequency_00753e8c = 1;
    const auto server_bytes = loopback_server_packet_size_00753e90;
    if (server_bytes < 20) loopback_server_packet_size_00753e90 = 20;
    else if (server_bytes > 0x404) loopback_server_packet_size_00753e90 = 0x404;
    if (loopback_client_frequency_00753e94 < 1) loopback_client_frequency_00753e94 = 1;
    const auto client_bytes = loopback_client_packet_size_00753e98;
    if (client_bytes < 20) {
        loopback_client_packet_size_00753e98 = 20;
        loopback_field<std::uint8_t>(loopback_client_data_00f5bc00, 0x631) = 0;
        loopback_field<std::uint8_t>(loopback_server_data_00f5c288, 0x631) = 0;
        loopback_started_00f5c94a = 1;
        return;
    }
    if (client_bytes > 0x214) loopback_client_packet_size_00753e98 = 0x214;
    loopback_started_00f5c94a = 1;
    loopback_field<std::uint8_t>(loopback_client_data_00f5bc00, 0x631) = 0;
    loopback_field<std::uint8_t>(loopback_server_data_00f5c288, 0x631) = 0;
}
// NR2003.exe 005CEF50, 8 bytes.
__declspec(noinline) void __cdecl stop_loopback_005cef50() { loopback_started_00f5c94a = 0; }

// NR2003.exe 005CEF60, 422 bytes. Keep every live descriptor reload.
__declspec(noinline) std::int32_t __cdecl create_loopback_client_005cef60(void* volatile input_output) {
    loopback_field<std::uint32_t>(&loopback_client_00f5c240, 0) = 1;
    loopback_field<SocketDispatch*>(&loopback_client_00f5c240, 4) = &loopback_dispatch_00753e38.prefix;
    loopback_field<void*>(&loopback_client_00f5c240, 8) = loopback_client_data_00f5bc00;
    loopback_field<std::uint8_t>(loopback_client_data_00f5bc00, 0x631) = 1;
    loopback_field<std::uint8_t>(loopback_client_data_00f5bc00, 0x632) = 0;
    loopback_field<std::uint32_t>(loopback_client_data_00f5bc00, 0) = 0;
    set_packet_count_005c3670(loopback_client_data_00f5bc00 + 0x621, 0x11);
    auto* data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    auto parameter = loopback_field<std::uint8_t>(const_cast<std::int32_t*>(&loopback_client_frequency_00753e94), 0);
    auto previous = loopback_field<std::uint16_t>(data, 0x621);
    loopback_field<std::uint16_t>(data, 0x621) = static_cast<std::uint16_t>(previous ^ (((parameter << 8) ^ previous) & 0xF00u));
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    auto frequency = static_cast<std::uint32_t>(loopback_server_frequency_00753e8c);
    previous = loopback_field<std::uint16_t>(data, 0x621);
    loopback_field<std::uint16_t>(data, 0x621) = static_cast<std::uint16_t>((previous & 0xFFFu) ^ (frequency << 12));
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    parameter = loopback_field<std::uint8_t>(const_cast<std::int32_t*>(&loopback_client_frequency_00753e94), 0);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>(previous ^ ((previous ^ parameter) & 0xFu));
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    frequency = static_cast<std::uint32_t>(loopback_server_frequency_00753e8c);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>(previous ^ (((frequency << 4) ^ previous) & 0xF0u));
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>((previous & 0xF1FFu) | 0x100u);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>((previous & 0xFFFu) | 0x1000u);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    loopback_field<std::uint16_t>(data, 0x625) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_client_packet_size_00753e98), 0);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    loopback_field<std::uint16_t>(data, 0x627) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_server_packet_size_00753e90), 0);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    loopback_field<std::uint16_t>(data, 0x629) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_client_packet_size_00753e98), 0);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    loopback_field<std::uint16_t>(data, 0x62B) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_server_packet_size_00753e90), 0);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    loopback_field<std::uint16_t>(data, 0x62D) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_client_packet_size_00753e98), 0);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    loopback_field<std::uint16_t>(data, 0x62F) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_server_packet_size_00753e90), 0);
    data = loopback_field<void*>(&loopback_client_00f5c240, 8);
    auto* output = input_output;
    loopback_field<std::uint8_t>(data, 0x620) = 0;
    loopback_field<SocketObject*>(output, 0) = &loopback_client_00f5c240;
    return 1;
}
// NR2003.exe 005CF110 and 005CF2C0, 15 bytes each.
__declspec(noinline) void __cdecl release_loopback_client_005cf110(SocketObject* object) {
    loopback_field<std::uint8_t>(loopback_field<void*>(object, 8), 0x631) = 0;
}
__declspec(noinline) void __cdecl release_loopback_server_005cf2c0(SocketObject* object) {
    loopback_field<std::uint8_t>(loopback_field<void*>(object, 8), 0x631) = 0;
}
}

namespace nr2003::core {
using namespace nr2003::network;
// NR2003.exe 005CF120, 405 bytes. This is the existing canonical core declaration.
__declspec(noinline) std::int32_t __cdecl prepare_game_server_channel_005cf120(void* volatile input_output) {
    loopback_field<std::uint32_t>(&loopback_server_00f5c234, 0) = 1;
    loopback_field<SocketDispatch*>(&loopback_server_00f5c234, 4) = &loopback_dispatch_00753e38.prefix;
    loopback_field<void*>(&loopback_server_00f5c234, 8) = loopback_server_data_00f5c288;
    loopback_field<std::uint8_t>(loopback_server_data_00f5c288, 0x631) = 1;
    loopback_field<std::uint8_t>(loopback_server_data_00f5c288, 0x632) = 0;
    loopback_field<std::uint32_t>(loopback_server_data_00f5c288, 0) = 0;
    set_packet_count_005c3670(loopback_server_data_00f5c288 + 0x621, 0x11);
    auto* data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    auto parameter = loopback_field<std::uint8_t>(const_cast<std::int32_t*>(&loopback_server_frequency_00753e8c), 0);
    auto previous = loopback_field<std::uint16_t>(data, 0x621);
    loopback_field<std::uint16_t>(data, 0x621) = static_cast<std::uint16_t>(previous ^ (((parameter << 8) ^ previous) & 0xF00u));
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    auto frequency = static_cast<std::uint32_t>(loopback_client_frequency_00753e94);
    previous = loopback_field<std::uint16_t>(data, 0x621);
    loopback_field<std::uint16_t>(data, 0x621) = static_cast<std::uint16_t>((previous & 0xFFFu) ^ (frequency << 12));
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    parameter = loopback_field<std::uint8_t>(const_cast<std::int32_t*>(&loopback_server_frequency_00753e8c), 0);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>(previous ^ ((previous ^ parameter) & 0xFu));
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    frequency = static_cast<std::uint32_t>(loopback_client_frequency_00753e94);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>(previous ^ (((frequency << 4) ^ previous) & 0xF0u));
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>((previous & 0xF1FFu) | 0x100u);
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    previous = loopback_field<std::uint16_t>(data, 0x623);
    loopback_field<std::uint16_t>(data, 0x623) = static_cast<std::uint16_t>((previous & 0xFFFu) | 0x1000u);
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    loopback_field<std::uint16_t>(data, 0x625) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_server_packet_size_00753e90), 0);
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    loopback_field<std::uint16_t>(data, 0x627) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_client_packet_size_00753e98), 0);
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    loopback_field<std::uint16_t>(data, 0x629) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_server_packet_size_00753e90), 0);
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    loopback_field<std::uint16_t>(data, 0x62B) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_client_packet_size_00753e98), 0);
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    loopback_field<std::uint16_t>(data, 0x62D) = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_server_packet_size_00753e90), 0);
    data = loopback_field<void*>(&loopback_server_00f5c234, 8);
    const auto last_size = loopback_field<std::uint16_t>(const_cast<std::uint32_t*>(&loopback_client_packet_size_00753e98), 0);
    auto* output = input_output;
    loopback_field<std::uint16_t>(data, 0x62F) = last_size;
    loopback_field<SocketObject*>(output, 0) = &loopback_server_00f5c234;
    return 1;
}
}
