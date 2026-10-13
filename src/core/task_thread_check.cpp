#include "task_thread.h"

#include <cassert>
#include <limits>

namespace nr2003::core {

void check_task_thread_rotation() {
    TaskThread thread{};
    InitializeCriticalSection(&thread.first_lock);
    InitializeCriticalSection(&thread.second_lock);
    InitializeCriticalSection(&thread.third_lock);
    InitializeCriticalSection(&thread.fourth_lock);
    thread.value_78 = 1;
    thread.running = 1;
    thread.sleep_005f9230();
    assert(thread.initialized == 1 && thread.value_5c == 1 && thread.value_78 == 0);
    assert(thread.first_count == 0 && thread.second_count == 1 && thread.third_count == 0);
    thread.advance_005f91b0();
    assert(thread.value_5c == 2 && thread.value_78 == 1);
    assert(thread.first_count == 0 && thread.second_count == 0 && thread.third_count == 1);
    thread.sleep_005f9230();
    assert(thread.value_5c == 0 && thread.value_78 == 0);
    assert(thread.first_count == 1 && thread.second_count == 0 && thread.third_count == 0);
    thread.value_78 = (std::numeric_limits<LONG>::max)();
    thread.advance_005f91b0();
    assert(thread.value_78 == (std::numeric_limits<LONG>::min)());
    thread.sleep_005f9230();
    assert(thread.value_78 == (std::numeric_limits<LONG>::max)());
    thread.running = 0;
    const LONG current = thread.value_5c;
    thread.advance_005f91b0();
    thread.sleep_005f9230();
    assert(thread.value_5c == current && thread.value_78 == (std::numeric_limits<LONG>::max)());
    assert(thread.first_count == 0 && thread.second_count == 0 && thread.third_count == 1);
    thread.close_005f9100();
    assert(thread.closed == 1 && thread.third_count == 0);
}

}
