#include "tapi_pool.h"

namespace nr2003::network {

std::uint8_t* __cdecl tapi_send_buffer_005c9c40(SocketObject* socket) {
    return tapi_data(socket) + 0x8F2;
}

std::uint8_t* __cdecl tapi_receive_buffer_005c9c50(SocketObject* socket) {
    return tapi_data(socket) + 0x8F2;
}

}
