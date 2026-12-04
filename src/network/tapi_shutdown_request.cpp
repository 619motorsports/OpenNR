#include "tapi_service.h"

namespace nr2003::network {

std::uint32_t __cdecl tapi_state_005c9af0(SocketObject* socket) {
    return read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state);
}

void __cdecl request_tapi_shutdown_005c8d00(SocketObject* socket) {
    tapi_data(socket)[tapi_field::terminal_flag] = 1;
    if (tapi_state_005c9af0(socket) != 4)
        set_tapi_state_005ca1f0(socket, 3);
}

}
