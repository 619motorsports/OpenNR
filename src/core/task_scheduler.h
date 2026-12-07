#pragma once
#include "../platform/msvc_alias.h"

#include "game_main.h"

#include <windows.h>

namespace nr2003::network {
extern std::int32_t task_rate_override_00755a18;
extern std::int32_t task_rate_value_007559b4;
}

namespace nr2003::core {

using TaskPredicate = bool (__cdecl*)();
using ForegroundAction = void (__cdecl*)(void*, void*);
using ActionRequest = void (__cdecl*)(ForegroundAction, void*, void*);

#pragma pack(push, 4)
struct TaskThread {
    HANDLE thread;
    DWORD thread_id;
    CRITICAL_SECTION first_lock;
    CRITICAL_SECTION second_lock;
    CRITICAL_SECTION third_lock;
    volatile LONG first_count;
    volatile LONG second_count;
    volatile LONG third_count;
    LONG value_5c;
    CRITICAL_SECTION fourth_lock;
    LONG value_78;
    TaskFunction function;
    volatile std::uint8_t initialized;
    volatile std::uint8_t running;
    volatile std::uint8_t closed;
    char name[9];

    void __thiscall initialize_005f8fe0(TaskFunction callback, std::int32_t priority, const char* thread_name);
    void __thiscall close_005f9100();
    void __thiscall advance_005f91b0();
    void __thiscall sleep_005f9230();
};

struct TaskScheduler {
    std::uint8_t rate_initialized;
    std::uint8_t unknown_00f72155[3];
    ActionRequest saved_action_request;
    DWORD foreground_thread_id;
    TaskFunction volatile timer_callback;
    HANDLE foreground_thread;
    HANDLE timer_thread;
    DWORD timer_thread_id;
    std::uint8_t unknown_00f72170[0x28];
    TaskThread server;
    volatile std::uint8_t timer_running;
    std::uint8_t unknown_00f72225[3];
    TaskPredicate saved_server;
    volatile std::uint8_t foreground_running;
    std::uint8_t unknown_00f7222d[3];
    HANDLE main_thread;
    std::uint8_t unknown_00f72234[0x24];
    DWORD value_00f72258;
    DWORD background_owner;
    DWORD server_owner;
    TaskPredicate saved_background;
    TaskPredicate saved_foreground;
    DWORD interrupt_thread_id;
    TaskThread background;
    volatile LONG pending_interrupts;
    volatile std::uint8_t timer_enabled;
    std::uint8_t unknown_00f72301[3];
    volatile std::uint32_t callback_cycles;
    std::uint32_t begin_count;
    volatile std::uint8_t tasks_enabled;
    std::uint8_t unknown_00f7230d[3];
    double cycles_to_milliseconds;
    volatile std::int32_t timer_rate;
    std::uint32_t unknown_00f7231c;
    volatile std::uint32_t next_wake_low;
    volatile std::uint32_t next_wake_high;
    volatile std::uint32_t expected_wake_low;
    volatile std::uint32_t expected_wake_high;
    std::uint32_t value_00f72330;
    std::uint32_t value_00f72334;
    std::uint32_t value_00f72338;
    LONG value_00f7233c;
    LONG value_00f72340;
    volatile std::uint8_t active;
    std::uint8_t unknown_00f72345[3];
    std::uint64_t last_wake;
};
#pragma pack(pop)

struct TaskCommunication {
    void* functions[5];
};

struct TaskSignals {
    float rate_adjust;
    volatile LONG counter_bc;
    volatile LONG counter_c0;
    volatile LONG interrupt_count;
    volatile LONG ignored_interrupt_count;
    volatile LONG first_signal;
    volatile LONG second_signal;
    volatile LONG count_d4;
    ForegroundAction volatile pending_action;
    void* volatile action_second;
    void* volatile action_first;
    volatile LONG action_active;
    TaskCommunication communication;
    TaskFunction interrupt_function;
    volatile LONG third_signal;
    volatile LONG foreground_begin;
    volatile LONG background_running;
    volatile LONG server_running;
    volatile LONG execution_mode;
    volatile LONG running;
};

NR_ASSERT_LAYOUT_32((sizeof(TaskThread) == 0x8C), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskThread, first_lock) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskThread, first_count) == 0x50), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskThread, fourth_lock) == 0x60), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskThread, initialized) == 0x80), "");
NR_ASSERT_LAYOUT_32((sizeof(TaskScheduler) == 0x1FC), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskScheduler, server) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskScheduler, main_thread) == 0xDC), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskScheduler, background) == 0x11C), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskScheduler, pending_interrupts) == 0x1A8), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskScheduler, cycles_to_milliseconds) == 0x1BC), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskScheduler, active) == 0x1F0), "");
NR_ASSERT_LAYOUT_32((sizeof(TaskSignals) == 0x60), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskSignals, pending_action) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskSignals, communication) == 0x30), "");
NR_ASSERT_LAYOUT_32((offsetof(TaskSignals, third_signal) == 0x48), "");

