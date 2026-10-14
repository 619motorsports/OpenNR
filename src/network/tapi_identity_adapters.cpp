#include "tapi_identity.h"

namespace nr2003::network {

void __cdecl receive_tapi_identity_005c9190(SocketObject* socket) {
    if (read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::state) == 1)
        service_tapi_identity_005c91b0(socket);
}

bool __cdecl read_tapi_frame_005c8e00(SocketObject* socket, std::uint32_t* size) {
    auto* data = tapi_data(socket);
    return read_comm_frame_005cb590(data + 0xA5, socket, 0x200,
                                   data + tapi_field::identity_buffer, size);
}

bool __cdecl read_tapi_bytes_005c9310(SocketObject* socket, std::uint32_t size, void* buffer) {
    return read_comm_bytes_005cb7f0(tapi_data(socket) + 0xA5, socket, size, buffer);
}

}
