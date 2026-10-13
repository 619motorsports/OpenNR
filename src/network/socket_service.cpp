#include "socket_service.h"
#include "crc32.h"

#include <cstdio>
#include <cstring>

namespace nr2003 {
namespace network {

std::uint8_t connection_log_flag_00f45ed9{};
std::uint8_t network_log_flag_00f45eda{};
SOCKET sockets_00f48b60[8]{};
std::int32_t socket_count_00f48b58{};

namespace {

template<class T> T field(const void* bytes, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(bytes) + offset, sizeof(value));
    return value;
}

}

void __cdecl service_socket_005c5cc0(SocketObject* object) {
    auto* data = object->data;
    data->poll_countdown = static_cast<std::int32_t>(static_cast<std::uint32_t>(data->poll_countdown) - 1);
    if (data->poll_countdown >= 0) {
        return;
    }
    data->poll_countdown = task_rate_005f7c50() >> 1;
    int socket_error = 0;
    int option_length = 4;
    char message[64];
    if (getsockopt(data->socket, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&socket_error), &option_length) == 0) {
        if (socket_error != 0) {
            std::sprintf(message, "getsockopt(SO_ERROR), ERROR! : %d, WSA %d", socket_error, WSAGetLastError());
            report_socket_005c2ff0(object, 0x40E, message);
        }
    } else {
        std::sprintf(message, "getsockopt(SO_ERROR) failed: WSA %d", WSAGetLastError());
        report_socket_005c2ff0(object, 0x40E, message);
    }
    data = object->data;
    if (data->icmp_socket == INVALID_SOCKET) {
        return;
    }
    u_long available;
    if (ioctlsocket(data->icmp_socket, FIONREAD, &available) == SOCKET_ERROR) {
        std::sprintf(message, "ioctlsocket(icmp_socket) failed: WSA %d", WSAGetLastError());
        report_socket_005c2ff0(object, 0x40E, message);
        return;
    }
    if (available == 0) {
        return;
    }
    WSASetLastError(0);
    sockaddr source;
    int source_length = 0x10;
    std::uint8_t packet[0x200];
    const auto received = recvfrom(data->icmp_socket, reinterpret_cast<char*>(packet), 0x200, 0,
                                  &source, &source_length);
    auto length = static_cast<std::uint32_t>(received);
    if (received == SOCKET_ERROR) {
        std::sprintf(message, "recvfrom on icmp_socket returned SOCKET_ERROR: WSA %d", WSAGetLastError());
        report_socket_005c2ff0(object, 0x40E, message);
        return;
    }
    if (received < 1) {
        report_socket_005c2ff0(object, 0x40E, "recvfrom on icmp_socket returned 0 bytes.");
        return;
    }
    if (!accept_packet_crc_005c5a00(packet, &length)) {
        if (data->mode == 0 || connection_log_flag_00f45ed9 != 0) {
            report_socket_005c2ff0(object, 0x3FA, nullptr);
        }
        return;
    }
    const auto type = packet[0x14];
    if (type == 3) {
        const auto remote_address = field<std::uint32_t>(data, 0xDC);
        if (field<std::uint32_t>(packet, 0xC) != remote_address ||
            field<std::uint32_t>(packet, 0x28) != field<std::uint32_t>(data, 0xBC) ||
            field<std::uint16_t>(packet, 0x30) != field<std::uint16_t>(data, 0xBA) ||
            field<std::uint32_t>(packet, 0x2C) != remote_address ||
            field<std::uint16_t>(packet, 0x32) != field<std::uint16_t>(data, 0xDA)) {
            return;
        }
    } else if (type != 4 && type != 0xC) {
        return;
    }
    if (data->mode == 0 || network_log_flag_00f45eda != 0) {
        report_socket_005c2ff0(object, 0x40E, nullptr);
    }
    report_icmp_005c5f70(object, packet);
    object->data->icmp_cooldown = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 2);
}

void __cdecl report_socket_005c2ff0(SocketObject* object, int code, const char* detail) {
    char message[128];
    format_network_message_00619640(message, 0x80, code, detail);
    report_socket_text_005c3030(object, message);
}

void __cdecl report_socket_text_005c3030(SocketObject* object, const char* message) {
    std::uint8_t* context;
    find_socket_context_005c3060(object, &context);
    if (context != nullptr) {
        append_socket_report_005c3130(context, message);
    }
}

void __cdecl set_socket_error_005c3170(SocketObject* object, int code) {
    std::uint8_t* context = nullptr;
    find_socket_context_005c3060(object, &context);
    if (context != nullptr) {
        std::memcpy(context + 0x1289, &code, sizeof(code));
    }
}

}
}
