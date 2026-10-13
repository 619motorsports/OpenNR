#include "task_thread.h"
#include "series_profiles.h"

namespace nr2003::core {

void __thiscall TaskThread::initialize_005f8fe0(TaskFunction callback, std::int32_t priority,
                                              const char* thread_name) {
    copy_n_006c4b00(name, thread_name, 9);
    initialized = 0;
    running = 1;
    value_78 = 1;
    name[8] = 0;
    function = callback;
    value_5c = 0;
    InitializeCriticalSection(&first_lock);
    InitializeCriticalSection(&second_lock);
    InitializeCriticalSection(&third_lock);
    InitializeCriticalSection(&fourth_lock);
    EnterCriticalSection(&first_lock);
    first_count = 1;
    EnterCriticalSection(&second_lock);
    second_count = 1;
    third_count = 0;
    const HANDLE created = CreateThread(nullptr, 0, task_thread_entry_005f92c0, this,
                                         CREATE_SUSPENDED, &thread_id);
    thread = created;
    SetThreadPriority(created, priority);
    int attempts = 0;
    do {
        if (resume_task_thread_005f8f70(created,
            "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\papythread.cpp", 0x7D) != 0) {
            break;
        }
        ++attempts;
    } while (attempts < 10);
    if (attempts == 10) {
        char error[80];
        format_006c4f81(error, "Couldn't start %s thread.", name);
        OutputDebugStringA(error);
        papy_exit_process_006c38c6(1, true);
    }
    while (initialized == 0) {
        Sleep(5);
    }
}

}
