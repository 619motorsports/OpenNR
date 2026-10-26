#include "socket_packets.h"
#include <intrin.h>

namespace nr2003 {
namespace network {

// Main 005C6B70..005C6B84. Capture both homes before the detail pointer.
// Keep the native state and pointer register results.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) SocketData* __cdecl set_socket_state_005c6b70(SocketObject*, std::int32_t) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = homes[0];
    const Word state = homes[1];
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    *reinterpret_cast<volatile Word*>(data) = state;
    *reinterpret_cast<volatile Word*>(data + 4u) = 0;
    return reinterpret_cast<SocketData*>(data);
}

#pragma optimize("", on)
#pragma runtime_checks("", restore)

void __cdecl set_socket_phase_005c6b90(SocketObject* object, std::int32_t phase) {
    object->data->phase = phase;
}

std::int32_t __cdecl socket_phase_005c6ba0(SocketObject* object) {
    return object->data->phase;
}

}
}
