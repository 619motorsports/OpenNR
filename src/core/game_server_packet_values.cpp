#include "game_server_session_transition.h"

namespace nr2003::core {
const float session_packet_third_006f49d0 = 1.0F / 3.0F;
const float session_packet_sixty_third_006f5834 = 1.0F / 63.0F;
const float session_packet_two_006ea4a0 = 2.0F;

// Native results stay in x87 ST(0), without a FLOAT or DOUBLE return store.
#pragma warning(push)
#pragma warning(disable: 4035)

// NR2003.exe 005486A0, 154 bytes.
float __cdecl session_packet_value_005486a0(void* packet, std::uint32_t index) {
    auto* descriptor = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(session_packet_fields_006f56b8)
        + index * 21u);
    const auto special = server_packet_field<std::uint8_t>(descriptor, 8);
    auto* source = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&packet));
    const auto packed = server_packet_field<std::uint32_t>(source, 8);
    const auto shift = server_packet_field<std::uint32_t>(descriptor, 0);
    const auto mask = server_packet_field<std::uint32_t>(descriptor, 4);
    const auto value = (packed >> (shift & 31u)) & mask;
    if (special != 0 && value == mask) {
        __asm fld session_packet_two_006ea4a0
    } else {
        const std::int64_t numerator = value;
        const auto divisor = static_cast<std::int32_t>(mask - (special != 0 ? 1u : 0u));
        __asm {
            fild numerator
            fidiv divisor
        }
    }
}

// NR2003.exe 00548C50, 57 bytes.
float __cdecl session_packet_value_00548c50(void* packet, std::uint32_t index) {
    const auto packed = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 4);
    const std::int64_t value = (((packed >> 7) & 0xFFu) >> ((index * 2u) & 31u)) & 3u;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548910, 32 bytes.
float __cdecl session_packet_value_00548910(void* packet) {
    const std::int32_t value = server_packet_field<std::uint16_t>(static_cast<std::uint8_t*>(packet), 0) >> 14;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548960, 29 bytes.
float __cdecl session_packet_value_00548960(void* packet) {
    const std::int32_t value = (server_packet_field<std::uint16_t>(static_cast<std::uint8_t*>(packet), 2) >> 12) & 3;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 005487F0, 33 bytes.
float __cdecl session_packet_value_005487f0(void* packet) {
    const std::int32_t value = server_packet_field<std::uint16_t>(static_cast<std::uint8_t*>(packet), 2) >> 14;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548360, 39 bytes.
float __cdecl session_packet_value_00548360(void* packet) {
    const std::int64_t value = server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 12) & 0x3Fu;
    __asm {
        fild value
        fmul session_packet_sixty_third_006f5834
    }
}

// NR2003.exe 005488B0, 42 bytes.
float __cdecl session_packet_value_005488b0(void* packet) {
    const std::int64_t value = (server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 12) >> 6) & 3u;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}

// NR2003.exe 00548850, 42 bytes.
float __cdecl session_packet_value_00548850(void* packet) {
    const std::int64_t value = (server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(packet), 12) >> 8) & 3u;
    __asm {
        fild value
        fmul session_packet_third_006f49d0
    }
}
#pragma warning(pop)
}
