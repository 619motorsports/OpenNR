#include "communication.h"
#include "address_enumeration.h"

#include <array>
#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_communication_primitives() {
    assert(count16_005cebe0(UINT32_MAX) == 0xFFFF);
    assert(count16_005cebe0(0x10000) == 0);
    assert(count10_005cebb0(UINT32_MAX) == 0x3FF);
    assert(difference16_005cebc0(0, 0xFFFF) == 1);
    assert(difference16_005cebc0(0xFFFF, 0) == -1);
    assert(difference16_005cebc0(0x8000, 0) == -32768);
    assert(difference16_005cebc0(0x7FFF, 0) == 32767);
    for (std::uint32_t value = 0; value != 1024; ++value) {
        const auto expected = value < 512 ? static_cast<std::int32_t>(value) : static_cast<std::int32_t>(value) - 1024;
        assert(difference10_005ceb90(value, 0) == expected);
    }
    const auto previous_flag = contexts_initialized_00f45ed8;
    const auto previous_interrupt = core::task_signals_007559b8.interrupt_count;
    const auto previous_background = core::task_signals_007559b8.counter_bc;
    std::array<std::uint8_t, 0x23> previous_context;
    std::memcpy(previous_context.data(), primary_socket_context_00f0d698, previous_context.size());
    contexts_initialized_00f45ed8 = 0;
    assert(communication_query_005c3220() == 0);
    contexts_initialized_00f45ed8 = 1;
    set_context_state_005c3480(primary_socket_context_00f0d698, 256);
    assert(context_state_005c2d40(primary_socket_context_00f0d698) == 256);
    assert(primary_context_005c2d50() == primary_socket_context_00f0d698 && communication_query_005c3220() == 0);
    set_context_state_005c3480(primary_socket_context_00f0d698, 1);
    assert(primary_context_005c2d50() == primary_socket_context_00f0d698);
    assert(communication_query_005c3220() == 0);
    set_context_state_005c3480(primary_socket_context_00f0d698, 2);
    std::uint32_t baseline = 0xFFFE;
    std::uint32_t adjustment = 100;
    std::memcpy(primary_socket_context_00f0d698 + 0x1D, &baseline, 4);
    std::memcpy(primary_socket_context_00f0d698 + 0x19, &adjustment, 4);
    primary_socket_context_00f0d698[0x22] = 3;
    core::task_signals_007559b8.interrupt_count = 2;
    core::task_signals_007559b8.counter_bc = 110;
    assert(communication_query_005c3220() == 4);
    baseline = adjustment = 0;
    std::memcpy(primary_socket_context_00f0d698 + 0x1D, &baseline, 4);
    std::memcpy(primary_socket_context_00f0d698 + 0x19, &adjustment, 4);
    primary_socket_context_00f0d698[0x22] = 0;
    core::task_signals_007559b8.interrupt_count = 0;
    core::task_signals_007559b8.counter_bc = 511;
    assert(communication_query_005c3220() == -512);
    std::memcpy(primary_socket_context_00f0d698, previous_context.data(), previous_context.size());
    contexts_initialized_00f45ed8 = previous_flag;
    core::task_signals_007559b8.interrupt_count = previous_interrupt;
    core::task_signals_007559b8.counter_bc = previous_background;
}

void check_network_address_parsers() {
    const auto previous_disabled = port_disabled_00f542e2;
    port_disabled_00f542e2 = 0;
    std::uint32_t address = UINT32_MAX;
    std::uint16_t port = 99;
    assert(parse_ipv4_005c8050(&address, "127.0.0.1:65537tail", &port) == 1);
    assert(address == 0x7F000001 && port == 1);
    assert(parse_ipv4_005c8050(&address, ".1.2.3", nullptr) == 1 && address == 0x00010203);
    assert(parse_ipv4_005c8050(&address, "1..2.3", nullptr) == 1 && address == 0x01000203);
    assert(parse_ipv4_005c8050(&address, "4294967296.2.3.4", nullptr) == 1 && address == 0x00020304);
    assert(parse_ipv4_005c8050(&address, "1.2.3.4:bad", &port) == 1 && port == 0);
    assert(parse_ipv4_005c8050(&address, "1.2.3.256", nullptr) == 0 && address == 0);
    assert(parse_ipv4_005c8050(&address, "1.2.3.", nullptr) == 0 && address == 0);
    port_disabled_00f542e2 = 1;
    address = UINT32_MAX;
    port = 77;
    assert(parse_ipv4_005c8050(&address, "1.2.3.4", &port) == 0 && address == 0 && port == 77);
    port_disabled_00f542e2 = previous_disabled;
    std::int32_t digit;
    assert(parse_hex_digit_005c8220(&digit, 'F') == 1 && digit == 15);
    assert(parse_hex_digit_005c8220(&digit, 'a') == 1 && digit == 10);
    assert(parse_hex_digit_005c8220(&digit, '0') == 1 && digit == 0);
    assert(parse_hex_digit_005c8220(&digit, 'G') == 0 && digit == 14);
    std::uint8_t bytes[10];
    std::memset(bytes, 0xAA, sizeof(bytes));
    assert(parse_hex_bytes_005c81b0(bytes, "10Q0", 2) == 0 && bytes[0] == 0x10 && bytes[1] == 0xAA);
    assert(parse_hex_bytes_005c81b0(nullptr, ":ignored", 0) == 1);
    assert(parse_ipx_005c8160(bytes, "ABCDEF01", "020304050607") == 1);
    const std::uint8_t expected[] = {0xAB, 0xCD, 0xEF, 1, 2, 3, 4, 5, 6, 7};
    assert(std::memcmp(bytes, expected, sizeof(bytes)) == 0);
    assert(parse_ipx_005c8160(bytes, "10203040", "ZZ0000000000") == 0);
    assert(bytes[0] == 0x10 && bytes[3] == 0x40 && bytes[4] == 0 && bytes[9] == 0);
}

}
