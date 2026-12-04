#include "task_scheduler.h"

namespace nr2003::core {

void __cdecl initialize_task_signal_005f8f30(volatile LONG* signal) {
    *signal = -1;
}

std::int32_t __cdecl acquire_task_signal_005f8f3e(volatile LONG* signal) {
    return InterlockedIncrement(signal) == 0 ? 1 : 0;
}

void __cdecl release_task_signal_005f8f51(volatile LONG* signal) {
    InterlockedDecrement(signal);
}

std::int32_t __cdecl resume_task_thread_005f8f70(HANDLE thread, const char*, std::uint32_t) {
    return ResumeThread(thread) != 0xFFFFFFFF ? 1 : 0;
}

DWORD __cdecl suspend_task_thread_005f8f90(HANDLE thread, const char*, std::uint32_t) {
    return SuspendThread(thread);
}

void __thiscall TaskThread::close_005f9100() {
    if (initialized != 0 && closed == 0) {
        running = 0;
        closed = 1;
        while (first_count > 0) {
            LeaveCriticalSection(&first_lock);
            --first_count;
        }
        while (second_count > 0) {
            LeaveCriticalSection(&second_lock);
            --second_count;
        }
        while (third_count > 0) {
            LeaveCriticalSection(&third_lock);
            --third_count;
        }
        DeleteCriticalSection(&fourth_lock);
        DeleteCriticalSection(&third_lock);
        DeleteCriticalSection(&second_lock);
        DeleteCriticalSection(&first_lock);
    }
}

}
