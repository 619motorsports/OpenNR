#include "socket_service.h"

#include <cassert>
#include <array>
#include <cstring>
#include <limits>

namespace nr2003 {
namespace network {

void check_network_service_primitives() {
    char message[128];
    format_network_message_00619640(message, 128, 0x40E, nullptr);
    assert(std::strcmp(message, "@#1038") == 0);
    format_network_message_00619640(message, 128, 0x40E, "10035");
    assert(std::strcmp(message, "@#1038 10035") == 0);
    format_network_message_00619640(message, 128, 0x40E, "recv failed");
    assert(std::strcmp(message, "@#1038recv failed") == 0);
    format_network_message_00619640(message, 128, -1, "-10035");
    assert(std::strcmp(message, "@#-1-10035") == 0);
    const auto previous_override = task_rate_override_00755a18;
    const auto previous_rate = task_rate_value_007559b4;
    task_rate_override_00755a18 = 0;
    task_rate_value_007559b4 = (std::numeric_limits<std::int32_t>::min)();
    assert(task_rate_005f7c50() == (std::numeric_limits<std::int32_t>::min)());
    task_rate_override_00755a18 = -1;
    assert(task_rate_005f7c50() == 36);
    task_rate_override_00755a18 = previous_override;
    task_rate_value_007559b4 = previous_rate;

    std::array<std::uint8_t, sizeof(primary_socket_context_00f0d698)> previous_primary;
    std::array<std::uint8_t, sizeof(socket_contexts_00f0e925)> previous_contexts;
    std::memcpy(previous_primary.data(), primary_socket_context_00f0d698, previous_primary.size());
    std::memcpy(previous_contexts.data(), socket_contexts_00f0e925, previous_contexts.size());
    std::memset(primary_socket_context_00f0d698, 0, previous_primary.size());
    std::memset(socket_contexts_00f0e925, 0, previous_contexts.size());
    SocketObject object{};
    auto* target = &object;
    std::uint8_t* context = nullptr;
    assert(!next_socket_context_005c2d60(&context) && context == nullptr);
    socket_contexts_00f0e925[42][0] = 1;
    std::memcpy(socket_contexts_00f0e925[42] + 9, &target, sizeof(target));
    find_socket_context_005c3060(target, &context);
    assert(context == socket_contexts_00f0e925[42]);
    assert(!next_socket_context_005c2d60(&context) && context == nullptr);
    find_socket_context_005c3060(nullptr, &context);
    assert(context == socket_contexts_00f0e925[42]);
    primary_socket_context_00f0d698[0] = 1;
    std::memcpy(primary_socket_context_00f0d698 + 9, &target, sizeof(target));
    find_socket_context_005c3060(target, &context);
    assert(context == primary_socket_context_00f0d698);
    std::memcpy(primary_socket_context_00f0d698, previous_primary.data(), previous_primary.size());
    std::memcpy(socket_contexts_00f0e925, previous_contexts.data(), previous_contexts.size());
}

}
}
