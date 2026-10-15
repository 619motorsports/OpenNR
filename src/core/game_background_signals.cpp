#include "game_background.h"

namespace nr2003::core {

// NR2003.exe 005F7C80, eleven bytes.
bool __cdecl foreground_running_005f7c80() { return task_signals_007559b8.foreground_begin != 0; }

// NR2003.exe 005F7C20, nineteen bytes; 005F7C40, twelve bytes.
bool __cdecl clock_smash_pending_005f7c20() {
    return task_signal_pending_005f8f5c(&task_signals_007559b8.third_signal) != 0;
}
void __cdecl clear_clock_smash_005f7c40() {
    initialize_task_signal_005f8f30(&task_signals_007559b8.third_signal);
}

// NR2003.exe 005F8F5C, nineteen bytes.
std::int32_t __cdecl task_signal_pending_005f8f5c(volatile LONG* signal) { return *signal != -1 ? 1 : 0; }

// NR2003.exe 005F7FF0, twelve bytes. Preserve the two separate volatile reads.
std::uint64_t __cdecl expected_task_wake_005f7ff0() {
    const auto low = task_scheduler_00f72154.expected_wake_low;
    const auto high = task_scheduler_00f72154.expected_wake_high;
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

}
