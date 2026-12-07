#include "../platform/ptr32.h"
#include "socket_ticks.h"
#include <intrin.h>

namespace nr2003::network {

// Main 005C6B30. The AX-only port getter retains the index high half natively.
std::uint32_t __cdecl socket_port_token_005c6b30(SocketObject*) {
    using Word = std::uint32_t;
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = *home;
    const Word index = static_cast<Word>(socket_object_index_005c6b50(reinterpret_cast<SocketObject*>(object)));
    const Word port = socket_port_005c7ff0();
    return index + ((index & 0xFFFF0000u) | port) + 2u;
}

// Main 005C6B50..005C6B6C divides the wrapped signed byte offset by twelve.
__declspec(noinline) std::int32_t __cdecl socket_object_index_005c6b50(SocketObject* object) {
    const auto bytes = nr::platform::ptr_to_u32(object) -
        nr::platform::ptr_to_u32(socket_object_storage_00f540c8);
    return static_cast<std::int32_t>(bytes) / 12;
}

}

