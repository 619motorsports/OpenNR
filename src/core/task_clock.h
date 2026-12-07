#pragma once
#include "../platform/msvc_alias.h"

#include "task_scheduler.h"

namespace nr2003::core {

struct TaskClockDevice {
    void* implementation;

    void __thiscall construct_006c38cc();
    void __thiscall destroy_006c38d2();
    bool __thiscall open_006c38de(const char* name);
    bool __thiscall close_006c38e4();
    bool __thiscall ioctl_006c38d8(std::uint32_t code, void* input, std::uint32_t input_size,
                                 void* output, std::uint32_t output_size, std::uint32_t* bytes);
};

NR_ASSERT_LAYOUT_32((sizeof(TaskClockDevice) == 4), "");

extern std::uint8_t cpu_calibrated_00f72750;
extern std::uint8_t cpu_driver_00f72760;
extern std::uint32_t timer_period_00f72764;
extern std::uint8_t timer_period_initialized_00f72768;
extern std::uint8_t task_watchdog_00755a20;

std::int32_t __cdecl windows_version_005cfeb2();
std::uint64_t __cdecl sample_cpu_rate_005f9350();
void __cdecl sample_tick_cycles_005f94b0(DWORD* tick, std::uint64_t* cycles);
std::uint64_t __cdecl query_cpu_driver_005f9580(TaskClockDevice* device);
void __cdecl end_time_period_005f9660();
std::int64_t __cdecl cycles_to_sleep_005f84b0(std::int64_t cycles);

}
