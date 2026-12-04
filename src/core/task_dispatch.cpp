#include "task_feedback.h"

namespace nr2003::core {

void __cdecl advance_background_signal_005f78f0() {
    auto& signals = task_signals_007559b8;
    if (acquire_task_signal_005f8f3e(&signals.first_signal) != 0) {
        signals.counter_bc = static_cast<LONG>(static_cast<std::uint32_t>(signals.counter_bc) + 1);
        advance_background_005f7f10();
        release_task_signal_005f8f51(&signals.first_signal);
        return;
    }
    signals.count_d4 = static_cast<LONG>(static_cast<std::uint32_t>(signals.count_d4) + 1);
    release_task_signal_005f8f51(&signals.first_signal);
}

void __cdecl advance_server_signal_005f7940() {
    task_signals_007559b8.counter_c0 = static_cast<LONG>(
        static_cast<std::uint32_t>(task_signals_007559b8.counter_c0) + 1);
    suspend_background_advance_server_005f7f30();
}

void __cdecl suspend_background_advance_server_005f7f30() {
    suspend_task_thread_005f8f90(task_scheduler_00f72154.background.thread,
        "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp", 0x287);
    task_scheduler_00f72154.server.advance_005f91b0();
    resume_task_thread_005f8f70(task_scheduler_00f72154.background.thread,
        "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp", 0x28B);
}

}
