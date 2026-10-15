#include "game_server_session_transition.h"
#include "task_clock_math.h"
#include "game_main.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include "../network/socket_service.h"

namespace nr2003::core {
const double server_tick_scale_006ed6d0 = 0.4;
const double server_tick_scale_006f54c8 = 0.65;

// NR2003.exe 005462B0, 254 bytes. The final interval is added twice in the native stop comparison.
void __cdecl update_server_phase_two_005462b0() {
    const auto phase = game_server_phase_count_00544e90();
    if (phase == 1) {
        step_server_session_00545e80();
        return;
    }
    if (phase != 2) return;
    const auto active = static_cast<std::uint8_t>(nr::physics::check_default_model_00502460());
    const auto cycles = static_cast<std::int64_t>(task_cpu_rate_005f7fb0());
    double rounded_cycles;
    __asm {
        fild cycles
        fstp rounded_cycles
    }
    const auto rate = network::task_rate_005f7c50();
    const auto* factor = active ? &server_tick_scale_006ed6d0 : &server_tick_scale_006f54c8;
    std::uint64_t budget;
    __asm {
        fild rate
        fdivr rounded_cycles
        mov ecx, factor
        fmul qword ptr [ecx]
        call ftol_006c5018
        mov dword ptr budget, eax
        mov dword ptr budget[4], edx
    }
    std::uint64_t elapsed = 0;
    if (budget != 0) {
        for (;;) {
            const auto before = rdtsc_005cfcfc();
            step_server_session_00545e80();
            const auto after = rdtsc_005cfcfc();
            const auto delta = after - before;
            elapsed += delta;
            if (elapsed + delta >= budget) break;
        }
    }
    if (nr::physics::race_mode_005099b0() == 7 && game_server_model_mode_00509b60(-1) == 6)
        finish_server_phase_two_005467e0();
}
}
