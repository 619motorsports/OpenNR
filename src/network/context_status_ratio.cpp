#include "context_status_ratio.h"
#include "socket_packets.h"

#include <cstdint>

#pragma STDC FENV_ACCESS ON

namespace nr2003 {
#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
std::int32_t __cdecl context_state_005c2850(const void*);
std::int32_t __cdecl task_get_rate_005f7760();
#else
namespace network {
std::int32_t __cdecl context_state_005c2d40(const std::uint8_t*);
std::int32_t __cdecl task_rate_005f7c50();
#endif

namespace {
template<class T>
T read_cell(const std::uint8_t* context, unsigned offset) {
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
    return reinterpret_cast<const volatile Cell*>(context + offset)->value;
}

// Main 005C3320 / Server 005C2E30. Only the receive interval rounds to float.
template<auto State, auto Rate>
long double receive_ratio(const std::uint8_t* context) {
    if (State(context) != 2 || read_cell<float>(context, 0x4a) == 0.0f) return 1.0L;
    auto* const socket = read_cell<network::SocketObject*>(context, 9);
    const volatile float interval = static_cast<float>(socket->dispatch->receive_interval(socket));
    const auto window = static_cast<std::int32_t>(static_cast<std::uint32_t>(Rate()) * 10u) / 2;
    const auto numerator = static_cast<long double>(window) * interval;
    const auto count = read_cell<std::int32_t>(context, 0x4e);
    const auto denominator = static_cast<long double>(count) + read_cell<float>(context, 0x4a);
    const auto ratio = numerator / denominator;
    return ratio < 0.0L ? 0.0L : ratio;
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
long double __cdecl context_status_ratio_005c2e30(const std::uint8_t* context) {
    return receive_ratio<context_state_005c2850, task_get_rate_005f7760>(context);
}

// Server 005C2DE0. The first division rounds to float before the second rate read.
long double __cdecl context_latency_005c2de0(const std::uint8_t* context) {
    if (context_state_005c2850(context) != 2) return 0.0L;
    const auto window = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_get_rate_005f7760()) * 3u);
    const volatile float scaled = static_cast<float>(static_cast<long double>(read_cell<float>(context, 0x46)) / window);
    const auto rate = task_get_rate_005f7760();
    return static_cast<long double>(scaled) / rate;
}
#else
long double __cdecl context_status_ratio_005c3320(std::uint8_t* context) {
    return receive_ratio<context_state_005c2d40, task_rate_005f7c50>(context);
}
#endif
}
}
