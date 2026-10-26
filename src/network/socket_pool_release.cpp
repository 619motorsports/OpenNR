#include "socket_pool.h"
#include <intrin.h>

namespace nr2003::network {

#pragma optimize("", off)

// NR2003.exe 005C53B0, 47 bytes.
void __cdecl release_socket_object_005c53b0(SocketObject*) {
    auto* home = reinterpret_cast<SocketObject* volatile*>(
        reinterpret_cast<std::uint8_t*>(_AddressOfReturnAddress()) + 4);
    auto* object = home[0];
    auto* data = static_cast<SocketData* volatile&>(object->data);
    static_cast<volatile std::uint8_t&>(data->unknown_00f4) = 0;
    if (active_socket_object_005c6d20()) return;
    if (!socket_list_open_005c6ec0()) return;
    close_socket_list_005c6ed0(reinterpret_cast<SocketAddressList*>(
        reinterpret_cast<std::uint32_t>(data) + 0x10u));
}

#pragma optimize("", on)

}
