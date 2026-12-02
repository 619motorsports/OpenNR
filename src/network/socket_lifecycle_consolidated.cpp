#include "socket_lifecycle.h"
#include <intrin.h>

// === src/network/socket_lifecycle_progress.cpp ===
namespace nr2003::network {
// Main 005C5410..005C5446. Return the complete native zero or one word.
__declspec(noinline) std::uint32_t __cdecl socket_progress_005c5410(SocketObject*) {
    using Word = std::uint32_t;
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word object = home[0];
    const Word data = *reinterpret_cast<const volatile Word*>(object + 8u);
    const auto mode = *reinterpret_cast<const volatile std::uint8_t*>(data + 0xf5u);
    if (mode == 0) return 1;
    const Word table = *reinterpret_cast<const volatile Word*>(object + 4u);
    const Word target = *reinterpret_cast<const volatile Word*>(table + 0xcu);
    const auto query = reinterpret_cast<SocketStateGetter>(target);
    if (query(reinterpret_cast<SocketObject*>(object)) != 1) return 1;
    if (socket_phase_005c6ba0(reinterpret_cast<SocketObject*>(object)) != 0) return 1;
    return 0;
}
}

// === src/network/socket_lifecycle_primitives.cpp ===
namespace nr2003::network {

// Main 005C6EC0..005C6ECD uses a signed positive count comparison.
__declspec(noinline) bool __cdecl socket_list_open_005c6ec0() {
    return *static_cast<const volatile std::int32_t*>(&socket_count_00f48b58) > 0;
}

}
