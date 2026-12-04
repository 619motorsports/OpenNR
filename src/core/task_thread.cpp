#include "task_thread.h"

namespace nr2003::core {

void __thiscall TaskThread::advance_005f91b0() {
    EnterCriticalSection(&fourth_lock);
    const LONG current = value_5c;
    if (running != 0) {
        value_78 = static_cast<LONG>(static_cast<std::uint32_t>(value_78) + 1);
        const LONG next = static_cast<LONG>(static_cast<std::uint32_t>(current) + 1) % 3;
        CRITICAL_SECTION* locks[]{&first_lock, &second_lock, &third_lock};
        volatile LONG* counts[]{&first_count, &second_count, &third_count};
        LeaveCriticalSection(locks[current]);
        *counts[current] = static_cast<LONG>(static_cast<std::uint32_t>(*counts[current]) - 1);
        *counts[next] = static_cast<LONG>(static_cast<std::uint32_t>(*counts[next]) + 1);
        value_5c = next;
        LeaveCriticalSection(&fourth_lock);
        EnterCriticalSection(locks[next]);
        return;
    }
    LeaveCriticalSection(&fourth_lock);
}

void __thiscall TaskThread::sleep_005f9230() {
    EnterCriticalSection(&fourth_lock);
    const LONG current = static_cast<const volatile LONG&>(value_5c);
    if (running != 0) {
        value_78 = static_cast<LONG>(static_cast<std::uint32_t>(value_78) - 1);
        const LONG next = static_cast<LONG>(static_cast<std::uint32_t>(current) + 1) % 3;
        CRITICAL_SECTION* locks[]{&first_lock, &second_lock, &third_lock};
        volatile LONG* counts[]{&first_count, &second_count, &third_count};
        if (initialized != 0) {
            LeaveCriticalSection(locks[current]);
            *counts[current] = static_cast<LONG>(static_cast<std::uint32_t>(*counts[current]) - 1);
        }
        *counts[next] = static_cast<LONG>(static_cast<std::uint32_t>(*counts[next]) + 1);
        value_5c = next;
        LeaveCriticalSection(&fourth_lock);
        initialized = 1;
        EnterCriticalSection(locks[next]);
        return;
    }
    LeaveCriticalSection(&fourth_lock);
}

DWORD WINAPI task_thread_entry_005f92c0(void* argument) {
    auto& state = *static_cast<TaskThread*>(argument);
    EnterCriticalSection(&state.third_lock);
    state.third_count = static_cast<LONG>(static_cast<std::uint32_t>(state.third_count) + 1);
    state.function();
    state.running = 0;
    EnterCriticalSection(&state.fourth_lock);
    const LONG current = state.value_5c;
    CRITICAL_SECTION* locks[]{&state.first_lock, &state.second_lock, &state.third_lock};
    volatile LONG* counts[]{&state.first_count, &state.second_count, &state.third_count};
    LeaveCriticalSection(locks[current]);
    *counts[current] = static_cast<LONG>(static_cast<std::uint32_t>(*counts[current]) - 1);
    const LONG previous = static_cast<LONG>(static_cast<std::uint32_t>(current) + 2) % 3;
    LeaveCriticalSection(locks[previous]);
    *counts[previous] = static_cast<LONG>(static_cast<std::uint32_t>(*counts[previous]) - 1);
    LeaveCriticalSection(&state.fourth_lock);
    return 0;
}

}
