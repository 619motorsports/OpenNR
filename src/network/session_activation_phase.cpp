#include "session_activation.h"
#include "socket_startup.h"

namespace nr2003::core {

// NR2003.exe 0061F420, 15 bytes. Preserve the complete zero-extended result.
__declspec(naked) bool __cdecl game_server_view_active_0061f420() {
    __asm {
        mov ecx, game_view_mode_00f9cd74
        xor eax, eax
        cmp ecx, 2
        sete al
        ret
    }
}

// NR2003.exe 0055A5B0, 10 bytes. The native setter also returns its raw input in EAX.
__declspec(naked) void __cdecl set_game_background_request_0055a5b0(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov game_background_request_00c067d4, eax
        ret
    }
}

// NR2003.exe 0055A5A0..0055A5A5.
std::int32_t __cdecl game_background_phase_0055a5a0() {
    return *static_cast<volatile std::int32_t*>(&game_background_phase_value_00c067d0);
}

// NR2003.exe 0055A5C0..0055A5C5.
std::int32_t __cdecl game_background_request_0055a5c0() {
    return *static_cast<volatile std::int32_t*>(&game_background_request_00c067d4);
}

// NR2003.exe 00624730, 28 bytes.
__declspec(noinline) void __cdecl begin_game_view_phase_00624730() {
    *static_cast<volatile std::uint32_t*>(&game_view_deadline_00f99a7c) = 0x7FFFFFFF;
    const auto interrupt = network::interrupt_count_005f7cd0();
    *static_cast<volatile std::uint32_t*>(&game_view_interrupt_007566f4) = interrupt;
    *static_cast<volatile std::uint8_t*>(&game_view_pending_00f9cd7d) = 1;
}

// NR2003.exe 00624750, 30 bytes.
__declspec(noinline) void __cdecl end_game_view_phase_00624750() {
    const auto rate = static_cast<std::uint32_t>(network::task_rate_005f7c50());
    const auto interrupt = static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
    *static_cast<volatile std::uint8_t*>(&game_view_pending_00f9cd7d) = 0;
    *static_cast<volatile std::uint32_t*>(&game_view_deadline_00f99a7c) = interrupt + rate * 8u;
}

// NR2003.exe 0055A4F0, 167 bytes. Capture the actual input word after the first callback.
__declspec(noinline) void __cdecl set_game_background_phase_0055a4f0(std::int32_t) {
    const auto view_active = game_server_view_active_0061f420();
    volatile std::int32_t phase;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov phase, eax
    }
    if (view_active) {
        if (phase > 1 && *static_cast<volatile std::int32_t*>(&game_background_phase_value_00c067d0) <= 1
            && network::valid_context_005c2cf0(game_background_context_00c08194)
            && network::context_mode_005c2d20(game_background_context_00c08194) != 1) {
            begin_game_view_phase_00624730();
            goto store_phase;
        }
        if (phase <= 0 && *static_cast<volatile std::int32_t*>(&game_background_phase_value_00c067d0) > 0) {
            if (!network::valid_context_005c2cf0(game_background_context_00c08194)
                || network::context_mode_005c2d20(game_background_context_00c08194) != 1) {
                end_game_view_phase_00624750();
            }
        }
    }
store_phase:
    *static_cast<volatile std::int32_t*>(&game_background_phase_value_00c067d0) = phase;
    *static_cast<volatile std::int32_t*>(&game_background_request_00c067d4) = 0;
}

}
