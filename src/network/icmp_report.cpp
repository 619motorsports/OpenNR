#include "socket_service.h"
#include "icmp_text.h"

#include <cstdio>
#include <cstring>

namespace nr2003 {
namespace network {

namespace {

template<class T> T packet_field(const std::uint8_t* packet, std::size_t offset) {
    T value;
    std::memcpy(&value, packet + offset, sizeof(value));
    return value;
}

}

void __cdecl report_icmp_005c5f70(SocketObject* object, const std::uint8_t* packet) {
    if (object->data->mode != 0 && network_log_flag_00f45eda == 0) {
        return;
    }
    const auto sender = ntohl(packet_field<u_long>(packet, 0xC));
    const char* type_text;
    const char* code_text;
    icmp_text_005cf740(&type_text, &code_text, packet[0x14], packet[0x15]);
    char message[256];
    std::sprintf(message, "ICMP> %d.%d.%d.%d says %s---%s.", sender >> 24,
                 sender >> 16 & 0xFF, sender >> 8 & 0xFF, sender & 0xFF, type_text, code_text);
    report_socket_text_005c3030(object, message);
    if (packet[0x14] == 3) {
        const auto source = ntohl(packet_field<u_long>(packet, 0x28));
        const auto destination = ntohl(packet_field<u_long>(packet, 0x2C));
        const auto destination_port = ntohs(packet_field<u_short>(packet, 0x32));
        const auto source_port = ntohs(packet_field<u_short>(packet, 0x30));
        const auto length = static_cast<int>(ntohs(packet_field<u_short>(packet, 0x1E))) - 0x14;
        const auto protocol = protocol_text_005cfc40(packet[0x25]);
        std::sprintf(message, "      re: %s[%d] from %d.%d.%d.%d:%d to %d.%d.%d.%d:%d",
                     protocol, length, source >> 24, source >> 16 & 0xFF, source >> 8 & 0xFF,
                     source & 0xFF, source_port, destination >> 24, destination >> 16 & 0xFF,
                     destination >> 8 & 0xFF, destination & 0xFF, destination_port);
        report_socket_text_005c3030(object, message);
    }
}

}
}
