#include "task_clock.h"
#include "task_clock_math.h"

#include <cstring>
#include <mmsystem.h>

namespace nr2003::core {

std::uint8_t cpu_calibrated_00f72750{};
std::uint8_t cpu_driver_00f72760{};
std::uint32_t timer_period_00f72764{};
std::uint8_t timer_period_initialized_00f72768{};

std::int32_t __cdecl register_exit_006c4f40(void (__cdecl* function)());

void __cdecl sample_tick_cycles_005f94b0(DWORD* tick, std::uint64_t* cycles) {
    const DWORD first = GetTickCount();
    DWORD current;
    do {
        current = GetTickCount();
        *cycles = rdtsc_005cfcfc();
    } while (current == first);
    *tick = current;
}

std::uint64_t __cdecl sample_cpu_rate_005f9350() {
    const HANDLE thread = GetCurrentThread();
    const int priority = GetThreadPriority(thread);
    bool changed = false;
    if (priority != THREAD_PRIORITY_TIME_CRITICAL) {
        changed = SetThreadPriority(thread, THREAD_PRIORITY_TIME_CRITICAL) != 0;
    }
    std::uint64_t samples[11];
    for (auto& sample : samples) {
        DWORD first_tick;
        DWORD last_tick;
        std::uint64_t first_cycles;
        std::uint64_t last_cycles;
        sample_tick_cycles_005f94b0(&first_tick, &first_cycles);
        do {
            sample_tick_cycles_005f94b0(&last_tick, &last_cycles);
        } while (last_tick - first_tick < 75);
        sample = ((last_cycles - first_cycles) / (last_tick - first_tick)) * 1000;
    }
    if (changed) {
        SetThreadPriority(thread, priority);
    }
    return select_cpu_sample(samples);
}

std::uint64_t __cdecl query_cpu_driver_005f9580(TaskClockDevice* device) {
    std::uint32_t result = 0;
    std::uint32_t bytes;
    std::uint8_t buffer[0x6c];
    if (cpu_driver_00f72760 != 0) {
        device->ioctl_006c38d8(0x80002004, buffer, sizeof(buffer), &result, sizeof(result), &bytes);
        return static_cast<std::uint64_t>(result) << 8;
    }
    const std::uint32_t operation = 1;
    std::memcpy(buffer + 0x10, &operation, sizeof(operation));
    device->ioctl_006c38d8(1, buffer, sizeof(buffer), buffer, sizeof(buffer), &bytes);
    std::memcpy(&result, buffer + 0x1c, sizeof(result));
    return static_cast<std::uint64_t>(result) << 8;
}

void __cdecl calibrate_cpu_005f94e0() {
    cpu_calibrated_00f72750 = 1;
    TaskClockDevice device;
    device.construct_006c38cc();
    bool opened = false;
    const auto version = windows_version_005cfeb2();
    if (version == 1) {
        opened = device.open_006c38de("\\\\.\\vcpu2.vxd");
        cpu_driver_00f72760 = 0;
    } else if (version == 2) {
        opened = device.open_006c38de("\\\\.\\PAPYCPU2");
        cpu_driver_00f72760 = opened;
    }
    if (opened) {
        cpu_rate_00f72758 = query_cpu_driver_005f9580(&device);
        device.close_006c38e4();
    } else {
        cpu_rate_00f72758 = sample_cpu_rate_005f9350();
    }
    device.destroy_006c38d2();
}

void __cdecl initialize_time_period_005f9600() {
    timer_period_initialized_00f72768 = 1;
    register_exit_006c4f40(end_time_period_005f9660);
    TIMECAPS capabilities;
    timeGetDevCaps(&capabilities, sizeof(capabilities));
    timer_period_00f72764 = 1;
    if (capabilities.wPeriodMin > 1) {
        timer_period_00f72764 = capabilities.wPeriodMin;
    }
    if (capabilities.wPeriodMax < timer_period_00f72764) {
        timer_period_00f72764 = capabilities.wPeriodMax;
    }
    timeBeginPeriod(timer_period_00f72764);
}

void __cdecl end_time_period_005f9660() {
    if (timer_period_00f72764 != 0) {
        timeEndPeriod(timer_period_00f72764);
        timer_period_00f72764 = 0;
    }
}

}
