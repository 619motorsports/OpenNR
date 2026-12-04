#include "comm_write.h"

namespace nr2003::network {

bool __cdecl send_tapi_frame_005c8db0(SocketObject* socket, std::uint32_t size) {
    auto* data = tapi_data(socket);
    return write_comm_frame_005cb390(data + 0xA5, socket, size, data + 0x8F2);
}

}
