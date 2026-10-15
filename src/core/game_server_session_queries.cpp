#include "game_server_receive.h"
#include "game_main.h"
#include "../physics/model_wear.h"
#include "../network/socket_service.h"
#include "../network/context_protocol.h"

namespace nr2003::core {
// NR2003.exe 005099A0, 11 bytes.
std::uint32_t __cdecl game_server_session_mode_005099a0() {
    game_server_phase_00544e60();
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_session_00bebd38 + 0xB5);
}

// NR2003.exe 00544EA0, 10 bytes.
void __cdecl set_server_phase_count_00544ea0(std::uint32_t count) {
    *reinterpret_cast<volatile std::uint32_t*>(game_server_phase_count_00bebd34) = count;
}

// NR2003.exe 005464E0, 28 bytes.
void __cdecl advance_server_phase_three_005464e0() {
    const auto count = network::server_count_005f7cc0();
    *reinterpret_cast<volatile std::int32_t*>(game_server_packet_count_00bebca8) = count;
    set_game_server_phase_00544e70(3);
    set_server_phase_count_00544ea0(1);
}

// NR2003.exe 00509A70, 55 bytes.
void __cdecl update_server_race_phase_00509a70() {
    const auto rate = network::task_rate_005f7c50();
    if (*reinterpret_cast<volatile std::int32_t*>(game_server_session_00bebd38 + 0xBD) <= rate) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0) == 0) return;
    *reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0) = 0;
    if (game_server_phase_00544e60() == 2 && game_server_phase_count_00544e90() == 1)
        advance_server_phase_three_005464e0();
}

// NR2003.exe 0056E2B0, 36 bytes.
std::uint32_t __cdecl mode_0056e2b0() {
    return *reinterpret_cast<volatile std::uint8_t*>(server_mode_blocked_00c5f419) == 0
        && (*reinterpret_cast<volatile std::uint8_t*>(server_mode_first_00c5f425) != 0
            || *reinterpret_cast<volatile std::uint8_t*>(server_mode_second_00c5d37e) != 0);
}

// NR2003.exe 00539840, 14 bytes.
std::uint8_t __thiscall ServerModelStatus::session_flag_00539840(std::int32_t session) {
    return *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this)
        + 0x1274u + static_cast<std::uint32_t>(session));
}
}

namespace nr::physics {
// NR2003.exe 005099B0, 19 bytes. The native session stride is eight bytes.
std::int32_t __cdecl race_mode_005099b0() {
    nr2003::core::game_server_phase_00544e60();
    const auto index = *reinterpret_cast<volatile std::uint32_t*>(nr2003::core::game_server_session_index_00bebde9);
    return *reinterpret_cast<volatile std::int16_t*>(reinterpret_cast<std::uintptr_t>(nr2003::core::game_server_session_00bebd38)
        + 0x6Bu + index * 8u);
}

// NR2003.exe 00509A20, 39 bytes. C++ double return would round the native ST(0) result.
__declspec(naked) void __cdecl model_time_00509a20() {
    using nr2003::core::game_server_phase_00544e60;
    using nr2003::core::game_server_session_00bebd38;
    using nr2003::network::task_rate_005f7c50;
    __asm {
        sub esp, 12
        call game_server_phase_00544e60
        fild dword ptr [game_server_session_00bebd38 + 0BDh]
        fstp qword ptr [esp + 4]
        call task_rate_005f7c50
        mov dword ptr [esp], eax
        fild dword ptr [esp]
        fdivr qword ptr [esp + 4]
        add esp, 12
        ret
    }
}
}