extern TaskScheduler task_scheduler_00f72154;
extern TaskSignals task_signals_007559b8;
extern TaskFunction task_callbacks_007559a8[3];
extern float task_rate_margin_007559a0;
extern std::uint64_t cpu_rate_00f72758;

TaskPredicate __cdecl replace_foreground_006c3950(TaskPredicate function);
TaskPredicate __cdecl replace_background_006c394a(TaskPredicate function);
TaskPredicate __cdecl replace_server_006c3944(TaskPredicate function);
ActionRequest __cdecl replace_action_request_006c393e(ActionRequest function);
void __cdecl papy_exit_process_006c38c6(std::uint32_t result, bool report);

void __cdecl begin_task_timer_005f8080(TaskFunction function, std::int32_t rate);
void __cdecl end_task_timer_005f8530();
void __cdecl set_task_timer_rate_005f84c0(std::int32_t rate);
void __cdecl set_task_rate_adjust_005f7b30(float value);
std::uint64_t __cdecl task_cpu_rate_005f7fb0();
std::uint64_t __cdecl cpu_rate_value_005f9340();
void __cdecl timer_callback_005f7fc0();
DWORD WINAPI timer_thread_005f8230(void* argument);
DWORD WINAPI foreground_thread_005f8800(void* argument);
bool __cdecl in_foreground_005f8850();
bool __cdecl in_background_005f8870();
bool __cdecl in_server_005f8890();
bool __cdecl in_interrupt_005f88b0();
bool __cdecl background_running_005f7c90();
bool __cdecl server_running_005f7ca0();
void __cdecl register_task_communication_005f7a80(TaskCommunication* functions);
void __cdecl register_interrupt_005f7c10(TaskFunction function);
std::int32_t __cdecl default_task_communication_005f7c70();
void __cdecl request_foreground_action_005f79a0(ForegroundAction function, void* first, void* second);
void __cdecl service_foreground_request_005f7a00();
void __cdecl background_sleep_005f7f90();
void __cdecl start_background_server_005f7e70();
void __cdecl timer_service_005f7710();
void __cdecl initialize_time_period_005f9600();
void __cdecl calibrate_cpu_005f94e0();
const char* __cdecl find_string_006c5910(const char* input, const char* substring);

void __cdecl initialize_task_signal_005f8f30(volatile LONG* signal);
std::int32_t __cdecl acquire_task_signal_005f8f3e(volatile LONG* signal);
void __cdecl release_task_signal_005f8f51(volatile LONG* signal);
std::int32_t __cdecl resume_task_thread_005f8f70(HANDLE thread, const char* file, std::uint32_t line);
DWORD __cdecl suspend_task_thread_005f8f90(HANDLE thread, const char* file, std::uint32_t line);
void check_task_signals();
void check_task_thread_rotation();

}
