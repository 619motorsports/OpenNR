#include "../platform/ptr32.h"
#include "socket_pool.h"
#include <intrin.h>

// === src/network/socket_pool_acquire.cpp ===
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

// === src/network/socket_pool_predicates.cpp ===
namespace nr2003::network {

// Main 005C6CF0..005C6D1E retains the signed address bound and short-circuit reads.
__declspec(noinline) bool __cdecl active_state1_socket_005c6cf0() {
    const auto base = nr::platform::ptr_to_u32(socket_data_storage_00f48eb8);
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
    const auto base = nr::platform::ptr_to_u32(socket_data_storage_00f48eb8);
    auto cursor = base + 0xF4u;
    const auto end = base + 0xB0AAu;
    do {
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) return true;
        cursor += 0x42Fu;
    } while (static_cast<std::int32_t>(cursor) < static_cast<std::int32_t>(end));
    return false;
}

}

// === src/network/socket_pool_release.cpp ===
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
        nr::platform::ptr_to_u32(data) + 0x10u));
}

#pragma optimize("", on)

}
#pragma optimize("", on)
