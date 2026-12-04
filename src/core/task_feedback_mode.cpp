#include "task_feedback.h"
#include "task_scheduler.h"

namespace nr2003::core {

// NR2003.exe 005F8A20..005F8A25.
LONG __cdecl foreground_request_mode_005f8a20() {
    return foreground_request_mode_00755a1c;
}

// NR2003.exe 005F8A30..005F8A39.
void __cdecl set_foreground_request_mode_005f8a30(LONG mode) {
    foreground_request_mode_00755a1c = mode;
}

volatile std::uint8_t task_adjust_foreground_priority_00755a21 = 1;
volatile DWORD task_previous_foreground_priority_00755a24 = HIGH_PRIORITY_CLASS;

// 005F8A40 queues 005F8A60; 005F8AC0 queues 005F8AE0.
void __cdecl suspend_foreground_requests_005f8a40() {
    request_foreground_action_005f79a0([](void*, void*) {
        suspend_foreground_requests(foreground_request_mode_00755a1c, task_adjust_foreground_priority_00755a21,
                                    task_previous_foreground_priority_00755a24);
    }, nullptr, nullptr);
}

void __cdecl resume_foreground_requests_005f8ac0() {
    request_foreground_action_005f79a0([](void*, void*) {
        resume_foreground_requests(foreground_request_mode_00755a1c, task_adjust_foreground_priority_00755a21,
                                   task_previous_foreground_priority_00755a24);
    }, nullptr, nullptr);
}

}
