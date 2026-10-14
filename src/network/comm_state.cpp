#include "tapi_identity.h"

namespace nr2003::network {

void __cdecl set_comm_state_005cbb90(SocketObject* socket, std::uint32_t state) {
    auto* data = tapi_data(socket);
    write_tapi_field(data, 0, state);
    write_tapi_field(data, 4, std::uint32_t{0});
}

void __cdecl set_comm_phase_005cbbb0(SocketObject* socket, std::uint32_t phase) {
    write_tapi_field(tapi_data(socket), 4, phase);
}

std::uint32_t __cdecl comm_phase_005cbbc0(SocketObject* socket) {
    return read_tapi_field<std::uint32_t>(tapi_data(socket), 4);
}

}
