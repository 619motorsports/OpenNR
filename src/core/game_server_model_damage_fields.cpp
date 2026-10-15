#include "game_server_model_damage_adjust.h"
#include "../physics/track_coordinates.h"

namespace nr2003::core {
// NR2003.exe 00547F50, 14 bytes.
std::uint32_t __cdecl damage_override_00547f50(const void* input) {
    return (*reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(input) + 12) >> 25) & 1u;
}

// NR2003.exe 00548310, 19 bytes.
std::uint32_t __cdecl damage_complete_00548310(const void* input) {
    return (*reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(input) + 12) & 0x3Fu) == 0x3Fu;
}

// NR2003.exe 00548790, 45 bytes. Keep the native extended ST0 result.
#pragma warning(push)
#pragma warning(disable: 4035)
float __cdecl damage_component_00548790(void* input) {
    using nr::physics::track_zero_006ea454;
    auto* bytes = static_cast<std::uint8_t*>(input);
    if ((server_packet_field<std::uint8_t>(bytes, 15) & 1u) != 0) {
        const std::int32_t value = server_packet_field<std::uint16_t>(bytes, 2) >> 14;
        __asm {
            mov eax, value
            mov input, eax
            fild dword ptr input
            fmul session_packet_third_006f49d0
        }
    } else {
        __asm fld track_zero_006ea454
    }
}
#pragma warning(pop)

// NR2003.exe 005489B0, 22 bytes. SETNZ changes only AL.
std::uint32_t __cdecl damage_mask_005489b0(const void* input, std::uint32_t index) {
    const auto mask = 1u << (index & 31u);
    const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(static_cast<const std::uint8_t*>(input) + 14);
    return (mask & 0xFFFFFF00u) | ((byte & static_cast<std::uint8_t>(mask)) != 0);
}

// NR2003.exe 00548B90, 25 bytes.
std::uint32_t __cdecl damage_pair_00548b90(const void* input, std::uint32_t index) {
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(static_cast<const std::uint8_t*>(input) + 2);
    return ((value & 0xFFFu) >> ((index * 2u) & 31u)) & 3u;
}

// NR2003.exe 00548BF0, 27 bytes.
std::uint32_t __cdecl damage_pair_00548bf0(const void* input, std::uint32_t index) {
    const auto value = *reinterpret_cast<const volatile std::uint16_t*>(input);
    return (((value >> 6) & 0xFFu) >> ((index * 2u) & 31u)) & 3u;
}

// NR2003.exe 00548CE0, 30 bytes. SETNZ retains the upper bytes of the shift result.
std::uint32_t __cdecl damage_pair_flag_00548ce0(const void* input, std::uint32_t index) {
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(static_cast<const std::uint8_t*>(input) + 12);
    const auto mask = 1u << (index & 31u);
    return (mask & 0xFFFFFF00u) | (((value >> 29) & mask & 3u) != 0);
}
}
