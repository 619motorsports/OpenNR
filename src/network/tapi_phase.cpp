#include "tapi_teardown.h"

namespace nr2003::network {

std::uint32_t __cdecl tapi_phase_005ca220(SocketObject* socket) {
    return read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::phase);
}

}
