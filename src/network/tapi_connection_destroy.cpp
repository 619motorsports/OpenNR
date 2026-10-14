#include "tapi_pool.h"

namespace nr2003::network {

void __cdecl destroy_tapi_connection_005c8ac0(SocketObject* socket) {
    auto* data = tapi_data(socket);
    data[8] = 0;
    write_tapi_field(data, 0x99, std::uint32_t{0});
    CloseHandle(read_tapi_field<HANDLE>(data, 0xC1));
    write_tapi_field(data, 0xC1, static_cast<HANDLE>(nullptr));
}

}
