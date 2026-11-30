#include "game_server_track_extended.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
std::uint32_t __cdecl build_track_reset_three_005a26d0(void*, volatile std::uint32_t*, void*, void*);
std::uint32_t __cdecl build_track_reset_two_005a2720(void*, volatile std::uint32_t*, void*);

namespace {
using core::track_reset_field;
constexpr auto normalize_tick = count10_005ce6c0;
constexpr auto build_extended = build_track_reset_extended_005a2040;
constexpr auto build_three = build_track_reset_three_005a26d0;
constexpr auto build_two = build_track_reset_two_005a2720;
}

// Server 005A1250: ECX is the model, EDX is unused, and RET pops the packet pointer.
__declspec(noinline) std::uint32_t __fastcall receive_embedded_car_packet_005a1250(
    void* model, void*, std::uint8_t* input) {
    auto* object = static_cast<std::uint8_t*>(model);
#else
namespace nr2003::core {
namespace {
constexpr auto normalize_tick = network::count10_005cebb0;
constexpr auto build_extended = build_track_reset_extended_005a2530;
constexpr auto build_three = build_track_reset_three_005a2bc0;
constexpr auto build_two = build_track_reset_two_005a2c10;
}

// NR2003.exe 005A1740, 193 bytes.
__declspec(noinline) std::uint32_t __thiscall ServerModelReceiver::receive_extended_005a1740(std::uint8_t* packet) {
    std::uint8_t* input;
    __asm {
        mov eax, packet
        mov input, eax
    }
    auto* object = reinterpret_cast<std::uint8_t*>(this);
#endif
    track_reset_field<std::uint32_t>(object, 0x5B6) = 0;
    const auto mode = (track_reset_field<std::uint32_t>(input, 0x3C) >> 29) & 3u;
    track_reset_field<std::uint32_t>(object, 0x5BA) = mode;
    track_reset_field<std::uint8_t>(object, 0x5BE) = 1;
    for (std::uint32_t offset = 0; offset != 64; offset += 4)
        track_reset_field<std::uint32_t>(object, 0x5C3 + offset) = track_reset_field<std::uint32_t>(input, offset);
    const auto count = normalize_tick(track_reset_field<std::uint16_t>(input, 2) & 0x3FFu);
    track_reset_field<std::uint32_t>(object, 0x5BF) = count;
    const auto current_mode = track_reset_field<std::uint32_t>(object, 0x5BA);
    if (current_mode == 2)
        return build_extended(object + 0x603, input, object);
    if (current_mode == 1)
        return build_three(object + 0x613,
            reinterpret_cast<volatile std::uint32_t*>(object + 0x617), object + 0x61B, object);
    if (current_mode == 0)
        return build_two(object + 0x613,
            reinterpret_cast<volatile std::uint32_t*>(object + 0x617), object);
    return current_mode;
}
}
