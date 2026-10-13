#include "task_scheduler.h"

#include <cassert>
#include <limits>

namespace nr2003::core {

void check_task_signals() {
    volatile LONG signal = 42;
    initialize_task_signal_005f8f30(&signal);
    assert(signal == -1);
    assert(acquire_task_signal_005f8f3e(&signal) == 1);
    assert(signal == 0);
    assert(acquire_task_signal_005f8f3e(&signal) == 0);
    assert(signal == 1);
    release_task_signal_005f8f51(&signal);
    release_task_signal_005f8f51(&signal);
    assert(signal == -1);
    signal = (std::numeric_limits<LONG>::max)();
    assert(acquire_task_signal_005f8f3e(&signal) == 0);
    assert(signal == (std::numeric_limits<LONG>::min)());
    release_task_signal_005f8f51(&signal);
    assert(signal == (std::numeric_limits<LONG>::max)());

    TaskThread thread{};
    thread.running = 1;
    thread.close_005f9100();
    assert(thread.running == 1 && thread.closed == 0);
    InitializeCriticalSection(&thread.first_lock);
    InitializeCriticalSection(&thread.second_lock);
    InitializeCriticalSection(&thread.third_lock);
    InitializeCriticalSection(&thread.fourth_lock);
    EnterCriticalSection(&thread.first_lock);
    EnterCriticalSection(&thread.first_lock);
    EnterCriticalSection(&thread.second_lock);
    thread.first_count = 2;
    thread.second_count = 1;
    thread.initialized = 1;
    thread.close_005f9100();
    assert(thread.first_count == 0 && thread.second_count == 0 && thread.third_count == 0);
    assert(thread.running == 0 && thread.closed == 1 && thread.initialized == 1);
    thread.close_005f9100();
    assert(thread.closed == 1);
}

}
