#include "socket_packets.h"

namespace nr2003 {
namespace network {

void __cdecl set_socket_state_005c6b70(SocketObject* object, std::int32_t state) {
    object->data->state = state;
    object->data->phase = 0;
}

void __cdecl set_socket_phase_005c6b90(SocketObject* object, std::int32_t phase) {
    object->data->phase = phase;
}

std::int32_t __cdecl socket_phase_005c6ba0(SocketObject* object) {
    return object->data->phase;
}

}
}
