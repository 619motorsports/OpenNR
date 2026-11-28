#include "rts_persistent_service_startup.h"

namespace nr::physics {

// RTS 10002450: 46 bytes. Both exit registrations are unconditional.
void __cdecl rts_initializer_10002450() {
    auto* first = static_cast<volatile std::uint8_t*>(rts_persistent_registration_guard_10058f96);
    const auto first_flags = *first;
    if ((first_flags & 1u) == 0) *first = static_cast<std::uint8_t>(first_flags | 1u);
    rts_register_persistent_exit_10002480();
    auto* second = static_cast<volatile std::uint8_t*>(rts_persistent_registration_guard_10058f97);
    const auto second_flags = *second;
    if ((second_flags & 1u) == 0) *second = static_cast<std::uint8_t>(second_flags | 1u);
    rts_register_persistent_exit_10002490();
}

// RTS 10002480: 12 bytes. Retain the first original callback packet.
void __cdecl rts_register_persistent_exit_10002480() {
    rts_register_exit_100167b9(rts_persistent_exit_10002c80);
}

// RTS 10002490: 12 bytes. Retain the second original callback packet.
void __cdecl rts_register_persistent_exit_10002490() {
    rts_register_exit_100167b9(rts_persistent_exit_10002c70);
}

// RTS 10002C70: 1 byte. Complete native RET callback.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void __cdecl rts_persistent_exit_10002c70() {}

// RTS 10002C80: 1 byte. Complete native RET callback.
__declspec(noinline) void __cdecl rts_persistent_exit_10002c80() {}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
