#include "game_server_view_queries.h"
#include "game_server.h"
#include "game_view_pending.h"
#include "session_voice_load.h"
#include "../network/session_activation.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr2003::core {
// NR2003.exe 0061D940..0061D945.
std::uint8_t __cdecl game_server_view_guard_0061d940() {
    return *static_cast<const volatile std::uint8_t*>(&game_server_view_guard_00f9cd51);
}

// NR2003.exe 0061D950..0061D955.
std::uint8_t __cdecl game_server_view_ready_0061d950() {
    return *static_cast<const volatile std::uint8_t*>(&game_server_view_ready_00f9cd52);
}

// NR2003.exe 00625DB0..00625DB5.
std::uint8_t __cdecl game_server_messages_enabled_00625db0() {
    return *static_cast<const volatile std::uint8_t*>(server_messages_enabled_00f9cd85);
}

namespace {
std::uint32_t read_word(const std::uint8_t* address) {
    return *reinterpret_cast<const volatile std::uint32_t*>(address);
}
void write_word(std::uint8_t* address, std::uint32_t value) {
    *reinterpret_cast<volatile std::uint32_t*>(address) = value;
}
}

// NR2003.exe 006209B0..006209BE, 15 bytes.
std::uint32_t __cdecl game_server_view_mode_four_006209b0() {
    return *static_cast<const volatile std::uint32_t*>(&game_view_mode_00f9cd74) == 4;
}

// NR2003.exe 0062A210..0062A21D, 14 bytes. Keep the unaligned DWORD read.
std::uint32_t __cdecl game_server_view_connected_0062a210() {
    return read_word(game_view_connection_00f999b3) != 0;
}

// NR2003.exe 0062A840..0062A84D, 14 bytes.
std::uint32_t __cdecl game_server_view_transitioning_0062a840() {
    return read_word(game_view_transition_00f99a2d) != 0;
}

// NR2003.exe 0062A230..0062A2C0, 145 bytes. Read each writable argument home in order.
__declspec(noinline) std::uint32_t __cdecl query_game_server_view_0062a230(
    wchar_t*, wchar_t*, std::uint16_t*, char*, std::uint8_t*) {
    auto* const homes = reinterpret_cast<volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const auto first_output = reinterpret_cast<wchar_t*>(homes[0]);
    if (first_output != nullptr)
        crt_wide_copy_006c5ac2(first_output, reinterpret_cast<const wchar_t*>(game_view_first_text_00f997f8));
    const auto second_output = reinterpret_cast<wchar_t*>(homes[1]);
    if (second_output != nullptr)
        crt_wide_copy_006c5ac2(second_output, reinterpret_cast<const wchar_t*>(game_view_second_text_00f998ba));
    const auto value_output = reinterpret_cast<std::uint16_t*>(homes[2]);
    if (value_output != nullptr)
        *static_cast<volatile std::uint16_t*>(value_output) =
            *reinterpret_cast<const volatile std::uint16_t*>(game_view_value_00f9997a);
    const auto text_output = reinterpret_cast<char*>(homes[3]);
    if (text_output != nullptr) {
        auto input = reinterpret_cast<std::uintptr_t>(game_view_text_00f9997c);
        const auto displacement = reinterpret_cast<std::uintptr_t>(text_output) - input;
        std::uint8_t character;
        do {
            character = *reinterpret_cast<const volatile std::uint8_t*>(input);
            *reinterpret_cast<volatile std::uint8_t*>(input + displacement) = character;
            ++input;
        } while (character != 0);
    }
    const auto option_output = reinterpret_cast<std::uint8_t*>(homes[4]);
    if (option_output != nullptr)
        *static_cast<volatile std::uint8_t*>(option_output) =
            *static_cast<const volatile std::uint8_t*>(game_view_option_00f999b2);
    if (!game_server_view_active_0061f420()) return 0;
    if (!game_server_view_connected_0062a210()) return 0;
    if (*static_cast<const volatile std::uint8_t*>(game_view_ready_00f99a28) == 0) return 0;
    return game_server_view_transitioning_0062a840() == 0;
}

// NR2003.exe 0062A2D0..0062A2EA, 27 bytes.
std::uint32_t __cdecl game_server_view_waiting_0062a2d0() {
    if (!game_server_view_connected_0062a210()) return 0;
    return *static_cast<const volatile std::uint8_t*>(game_view_ready_00f99a27) != 0;
}

// NR2003.exe 0061D550..0061D554, 5 bytes. Call the real pending provider.
void __cdecl advance_pending_game_server_view_0061d550() {
    begin_pending_game_server_view_00626390();
}

// NR2003.exe 0061D820..0061D93C, 285 bytes.
void __cdecl advance_game_server_view_0061d820() {
    if (game_server_view_guard_0061d940() == 0) return;
    if (game_server_view_ready_0061d950() != 0) {
        if (game_server_view_active_0061f420() && !game_server_view_mode_four_006209b0()) {
            transition_game_server_view_0061d560();
            if (game_server_messages_enabled_00625db0() != 0)
                flush_game_server_view_0061cfc0();
            else if (game_server_view_pending_00624770() != 0)
                advance_pending_game_server_view_0061d550();
        }
        if (*static_cast<const volatile std::uint32_t*>(&game_view_mode_00f9cd74) == 4) {
            if (!game_server_view_connected_0062a210() &&
                !query_game_server_view_0062a230(nullptr, nullptr, nullptr, nullptr, nullptr) &&
                !game_server_view_waiting_0062a2d0() &&
                !game_server_view_transitioning_0062a840() &&
                read_word(game_view_gate_00f997c8) == 0 &&
                read_word(game_view_gate_00f99a74) == 0 &&
                read_word(game_view_gate_00f9caf8) == 0 &&
                read_word(game_view_gate_00f78514) == 0 &&
                read_word(game_view_gate_00f78a64) == 0 &&
                read_word(game_view_gate_00f997b4) == 0 &&
                read_word(game_view_gate_00f997ad) == 0 &&
                (read_word(game_view_countdown_007566ec) & 0x80000000u) != 0) {
                reset_game_server_view_00629f90();
                write_word(game_view_countdown_007566ec, 32);
            }
            if (*static_cast<const volatile std::uint32_t*>(&game_view_mode_00f9cd74) == 4) {
                const auto countdown = read_word(game_view_countdown_007566ec) - 1u;
                write_word(game_view_countdown_007566ec, countdown);
                if (countdown == 0) {
                    *static_cast<volatile std::uint32_t*>(&game_view_mode_00f9cd74) = 0;
                    finish_game_server_view_00620b20();
                }
            }
        }
    }
    auto* receiver = reinterpret_cast<GameServerViewReceiver*>(
        static_cast<std::uintptr_t>(read_word(game_view_receiver_00f9cd58)));
    if (receiver != nullptr) receiver->advance_0065ebc0(0, 0xffffffffu);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
