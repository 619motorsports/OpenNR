#include "recording_playback_step.h"
#include "socket_service.h"
#include "physics/track_initialization.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// NR2003.exe 005AA790, 107 bytes. The rate replaces the original public direction word.
void __cdecl adjust_recorded_time_005aa790(std::int32_t direction) {
    auto* home = static_cast<std::int32_t*>(_AddressOfReturnAddress()) + 1;
    using nr::physics::track_constant_006e9808;
    using nr::physics::track_constant_006ea4b0;
    if (direction < 0) {
        *static_cast<volatile std::int32_t*>(home) = task_rate_005f7c50();
        std::uint16_t status;
        __asm { mov edx, home
            fild dword ptr [edx]
            fdivr qword ptr [track_constant_006e9808]
            fsubr qword ptr [recording_reset_words_00e56d08]
            fst qword ptr [recording_reset_words_00e56d08]
            fcomp qword ptr [track_constant_006ea4b0]
            fnstsw ax
            mov status, ax }
        if ((status & 0x500u) == 0x100u) {
            recording_word(recording_reset_words_00e56d08) = 0;
            recording_word(recording_reset_words_00e56d08 + 4) = 0;
        }
    } else if (direction > 0) {
        *static_cast<volatile std::int32_t*>(home) = task_rate_005f7c50();
        __asm { mov edx, home
            fild dword ptr [edx]
            fdivr qword ptr [track_constant_006e9808]
            fadd qword ptr [recording_reset_words_00e56d08]
            fstp qword ptr [recording_reset_words_00e56d08] }
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
