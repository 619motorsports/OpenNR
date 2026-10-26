#include "socket_pool.h"

namespace nr2003::network {

// Main 005C6CF0..005C6D1E retains the signed address bound and short-circuit reads.
__declspec(noinline) bool __cdecl active_state1_socket_005c6cf0() {
    const auto base = reinterpret_cast<std::uint32_t>(socket_data_storage_00f48eb8);
    auto cursor = base + 0xF5u;
    const auto end = base + 0xB0ABu;
    do {
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor - 1u) != 0 &&
            *reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0 &&
            *reinterpret_cast<const volatile std::int32_t*>(cursor - 0xF5u) == 1)
            return true;
        cursor += 0x42Fu;
    } while (static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(end));
    return false;
}

// Main 005C6D20..005C6D3B visits the first slot before its signed bound comparison.
__declspec(noinline) bool __cdecl active_socket_object_005c6d20() {
    const auto base = reinterpret_cast<std::uint32_t>(socket_data_storage_00f48eb8);
    auto cursor = base + 0xF4u;
    const auto end = base + 0xB0AAu;
    do {
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) return true;
        cursor += 0x42Fu;
    } while (static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(end));
    return false;
}

}
