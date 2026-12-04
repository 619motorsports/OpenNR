#include "tapi_modem.h"
#include "socket_service.h"

namespace nr2003::network {

void __cdecl set_tapi_phase_005ca210(SocketObject* socket, std::uint32_t phase) {
    write_tapi_field(tapi_data(socket), tapi_field::phase, phase);
}

std::int32_t __cdecl tapi_transfer_window_005caf80(std::int32_t rate,
    std::int32_t first_overhead, std::int32_t second_overhead, std::uint32_t divisor) {
    const auto task_rate = static_cast<std::uint32_t>(task_rate_005f7c50());
    // The original unsigned divisions have no zero-divisor fallback.
    const auto interval = (task_rate / divisor) << 3;
    const auto overhead = static_cast<std::uint32_t>(first_overhead)
        + static_cast<std::uint32_t>(second_overhead) + 9u;
    const auto numerator = static_cast<std::uint32_t>(rate) * 8u;
    const auto window = (numerator / overhead) / interval;
    return static_cast<std::int32_t>(window - 15u);
}

}
