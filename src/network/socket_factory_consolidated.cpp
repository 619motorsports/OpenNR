#include "../platform/ptr32.h"
#include "socket_factory.h"
#include "context_protocol.h"
#include "internet_client_fields.h"
#include <intrin.h>

// === src/network/socket_factory.cpp ===
namespace nr2003::network {
// Main 005C51F0, 442 bytes. Preserve late homes and forward DWORD copies.
int __cdecl create_socket_object_005c51f0(SocketObject**, const SocketAddressList*) {
    using Word = std::uint32_t;
    using Half = std::uint16_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto output = home[0];
    client_field<Word>(reinterpret_cast<void*>(output), 0) = 0;
    const auto configuration = home[1];
    const auto count = static_cast<std::int32_t>(
        client_field<Word>(reinterpret_cast<void*>(configuration), 0));
    Word checked = 0;
    auto cursor = configuration + 8u;
    while (static_cast<std::int32_t>(checked) < count) {
        const auto family = client_field<Word>(reinterpret_cast<void*>(cursor), 0);
        if (family == 0 && static_cast<std::uint8_t>(ipv4_available_005c7d30()) == 0)
            break;
        if (family == 1 && static_cast<std::uint8_t>(ipx_available_005c7e70()) == 0)
            break;
        ++checked;
        cursor += 0x12u;
    }
    if (checked != static_cast<Word>(count))
        return 0;
    auto* const object = acquire_socket_object_005c6ca0();
    if (object == nullptr)
        return 0;
    const auto data = client_field<Word>(object, 8);
    auto* const fields = reinterpret_cast<void*>(data);
    client_field<Word>(fields, 8) = 0xffffffffu;
    client_field<std::uint8_t>(fields, 0xf4) = 1;
    client_field<std::uint8_t>(fields, 0xf5) = 1;
    client_field<std::uint8_t>(fields, 0xf6) = 0;
    client_field<Word>(object, 0) = 2;
    client_field<Word>(object, 4) = nr::platform::ptr_to_u32(&socket_dispatch_00753118);
    client_field<Word>(fields, 0xe8) = 0xffffffffu;
    auto* const packet = reinterpret_cast<std::uint8_t*>(data + 0xa4u);
    set_packet_count_005c3670(packet, 0x11);
    const auto frequency = client_field<std::uint8_t>(packet_config_0075316c, 0x10);
    auto header = client_field<Half>(packet, 0);
    client_field<Half>(packet, 0) = static_cast<Half>(
        header ^ (((static_cast<Word>(frequency) << 8) ^ header) & 0xf00u));
    auto parameters = client_field<Half>(fields, 0xa6);
    const auto packet_count = client_field<Word>(packet_config_0075316c, 0x18);
    client_field<Half>(fields, 0xa6) = static_cast<Half>(
        ((parameters & 0xf2f0u) ^ (frequency & 0xfu)) | 0x200u);
    auto value = client_field<Word>(packet_config_0075316c, 0x14);
    client_field<Half>(fields, 0xa8) = static_cast<Half>(value);
    client_field<Half>(fields, 0xac) = static_cast<Half>(value);
    client_field<Half>(fields, 0xb0) = 0x304;
    header = client_field<Half>(packet, 0);
    client_field<Half>(packet, 0) = static_cast<Half>(
        (header & 0xfffu) ^ (packet_count << 12));
    parameters = client_field<Half>(fields, 0xa6);
    const auto source = home[1];
    value = client_field<Word>(packet_config_0075316c, 0x1c);
    client_field<Half>(fields, 0xa6) = static_cast<Half>(
        ((parameters & 0xf0fu) ^ ((packet_count & 0xfu) << 4)) | 0x2000u);
    client_field<Half>(fields, 0xaa) = static_cast<Half>(value);
    client_field<Half>(fields, 0xae) = static_cast<Half>(value);
    client_field<Half>(fields, 0xb2) = 0x304;
    for (Word offset = 0; offset != 0x94u; offset += 4u) {
        const auto word = client_field<Word>(reinterpret_cast<void*>(source), offset);
        client_field<Word>(reinterpret_cast<void*>(data + 0x10u), offset) = word;
    }
    set_socket_state_005c6b70(object, 0);
    const auto current = client_field<Word>(object, 8);
    auto* const destination = reinterpret_cast<void*>(current);
    for (Word offset = 0xb8; offset != 0xd8; offset += 4u)
        client_field<Word>(destination, offset) = 0;
    const auto final_output = home[0];
    client_field<Word>(destination, 0xd8) = 0;
    client_field<Word>(reinterpret_cast<void*>(final_output), 0) = nr::platform::ptr_to_u32(object);
    client_field<Word>(destination, 0xdc) = 0;
    client_field<Word>(destination, 0xe0) = 0;
    client_field<Word>(destination, 0xe4) = 0;
    return 1;
}
}

// === src/network/socket_factory_availability.cpp ===
namespace nr2003::network {

// Main 005C7D30..005C7D53 reads the address count only after both byte flags.
__declspec(noinline) int __cdecl ipv4_available_005c7d30() {
    return *static_cast<const volatile std::uint8_t*>(&network_started_00f542cc) != 0 &&
        *static_cast<const volatile std::uint8_t*>(&ipv4_ready_00f542cd) != 0 &&
        *static_cast<const volatile std::int32_t*>(&ipv4_count_00f542d0) > 0;
}

// Main 005C7E70..005C7E93 retains the corresponding IPX flag and signed count.
__declspec(noinline) int __cdecl ipx_available_005c7e70() {
    return *static_cast<const volatile std::uint8_t*>(&network_started_00f542cc) != 0 &&
        *static_cast<const volatile std::uint8_t*>(&ipx_ready_00f542d4) != 0 &&
        *static_cast<const volatile std::int32_t*>(&ipx_count_00f542d8) > 0;
}

}

// === src/network/socket_factory_dispatch.cpp ===
namespace nr2003::network {

SocketDispatch socket_dispatch_00753118{
    {reinterpret_cast<void*>(socket_parameter_005c53f0), reinterpret_cast<void*>(socket_parameter_005c5400)},
    reinterpret_cast<SocketPredicate>(socket_progress_005c5410),
    socket_state_005c5450,
    socket_send_capacity_005c5460,
    socket_receive_size_005c5480,
    socket_send_interval_005c54a0,
    socket_receive_interval_005c54c0,
    write_socket_header_005c54e0,
    read_socket_header_005c5510,
    socket_send_buffer_005c55a0,
    socket_receive_buffer_005c55b0,
    begin_socket_005c55c0,
    close_socket_object_005c5680,
    force_close_socket_005c56f0,
    socket_ready_005c5750,
    send_packet_005c5770,
    receive_packet_005c5930,
    socket_first_tick_005c60d0,
    socket_second_tick_005c6340
};

}
