#include "socket_factory.h"
#include "physics/track_coordinates.h"

namespace nr2003::network {

using nr::physics::track_five_006ea514;

// Main 005C53F0..005C53F6 loads the native float into ST0.
__declspec(noinline) float __cdecl socket_parameter_005c53f0() {
    return *static_cast<const volatile float*>(&track_five_006ea514);
}

// Main 005C5400..005C5406 uses the same native constant.
__declspec(noinline) float __cdecl socket_parameter_005c5400() {
    return *static_cast<const volatile float*>(&track_five_006ea514);
}

// Main 005C5450..005C5459.
__declspec(noinline) std::int32_t __cdecl socket_state_005c5450(SocketObject* object) {
    auto* data = static_cast<const volatile SocketObject*>(object)->data;
    return static_cast<const volatile SocketData*>(data)->state;
}

// Main 005C5460..005C5472 retains the DWORD read before masking.
__declspec(noinline) std::uint32_t __cdecl socket_send_capacity_005c5460(SocketObject* object) {
    auto* data = static_cast<const volatile SocketObject*>(object)->data;
    const volatile std::uint32_t capacity = *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uint32_t>(data) + 0xA8u);
    return capacity & 0xFFFFu;
}

// Main 005C5480..005C5490.
__declspec(noinline) std::uint32_t __cdecl socket_receive_size_005c5480(SocketObject* object) {
    auto* data = static_cast<const volatile SocketObject*>(object)->data;
    return *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<std::uint32_t>(data) + 0xAAu);
}

// Main 005C54A0..005C54B0.
__declspec(noinline) std::int32_t __cdecl socket_send_interval_005c54a0(SocketObject* object) {
    auto* data = static_cast<const volatile SocketObject*>(object)->data;
    return *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<std::uint32_t>(data) + 0xA5u) & 0xFu;
}

// Main 005C54C0..005C54D5.
__declspec(noinline) std::int32_t __cdecl socket_receive_interval_005c54c0(SocketObject* object) {
    auto* data = static_cast<const volatile SocketObject*>(object)->data;
    return *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<std::uint32_t>(data) + 0xA4u) >> 12;
}

// Main 005C55A0..005C55AC retains DWORD address wrap.
__declspec(noinline) std::uint8_t* __cdecl socket_send_buffer_005c55a0(SocketObject* object) {
    const auto data = reinterpret_cast<std::uint32_t>(static_cast<const volatile SocketObject*>(object)->data);
    return reinterpret_cast<std::uint8_t*>(data + 0x127u);
}

// Main 005C55B0..005C55BC returns the same packet area.
__declspec(noinline) std::uint8_t* __cdecl socket_receive_buffer_005c55b0(SocketObject* object) {
    const auto data = reinterpret_cast<std::uint32_t>(static_cast<const volatile SocketObject*>(object)->data);
    return reinterpret_cast<std::uint8_t*>(data + 0x127u);
}

// Main 005C5750..005C5762 returns the signed comparison in AL.
__declspec(noinline) bool __cdecl socket_ready_005c5750(SocketObject* object) {
    auto* data = static_cast<const volatile SocketObject*>(object)->data;
    return static_cast<const volatile SocketData*>(data)->icmp_cooldown <= 0;
}

}
