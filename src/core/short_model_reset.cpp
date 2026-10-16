#include "short_model_reset.h"

namespace nr2003::core {
using nr::physics::race_interface_00538ae0;
using nr::physics::model_time_00509a20;

__declspec(naked) std::uint32_t __thiscall ServerResetAuxiliary::reset_0059fa80(std::uint32_t) {
    __asm {
        call race_interface_00538ae0
        mov edx, dword ptr [eax]
        mov ecx, eax
        jmp dword ptr [edx + 28h]
    }
}

__declspec(naked) std::uint32_t __thiscall ClientResetAuxiliary::reset_00566ad0(std::uint32_t) {
    __asm ret 4
}

std::uint32_t __thiscall SessionResetAccess::query_0053b6a0(std::uint32_t index) {
    const auto byte = server_packet_field<std::uint8_t>(reinterpret_cast<std::uint8_t*>(this), index + 0x308u);
    return (index & 0xFFFFFF00u) | byte;
}

std::uint32_t __thiscall ModelResetFlags::mark_00534a90(std::uint32_t index) {
    const auto saved_index = index;
    server_packet_field<std::uint8_t>(reinterpret_cast<std::uint8_t*>(this), saved_index + 0x3CDu) = 1;
    return saved_index;
}

__declspec(noinline) std::uint32_t __thiscall ServerResetRace::reset_model_0053d4d0(std::uint32_t index) {
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    auto* race = reinterpret_cast<std::uint8_t*>(this);
    const auto first_phase = game_server_phase_00544e60();
    const auto saved_index = *incoming;
    if (first_phase >= 2 && game_server_phase_00544e60() <= 3 &&
        (game_server_phase_00544e60() != 2 || game_server_phase_count_00544e90() >= 1)) {
        std::uint32_t state;
        __asm {
            push saved_index
            call server_session_interface_00538ac0
            mov ecx, eax
            call SessionResetAccess::query_0053b6a0
            mov state, eax
        }
        if (state & 0xFFu) {
            __asm {
                push saved_index
                call server_session_interface_00538ac0
                mov ecx, eax
                call ServerStepInterface::mark_model_0053b550
            }
        }
    }
    auto* flags = *reinterpret_cast<ModelResetFlags* volatile*>(model_reset_interface_00bdb9d8);
    flags->mark_00534a90(saved_index);
    auto* timestamp = race + 0x5DCu + saved_index * 8u;
    std::uint32_t result;
    __asm {
        call model_time_00509a20
        mov result, eax
        mov edx, timestamp
        fstp qword ptr [edx]
    }
    return result;
}
}
