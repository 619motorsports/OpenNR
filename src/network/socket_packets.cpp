#include "socket_packets.h"
#include "crc32.h"

#include <cstdio>

namespace nr2003 {
namespace network {

std::uint8_t receive_error_flag_00753194 = 1;
std::uint8_t send_error_flag_00753195 = 1;
SocketReceiver socket_receiver_007530d8 = receive_socket_005c5ae0;

bool __cdecl send_packet_005c5770(SocketObject* object, std::uint32_t length) {
    append_packet_crc_005c5890(object->data->packet, &length);
    int result;
    if (object->dispatch->state(object) == 1 && socket_phase_005c6ba0(object) == 1) {
        auto* data = object->data;
        const auto socket = data->mode == 0 ? data->socket : sockets_00f48b60[data->socket_index];
        result = sendto(socket, reinterpret_cast<char*>(data->packet), static_cast<int>(length),
                        0, &data->destination, 0x10);
    } else {
        auto* data = object->data;
        result = send(data->socket, reinterpret_cast<char*>(data->packet), static_cast<int>(length), 0);
    }
    if (result != SOCKET_ERROR && static_cast<std::uint32_t>(result) == length) {
        return true;
    }
    char error[32];
    std::sprintf(error, "%d", WSAGetLastError());
    if (send_error_flag_00753195 == 0) {
        set_socket_error_005c3170(object, 0x40E);
        set_socket_state_005c6b70(object, 4);
    }
    if (object->data->mode == 0 || network_log_flag_00f45eda != 0) {
        report_socket_005c2ff0(object, 0x40E, error);
    }
    return false;
}

bool __cdecl receive_packet_005c5930(SocketObject* object, std::uint32_t* length) {
    if (object->dispatch->state(object) == 4 ||
        !socket_receiver_007530d8(object->data->packet, length, object, 0x308)) {
        return false;
    }
    auto* data = object->data;
    const auto accepted = accept_packet_crc_005c5a00(data->packet, length) & 0xFFu;
    const auto mode = data->mode;
    if (accepted) {
        if (mode != 0 && object->dispatch->state(object) == 2 && socket_phase_005c6ba0(object) == 0) {
            if (compare_packet_text_006d8090(object->data->packet, "I am a Papyrus MP Client", 0x19) == 0) {
                return false;
            }
            set_socket_phase_005c6b90(object, 1);
        }
        return true;
    }
    if (mode == 0 || network_log_flag_00f45eda != 0) {
        report_socket_005c2ff0(object, 0x3FA, nullptr);
    }
    return false;
}

bool __cdecl receive_socket_005c5ae0(std::uint8_t* bytes, std::uint32_t* length,
                                   SocketObject* object, int capacity) {
    service_socket_005c5cc0(object);
    auto* data = object->data;
    const auto socket = data->socket;
    u_long available;
    const auto queried = ioctlsocket(socket, FIONREAD, &available);
    char error[32];
    if (queried != SOCKET_ERROR) {
        if (available == 0) {
            return false;
        }
        WSASetLastError(0);
        const auto result = recv(socket, reinterpret_cast<char*>(bytes), capacity, 0);
        *length = static_cast<std::uint32_t>(result);
        if (result != SOCKET_ERROR) {
            const auto last_error = WSAGetLastError();
            if (last_error == 0) {
                return result > 0;
            }
            if (data->mode == 0 || network_log_flag_00f45eda != 0) {
                if (last_error == WSAEMSGSIZE) {
                    report_socket_005c2ff0(object, 0x3F7, nullptr);
                } else {
                    std::sprintf(error, "%d", WSAGetLastError());
                    report_socket_005c2ff0(object, 0x40E, error);
                }
            }
            if (receive_error_flag_00753194 == 0) {
                set_socket_error_005c3170(object, 0x40E);
                set_socket_state_005c6b70(object, 4);
            }
            return false;
        }
    }
    if (receive_error_flag_00753194 == 0) {
        set_socket_error_005c3170(object, 0x40E);
        set_socket_state_005c6b70(object, 4);
    }
    if (object->data->mode != 0 && network_log_flag_00f45eda == 0) {
        return false;
    }
    const auto last_error = WSAGetLastError();
    if (queried != SOCKET_ERROR && last_error == WSAEMSGSIZE) {
        report_socket_005c2ff0(object, 0x3F7, nullptr);
        return false;
    }
    const auto reported_error = queried == SOCKET_ERROR ? last_error : WSAGetLastError();
    std::sprintf(error, "%d", reported_error);
    report_socket_005c2ff0(object, 0x40E, error);
    return false;
}

}
}
