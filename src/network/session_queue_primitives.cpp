#include "session_queues.h"

namespace nr2003::network {

// Main 005C2E30..005C2E37 reads the unaligned socket word.
__declspec(noinline) SocketObject* __cdecl context_socket_005c2e30(const std::uint8_t* context) {
    const auto address = reinterpret_cast<std::uint32_t>(context) + 9u;
    return *reinterpret_cast<SocketObject* const volatile*>(address);
}

}
