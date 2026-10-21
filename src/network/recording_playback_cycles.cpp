#include "recording_playback.h"
#include "socket_service.h"
#include "core/task_scheduler.h"
#include "core/task_clock_math.h"

namespace nr2003::network {
float __cdecl recorded_rate_adjust_005f7b20() {
    return *reinterpret_cast<volatile float*>(&core::task_signals_007559b8.rate_adjust);
}

std::uint64_t __cdecl cycles_per_game_tick_005f7bd0() {
    const auto frequency = core::task_cpu_rate_005f7fb0();
    double rounded;
    __asm {
        fild qword ptr frequency
        fstp qword ptr rounded
    }
    const auto rate = task_rate_005f7c50();
    std::uint64_t result;
    using core::ftol_006c5018;
    __asm {
        fild rate
        call recorded_rate_adjust_005f7b20
        fmulp st(1), st(0)
        fdivr qword ptr rounded
        call ftol_006c5018
        mov dword ptr result, eax
        mov dword ptr [result + 4], edx
    }
    return result;
}
}
