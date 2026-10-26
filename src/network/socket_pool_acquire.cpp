#include "socket_pool.h"

namespace nr2003::network {

// NR2003.exe 005C6CA0, 69 bytes.
SocketObject* __cdecl acquire_socket_object_005c6ca0() {
    for (std::uint32_t index = 0; index < 42; ++index) {
        auto* data = &socket_data_storage_00f48eb8[index];
        if (static_cast<volatile std::uint8_t&>(data->unknown_00f4) != 0) continue;
        auto* object = &socket_object_storage_00f540c8[index];
        static_cast<SocketData* volatile&>(object->data) = data;
        return object;
    }
    return nullptr;
}

}
