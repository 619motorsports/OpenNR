#pragma once

#include "task_thread.h"

namespace nr2003::core {

extern float feedback_count_00f7213c;
extern float feedback_rate_00f72140;
extern float feedback_previous_00f72150;
extern volatile LONG foreground_request_mode_00755a1c;
LONG __cdecl foreground_request_mode_005f8a20();
void __cdecl set_foreground_request_mode_005f8a30(LONG);

inline void suspend_foreground_requests(volatile LONG& mode, const volatile std::uint8_t& adjust_priority,
                                        volatile DWORD& previous_priority) {
    const auto enabled = adjust_priority;
    mode = 1;
    if (!enabled) return;
    const auto priority = GetPriorityClass(GetCurrentProcess());
    previous_priority = priority;
    if (priority == IDLE_PRIORITY_CLASS) return;
    const auto lowered = priority == REALTIME_PRIORITY_CLASS ? HIGH_PRIORITY_CLASS
                       : priority == HIGH_PRIORITY_CLASS ? NORMAL_PRIORITY_CLASS : IDLE_PRIORITY_CLASS;
    SetPriorityClass(GetCurrentProcess(), lowered);
}

inline void resume_foreground_requests(volatile LONG& mode, const volatile std::uint8_t& adjust_priority,
                                       const volatile DWORD& previous_priority) {
    const auto enabled = adjust_priority;
    mode = 0;
    if (!enabled) return;
    const auto priority = previous_priority;
    if (priority != IDLE_PRIORITY_CLASS) SetPriorityClass(GetCurrentProcess(), priority);
}

void __cdecl advance_background_signal_005f78f0();
void __cdecl advance_server_signal_005f7940();
void __cdecl suspend_background_advance_server_005f7f30();
void __cdecl disable_background_005f8940();
void __cdecl enable_background_005f8980();
void __cdecl drain_background_005f8990();
void __cdecl reset_task_rate_adjust_005f7ae0();
void check_task_feedback_reset();

}
