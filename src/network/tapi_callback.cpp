#include "tapi_fields.h"

namespace nr2003::network {

void __stdcall tapi_callback_005c95e0(std::uint32_t device, std::uint32_t message,
    std::uint32_t instance, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    if (message == LINE_CALLSTATE) {
        dispatch_tapi_call_005c9650(device, LINE_CALLSTATE, instance, first, second, third);
        return;
    }
    if (message != LINE_CLOSE) return;
    auto* socket = reinterpret_cast<SocketObject*>(instance);
    if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) == 0) return;
    set_socket_error_005c3170(socket, 0x41C);
    set_tapi_state_005ca1f0(socket, 4);
    tapi_data(socket)[tapi_field::terminal_flag] = 1;
}

}
