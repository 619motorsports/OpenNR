#include "icmp_text.h"

#include <cstddef>
#include <cstdio>

namespace nr2003 {
namespace network {

static_assert(sizeof(IcmpTextBuffers) == 0x38, "ICMP text buffers size");
static_assert(offsetof(IcmpTextBuffers, code) == 0x30, "ICMP code buffer offset");
IcmpTextBuffers icmp_text_buffers_00f5c94c{};
char icmp_numeric_codes_00fae580[11][8]{};

const char* __cdecl unreachable_text_005cfa90(std::uint8_t code) {
    static const char* const labels[] = {
        "net_unreachable", "host_unreachable", "protocol_unreachable", "port_unreachable",
        "fragmentation_needed", "source_route_failed", "destination_network_unknown",
        "destination_host_unknown", "source_host_isolated",
        "destination_network_administratively_prohibited",
        "destination_host_administratively_prohibited", "network_unreachable_for_TOS",
        "host_unreachable_for_TOS", "communication_administratively_prohibited_by_filtering",
        "host_precedence_violation", "precedence_cutoff_in_effect"
    };
    if (code < 16) {
        return labels[code];
    }
    std::sprintf(icmp_text_buffers_00f5c94c.unreachable, "%d", code);
    return icmp_text_buffers_00f5c94c.unreachable;
}

const char* __cdecl redirect_text_005cfb60(std::uint8_t code) {
    static const char* const labels[] = {
        "redirect_for_network", "redirect_for_host", "redirect_for_type_of_service_and_network",
        "redirect_for_type_of_service_and_host"
    };
    if (code < 4) {
        return labels[code];
    }
    std::sprintf(icmp_text_buffers_00f5c94c.redirect, "%d", code);
    return icmp_text_buffers_00f5c94c.redirect;
}

const char* __cdecl time_text_005cfbc0(std::uint8_t code) {
    if (code == 0) {
        return "time_to_live_equals_0_during_transmit";
    }
    if (code == 1) {
        return "time_to_live_equals_0_during_reassembly";
    }
    std::sprintf(icmp_text_buffers_00f5c94c.time, "%d", code);
    return icmp_text_buffers_00f5c94c.time;
}

const char* __cdecl parameter_text_005cfc00(std::uint8_t code) {
    if (code == 0) {
        return "IP_header_bad";
    }
    if (code == 1) {
        return "required_option_missing";
    }
    std::sprintf(icmp_text_buffers_00f5c94c.parameter, "%d", code);
    return icmp_text_buffers_00f5c94c.parameter;
}

const char* __cdecl protocol_text_005cfc40(std::uint8_t protocol) {
    switch (protocol) {
    case 1: return "ICMP";
    case 2: return "IGMP";
    case 6: return "TCP";
    case 17: return "UDP";
    default:
        std::sprintf(icmp_text_buffers_00f5c94c.protocol, "%d", protocol);
        return icmp_text_buffers_00f5c94c.protocol;
    }
}

void __cdecl icmp_text_005cf740(const char** type_text, const char** code_text,
                               std::uint32_t type_argument, std::uint32_t code_argument) {
    const auto type = static_cast<std::uint8_t>(type_argument);
    const auto code = static_cast<std::uint8_t>(code_argument);
    int numeric_index;
    switch (type) {
    case 0: *type_text = "echo_reply"; numeric_index = 0; break;
    case 3: *type_text = "destination_unreachable"; *code_text = unreachable_text_005cfa90(code); return;
    case 4: *type_text = "source_quench"; numeric_index = 1; break;
    case 5: *type_text = "redirect"; *code_text = redirect_text_005cfb60(code); return;
    case 8: *type_text = "echo_request"; numeric_index = 2; break;
    case 9: *type_text = "router_advertisement"; numeric_index = 3; break;
    case 10: *type_text = "router_solicitation"; numeric_index = 4; break;
    case 11: *type_text = "time_exceeded"; *code_text = time_text_005cfbc0(code); return;
    case 12: *type_text = "parameter_problem"; *code_text = parameter_text_005cfc00(code); return;
    case 13: *type_text = "timestamp_request"; numeric_index = 5; break;
    case 14: *type_text = "timestamp_reply"; numeric_index = 6; break;
    case 15: *type_text = "information_request"; numeric_index = 7; break;
    case 16: *type_text = "information_reply"; numeric_index = 8; break;
    case 17: *type_text = "address_mask_request"; numeric_index = 9; break;
    case 18: *type_text = "address_mask_reply"; numeric_index = 10; break;
    default:
        std::sprintf(icmp_text_buffers_00f5c94c.type, "%d", type);
        std::sprintf(icmp_text_buffers_00f5c94c.code, "%d", code);
        *type_text = icmp_text_buffers_00f5c94c.type;
        *code_text = icmp_text_buffers_00f5c94c.code;
        return;
    }
    std::sprintf(icmp_numeric_codes_00fae580[numeric_index], "%d", code);
    *code_text = icmp_numeric_codes_00fae580[numeric_index];
}

}
}
