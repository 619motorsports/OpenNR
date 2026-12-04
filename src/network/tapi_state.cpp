#include "tapi_fields.h"

namespace nr2003::network {

void __cdecl set_tapi_state_005ca1f0(SocketObject* socket, std::uint32_t state) {
    auto* data = tapi_data(socket);
    write_tapi_field(data, tapi_field::state, state);
    write_tapi_field(data, tapi_field::phase, std::uint32_t{0});
}

}
