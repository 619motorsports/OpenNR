#include "session_queues.h"

namespace nr2003::network {

// NR2003.exe 005C34D0, 13 bytes; 005C34E0, 14 bytes.
float __cdecl context_start_first_005c34d0(SocketObject* socket, float value) {
    using FirstFn = float (__cdecl*)(SocketObject*, float);
    const auto* table = *reinterpret_cast<FirstFn* const*>(reinterpret_cast<std::uint8_t*>(socket) + 4);
    return table[0](socket, value);
}

float __cdecl context_start_second_005c34e0(SocketObject* socket, SocketObject* other) {
    using SecondFn = float (__cdecl*)(SocketObject*, SocketObject*);
    const auto* table = *reinterpret_cast<SecondFn* const*>(reinterpret_cast<std::uint8_t*>(socket) + 4);
    return table[1](socket, other);
}

}
