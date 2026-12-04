#include "loopback_fields.h"
#include "physics/track_coordinates.h"

namespace nr2003::network {
using nr::physics::track_five_006ea514;

// NR2003.exe 005CF2D0, 6 bytes.
__declspec(noinline) const char* __cdecl loopback_name_005cf2d0(SocketObject*) {
    return loopback_name_00753fbc;
}
// NR2003.exe 005CF2E0 and 005CF2F0, 7 bytes each.
__declspec(noinline) float __cdecl loopback_parameter_first_005cf2e0() {
    return *static_cast<const volatile float*>(&track_five_006ea514);
}
__declspec(noinline) float __cdecl loopback_parameter_second_005cf2f0() {
    return *static_cast<const volatile float*>(&track_five_006ea514);
}
// NR2003.exe 005CF300, 28 bytes.
__declspec(noinline) bool __cdecl loopback_progress_005cf300(SocketObject* object) {
    return object != &loopback_server_00f5c234 ||
        loopback_field<std::int32_t>(loopback_field<void*>(object, 8), 0) != 1;
}
// NR2003.exe 005CF320, 10 bytes.
__declspec(noinline) std::int32_t __cdecl loopback_state_005cf320(SocketObject* object) {
    return loopback_field<std::int32_t>(loopback_field<void*>(object, 8), 0);
}
// NR2003.exe 005CF330, 19 bytes. Retain the native DWORD load before masking.
__declspec(noinline) std::uint32_t __cdecl loopback_send_capacity_005cf330(SocketObject* object) {
    struct Capture { void* data; std::uint32_t capacity; } volatile captured;
    captured.data = loopback_field<void*>(object, 8);
    captured.capacity = loopback_field<std::uint32_t>(captured.data, 0x625);
    return captured.capacity & 0xFFFFu;
}
// NR2003.exe 005CF350, 17 bytes.
__declspec(noinline) std::uint32_t __cdecl loopback_receive_size_005cf350(SocketObject* object) {
    return loopback_field<std::uint16_t>(loopback_field<void*>(object, 8), 0x627);
}
// NR2003.exe 005CF370, 17 bytes.
__declspec(noinline) std::int32_t __cdecl loopback_send_interval_005cf370(SocketObject* object) {
    return loopback_field<std::uint8_t>(loopback_field<void*>(object, 8), 0x622) & 0xFu;
}
// NR2003.exe 005CF390, 22 bytes.
__declspec(noinline) std::int32_t __cdecl loopback_receive_interval_005cf390(SocketObject* object) {
    return loopback_field<std::uint16_t>(loopback_field<void*>(object, 8), 0x621) >> 12;
}
// NR2003.exe 005CF3B0, 40 bytes. The four loads and stores remain interleaved.
__declspec(noinline) void __cdecl write_loopback_header_005cf3b0(SocketObject* object, std::uint8_t* output) {
    auto* source = reinterpret_cast<std::uint8_t*>(loopback_field<void*>(object, 8)) + 0x621;
    loopback_field<std::uint32_t>(output, 0) = loopback_field<std::uint32_t>(source, 0);
    loopback_field<std::uint32_t>(output, 4) = loopback_field<std::uint32_t>(source, 4);
    loopback_field<std::uint32_t>(output, 8) = loopback_field<std::uint32_t>(source, 8);
    loopback_field<std::uint32_t>(output, 12) = loopback_field<std::uint32_t>(source, 12);
}
// NR2003.exe 005CF3E0, 144 bytes.
__declspec(noinline) void __cdecl read_loopback_header_005cf3e0(SocketObject* object, std::uint8_t* input) {
    struct Capture { void* data; std::uint32_t current, limit; } volatile captured;
    captured.data = loopback_field<void*>(object, 8);
    const auto incoming = loopback_field<std::uint16_t>(input, 2);
    const auto frequency = static_cast<std::uint16_t>((incoming >> 4) & 0xFu);
    if (frequency != (loopback_field<std::uint8_t>(captured.data, 0x622) & 0xFu) &&
        frequency >= (loopback_field<std::uint8_t>(captured.data, 0x624) & 0xFu)) {
        const auto previous = loopback_field<std::uint16_t>(captured.data, 0x621);
        loopback_field<std::uint16_t>(captured.data, 0x621) =
            static_cast<std::uint16_t>(previous ^ (((incoming << 4) ^ previous) & 0xF00u));
    }
    const auto bytes = loopback_field<std::uint16_t>(input, 10);
    captured.current = loopback_field<std::uint32_t>(captured.data, 0x625);
    if (bytes != (captured.current & 0xFFFFu)) {
        captured.limit = loopback_field<std::uint32_t>(captured.data, 0x62D);
        if (bytes <= (captured.limit & 0xFFFFu)) loopback_field<std::uint16_t>(captured.data, 0x625) = bytes;
    }
}
// NR2003.exe 005CF470 and 005CF490, 24 bytes each.
__declspec(noinline) std::uint8_t* __cdecl loopback_send_buffer_005cf470(SocketObject* object) {
    auto* data = loopback_field<std::uint8_t*>(object, 8);
    return data + (object == &loopback_client_00f5c240 ? 4 : 0x218);
}
__declspec(noinline) std::uint8_t* __cdecl loopback_receive_buffer_005cf490(SocketObject* object) {
    auto* data = loopback_field<std::uint8_t*>(object, 8);
    return data + (object == &loopback_client_00f5c240 ? 0x218 : 4);
}
// NR2003.exe 005CF4B0, 005CF4C0, and 005CF4D0, 14 bytes each.
__declspec(noinline) void __cdecl begin_loopback_005cf4b0(SocketObject* object) {
    loopback_field<std::uint32_t>(loopback_field<void*>(object, 8), 0) = 1;
}
__declspec(noinline) void __cdecl close_loopback_005cf4c0(SocketObject* object) {
    loopback_field<std::uint32_t>(loopback_field<void*>(object, 8), 0) = 0;
}
__declspec(noinline) void __cdecl force_close_loopback_005cf4d0(SocketObject* object) {
    loopback_field<std::uint32_t>(loopback_field<void*>(object, 8), 0) = 0;
}
// NR2003.exe 005CF6D0 is a genuine one-byte callback.
__declspec(noinline) void __cdecl second_loopback_tick_005cf6d0(SocketObject*) {}
}
