#include "tapi_pool.h"

namespace nr2003::network {

float __cdecl tapi_parameter_005c9aa0() {
    return tapi_parameter_006f796c;
}

float __cdecl tapi_parameter_005c9ab0() {
    return tapi_parameter_006f7970;
}

bool __cdecl tapi_progress_005c9ac0(SocketObject* socket) {
    auto* data = tapi_data(socket);
    return data[0xA6] == 0 || read_tapi_field<std::uint32_t>(data, 0) != 1 ||
        read_tapi_field<std::uint32_t>(data, 4) != 0;
}

}
