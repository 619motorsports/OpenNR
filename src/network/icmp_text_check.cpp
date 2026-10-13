#include "icmp_text.h"
#include "socket_port.h"

#include <cassert>
#include <cstring>

namespace nr2003 {
namespace network {

void check_icmp_text() {
    const auto previous_buffers = icmp_text_buffers_00f5c94c;
    char previous_codes[sizeof(icmp_numeric_codes_00fae580)];
    std::memcpy(previous_codes, icmp_numeric_codes_00fae580, sizeof(previous_codes));
    const char* type;
    const char* code;
    icmp_text_005cf740(&type, &code, 0x103, 0x10F);
    assert(std::strcmp(type, "destination_unreachable") == 0);
    assert(std::strcmp(code, "precedence_cutoff_in_effect") == 0);
    icmp_text_005cf740(&type, &code, 5, 3);
    assert(std::strcmp(code, "redirect_for_type_of_service_and_host") == 0);
    icmp_text_005cf740(&type, &code, 11, 0);
    assert(std::strcmp(code, "time_to_live_equals_0_during_transmit") == 0);
    icmp_text_005cf740(&type, &code, 12, 1);
    assert(std::strcmp(code, "required_option_missing") == 0);
    icmp_text_005cf740(&type, &code, 0, 5);
    const auto echo_code = code;
    assert(code == icmp_numeric_codes_00fae580[0]);
    icmp_text_005cf740(&type, &code, 18, 9);
    assert(std::strcmp(type, "address_mask_reply") == 0);
    assert(std::strcmp(echo_code, "5") == 0 && std::strcmp(code, "9") == 0);
    icmp_text_005cf740(&type, &code, 255, 255);
    assert(type == icmp_text_buffers_00f5c94c.type && code == icmp_text_buffers_00f5c94c.code);
    assert(std::strcmp(type, "255") == 0 && std::strcmp(code, "255") == 0);
    assert(std::strcmp(unreachable_text_005cfa90(255), "255") == 0);
    assert(std::strcmp(redirect_text_005cfb60(255), "255") == 0);
    assert(std::strcmp(time_text_005cfbc0(255), "255") == 0);
    assert(std::strcmp(parameter_text_005cfc00(255), "255") == 0);
    assert(std::strcmp(protocol_text_005cfc40(1), "ICMP") == 0);
    assert(std::strcmp(protocol_text_005cfc40(2), "IGMP") == 0);
    assert(std::strcmp(protocol_text_005cfc40(6), "TCP") == 0);
    assert(std::strcmp(protocol_text_005cfc40(17), "UDP") == 0);
    const auto unknown_protocol = protocol_text_005cfc40(255);
    assert(unknown_protocol == icmp_text_buffers_00f5c94c.protocol);
    protocol_text_005cfc40(0);
    assert(std::strcmp(unknown_protocol, "0") == 0);
    icmp_text_buffers_00f5c94c = previous_buffers;
    std::memcpy(icmp_numeric_codes_00fae580, previous_codes, sizeof(previous_codes));
}

void check_socket_port() {
    const auto previous_started = network_started_00f542cc;
    const auto previous_ready = port_ready_00f542dc;
    const auto previous_value = port_value_00f542de;
    const auto previous_disabled = port_disabled_00f542e2;
    network_started_00f542cc = 0;
    port_ready_00f542dc = 0;
    port_value_00f542de = 0xFFFF;
    assert(socket_port_005c7ff0() == 0);
    network_started_00f542cc = 1;
    assert(socket_port_005c7ff0() == 0);
    port_ready_00f542dc = 1;
    assert(socket_port_005c7ff0() == 0xFFFF);
    assert(initialize_socket_port_005c7cc0() == 1 && port_value_00f542de == 0xFFFF);
    network_started_00f542cc = 0;
    assert(socket_port_005c7ff0() == 0);
    port_ready_00f542dc = 0;
    port_disabled_00f542e2 = 1;
    assert(initialize_socket_port_005c7cc0() == 0 && port_value_00f542de == 0xFFFF);
    network_started_00f542cc = previous_started;
    port_ready_00f542dc = previous_ready;
    port_value_00f542de = previous_value;
    port_disabled_00f542e2 = previous_disabled;
}

}
}
