#include "../platform/msvc_alias.h"
#include "task_clock_math.h"
#include "task_feedback.h"
#include "task_thread.h"
#include "task_update_drain.h"
#include "task_timer_loop.h"
#include "runtime/rts.h"
#include "runtime/rts_timestamp_import.h"

#include <cstring>
#include <intrin.h>
#include <mmsystem.h>

__declspec(dllimport) void __cdecl warn_General(std::int32_t, const char*, const char*, unsigned long);

namespace nr2003::server {

using core::TaskFunction;

// Server providers. None of these run against the Main scheduler state.
std::int32_t __cdecl register_exit_006c4a50(TaskFunction);
DWORD WINAPI timer_thread_005f7d40(void*);
void __cdecl timer_service_005f7220();
void __cdecl service_tasks_005f7290(bool interrupts, bool communication);
void* __cdecl primary_context_005c2860();
std::int32_t __cdecl context_mode_005c2830(void*);
bool __cdecl in_server_005f83a0();
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
void __cdecl dispatch_game_task_update_005ba890(std::uint32_t command, std::uint32_t payload);

extern "C" int (__cdecl* server_windows_version_006e8534)();
#pragma comment(linker, "/alternatename:_server_windows_version_006e8534=__imp_?versionGetWindowsVersion@@YAHXZ")

namespace {

std::int32_t __cdecl default_task_communication_005f7780() {
    return 0;
}

constexpr char task_source[] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\tasksupw.cpp";

} // namespace

// The common scheduler layout matches through 00F713BF, but this is a separate instance.
core::TaskScheduler task_scheduler_00f711c4{};
NR_ASSERT_LAYOUT_32((offsetof(core::TaskScheduler, begin_count) == 0x1B4), "");
NR_ASSERT_LAYOUT_32((offsetof(core::TaskScheduler, last_wake) == 0x1F4), "");
NR_ASSERT_LAYOUT_32((offsetof(core::TaskScheduler, expected_wake_low) == 0x1D4), "");
NR_ASSERT_LAYOUT_32((offsetof(core::TaskScheduler, server) + offsetof(core::TaskThread, thread_id) == 0x48), "");
NR_ASSERT_LAYOUT_32((offsetof(core::TaskScheduler, background) + offsetof(core::TaskThread, thread_id) == 0x120), "");
std::uint8_t cpu_calibrated_00f717c0;
std::uint64_t cpu_rate_00f717c8;
std::uint8_t cpu_driver_00f717d0;
UINT timer_period_00f717d4;
std::uint8_t timer_period_initialized_00f717d8;
TaskFunction task_callbacks_00754a10[3]{};
float task_rate_margin_00754a08 = 0.1f;
std::int32_t task_rate_value_00754a1c;
struct ServerTaskSignals {
    core::TaskSignals common;
    volatile std::int32_t rate_override;
    volatile LONG foreground_service_mode;
    std::uint8_t interrupt_watchdog;
    volatile std::uint8_t adjust_priority_00754a89;
    volatile DWORD previous_priority_00754a8c;
};
NR_ASSERT_LAYOUT_32((offsetof(ServerTaskSignals, rate_override) == 0x60), "");
NR_ASSERT_LAYOUT_32((offsetof(ServerTaskSignals, foreground_service_mode) == 0x64), "");
NR_ASSERT_LAYOUT_32((offsetof(ServerTaskSignals, interrupt_watchdog) == 0x68), "");
NR_ASSERT_LAYOUT_32((offsetof(ServerTaskSignals, adjust_priority_00754a89) == 0x69), "");
NR_ASSERT_LAYOUT_32((offsetof(ServerTaskSignals, previous_priority_00754a8c) == 0x6c), "");
ServerTaskSignals task_signals_00754a20{
    {1.0f, 0, 0, 0, 0, -1, -1, 0, nullptr, nullptr, nullptr, 0,
     {{reinterpret_cast<void*>(default_task_communication_005f7780), nullptr, nullptr, nullptr, nullptr}},
     nullptr, -1, 0, 0, 0, 0, 0},
    0, 0, 1, 1, HIGH_PRIORITY_CLASS
};

volatile std::uint8_t &__cdecl watchdog_profile_value_00754a88() {
    return task_signals_00754a20.interrupt_watchdog;
}

volatile std::uint8_t &__cdecl foreground_priority_profile_value_00754a89() {
    return task_signals_00754a20.adjust_priority_00754a89;
}

// 005F77C0 and 005F77D0 read the dedicated scheduler's counters.
std::int32_t __cdecl background_count_005f77c0() {
    return task_signals_00754a20.common.counter_bc;
}

std::int32_t __cdecl server_count_005f77d0() {
    return task_signals_00754a20.common.counter_c0;
}

std::int32_t __cdecl ignored_interrupt_count_005f77f0() {
    return task_signals_00754a20.common.ignored_interrupt_count;
}

void __cdecl set_server_count_005f7830(std::int32_t count) {
    task_signals_00754a20.common.counter_c0 = count;
}

// 005F7810 publishes the count before taking the third signal.
void __cdecl set_background_count_005f7810(std::int32_t count) {
    auto& signals = task_signals_00754a20.common;
    NR_ASSERT_LAYOUT_32((offsetof(core::TaskSignals, third_signal) == 0x48), "");
    signals.counter_bc = count;
    core::acquire_task_signal_005f8f3e(&signals.third_signal);
}

std::uint32_t __cdecl interrupt_count_005f77e0() {
    NR_ASSERT_LAYOUT_32((offsetof(ServerTaskSignals, common) + offsetof(core::TaskSignals, interrupt_count) == 0xc), "");
    return static_cast<std::uint32_t>(task_signals_00754a20.common.interrupt_count);
}

bool __cdecl in_foreground_005f8360() {
    auto& state = task_scheduler_00f711c4;
    return state.active == 0 || GetCurrentThreadId() == state.foreground_thread_id;
}

bool __cdecl in_background_005f8380() {
    const auto thread_id = task_scheduler_00f711c4.background.thread_id;
    return GetCurrentThreadId() == thread_id;
}

bool __cdecl in_interrupt_005f83c0() {
    const auto current = GetCurrentThreadId();
    return current == task_scheduler_00f711c4.interrupt_thread_id;
}

std::int32_t __cdecl task_thread_id_005f8400() {
    const auto current = GetCurrentThreadId();
    const volatile auto& state = task_scheduler_00f711c4;
    if (current == state.foreground_thread_id) return 0;
    if (current == state.background.thread_id) return 1;
    if (current == state.server.thread_id) return 2;
    if (current == state.interrupt_thread_id) return 3;
    return current == state.timer_thread_id ? 4 : 5;
}

bool __cdecl foreground_has_background_disabled_005f7460() {
    return in_foreground_005f8360() && task_signals_00754a20.common.first_signal != -1;
}

bool __cdecl foreground_is_servicing_background_005f7490() {
    return in_foreground_005f8360() && task_signals_00754a20.common.action_active != 0;
}

void __cdecl background_sleep_005f7aa0() {
    task_scheduler_00f711c4.background.sleep_005f9230();
}

void __cdecl server_sleep_005f7ab0() {
    task_scheduler_00f711c4.server.sleep_005f9230();
}

std::uint64_t __cdecl task_cpu_rate_005f7ac0() {
    return static_cast<const volatile std::uint64_t&>(cpu_rate_00f717c8);
}

void __cdecl request_foreground_action_005f74b0(RtsForegroundAction function, void* first, void* second) {
    if (!in_background_005f8380()) {
        function(first, second);
        return;
    }
    auto& signals = task_signals_00754a20.common;
    signals.action_first = first;
    signals.action_second = second;
    signals.pending_action = function;
    while (signals.pending_action != nullptr) {
        background_sleep_005f7aa0();
    }
}

LONG __cdecl foreground_request_mode_005f8530() {
    return task_signals_00754a20.foreground_service_mode;
}

void __cdecl set_foreground_request_mode_005f8540(LONG mode) {
    task_signals_00754a20.foreground_service_mode = mode;
}

// Server 005F8550 queues 005F8570; 005F85D0 queues 005F85F0.
void __cdecl suspend_foreground_requests_005f8550() {
    request_foreground_action_005f74b0([](void*, void*) {
        auto& signals = task_signals_00754a20;
        core::suspend_foreground_requests(signals.foreground_service_mode, signals.adjust_priority_00754a89,
                                          signals.previous_priority_00754a8c);
    }, nullptr, nullptr);
}

void __cdecl resume_foreground_requests_005f85d0() {
    request_foreground_action_005f74b0([](void*, void*) {
        auto& signals = task_signals_00754a20;
        core::resume_foreground_requests(signals.foreground_service_mode, signals.adjust_priority_00754a89,
                                         signals.previous_priority_00754a8c);
    }, nullptr, nullptr);
}

// Server 005F7630 reads the live rate adjustment.
__declspec(noinline) float __cdecl task_rate_adjust_005f7630() {
    return static_cast<const volatile float&>(task_signals_00754a20.common.rate_adjust);
}

void __cdecl set_task_rate_adjust_005f7640(float value) {
    auto& margin = task_rate_margin_00754a08;
    if (task_scheduler_00f711c4.rate_initialized == 0) {
        task_scheduler_00f711c4.rate_initialized = 1;
        if (margin < 0.05f) {
            margin = 0.05f;
        } else if (margin > 0.5f) {
            margin = 0.5f;
        }
    }
    const double upper = 1.0 + margin;
    if (value > upper) {
        value = static_cast<float>(upper);
    }
    const double lower = 1.0 - margin;
    task_signals_00754a20.common.rate_adjust = value < lower ? static_cast<float>(lower) : value;
}

void __cdecl register_task_communication_005f7590(const core::TaskCommunication* functions) {
    task_signals_00754a20.common.communication = functions != nullptr ? *functions : core::TaskCommunication{{
        reinterpret_cast<void*>(default_task_communication_005f7780), nullptr, nullptr, nullptr, nullptr
    }};
}

void __cdecl register_interrupt_005f7720(TaskFunction function) {
    task_signals_00754a20.common.interrupt_function = function;
}

bool __cdecl background_running_005f77a0() {
    return task_signals_00754a20.common.background_running != 0;
}

bool __cdecl server_running_005f77b0() {
    return task_signals_00754a20.common.server_running != 0;
}

// Server 005F7790, 005F7730, and 005F7750 read or reset the scheduler signals.
bool __cdecl foreground_running_005f7790() {
    return task_signals_00754a20.common.foreground_begin != 0;
}

bool __cdecl clock_smash_pending_005f7730() {
    return task_signals_00754a20.common.third_signal != -1;
}

void __cdecl clear_clock_smash_005f7750() {
    task_signals_00754a20.common.third_signal = -1;
}

// 005F7B00 reads low before high.
std::uint64_t __cdecl expected_task_wake_005f7b00() {
    const auto low = task_scheduler_00f711c4.expected_wake_low;
    const auto high = task_scheduler_00f711c4.expected_wake_high;
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

namespace {

void advance_background_005f7a20() {
    if (background_running_005f77a0()) {
        // Server 005F8CC0 has the same body as this shared TaskThread method.
        task_scheduler_00f711c4.background.advance_005f91b0();
    }
}

void drain_background_005f84a0() {
    auto& signals = task_signals_00754a20.common;
    while (core::acquire_task_signal_005f8f3e(&signals.second_signal) == 0) {
        core::release_task_signal_005f8f51(&signals.second_signal);
        Sleep(1);
    }
    core::release_task_signal_005f8f51(&signals.first_signal);
    while (signals.count_d4 > 0) {
        signals.count_d4 = static_cast<LONG>(static_cast<std::uint32_t>(signals.count_d4) - 1);
        signals.counter_bc = static_cast<LONG>(static_cast<std::uint32_t>(signals.counter_bc) + 1);
        advance_background_005f7a20();
    }
    core::release_task_signal_005f8f51(&signals.second_signal);
}

void advance_background_signal_005f7400() {
    auto& signals = task_signals_00754a20.common;
    if (core::acquire_task_signal_005f8f3e(&signals.first_signal) != 0) {
        signals.counter_bc = static_cast<LONG>(static_cast<std::uint32_t>(signals.counter_bc) + 1);
        advance_background_005f7a20();
    } else {
        signals.count_d4 = static_cast<LONG>(static_cast<std::uint32_t>(signals.count_d4) + 1);
    }
    core::release_task_signal_005f8f51(&signals.first_signal);
}

void advance_server_005f7a40() {
    auto& state = task_scheduler_00f711c4;
    const auto& background_handle = static_cast<HANDLE const volatile&>(state.background.thread);
    core::suspend_task_thread_005f8f90(background_handle, task_source, 0x287);
    state.server.advance_005f91b0();
    core::resume_task_thread_005f8f70(background_handle, task_source, 0x28B);
}

void advance_server_signal_005f7450() {
    auto& count = task_signals_00754a20.common.counter_c0;
    count = static_cast<LONG>(static_cast<std::uint32_t>(count) + 1);
    advance_server_005f7a40();
}

} // namespace

void __cdecl disable_background_005f8450() {
    auto& signal = task_signals_00754a20.common.first_signal;
    while (core::acquire_task_signal_005f8f3e(&signal) == 0) {
        core::release_task_signal_005f8f51(&signal);
        Sleep(1);
    }
}

void __cdecl enable_background_005f8490() {
    drain_background_005f84a0();
}

volatile core::TaskStateRegistration task_state_registrations_00f713c8[64];
core::TaskStateCycles task_state_previous_cycles_00f71708;
core::TaskStateCycles task_state_cycles_00f71710;
volatile std::int32_t task_state_wait_count_00f71718;
volatile std::int32_t task_state_wait_limit_00754d24 = 1;
volatile std::int32_t task_state_background_count_00754d28 = -1;

namespace {
char task_state_unregistered_00754d2c[] = "Unregistered";
char task_state_unregistered_00754d3c[] = "Unregistered";
constexpr core::task_state_exchange::State exchange{
    task_state_registrations_00f713c8, task_state_previous_cycles_00f71708, task_state_cycles_00f71710,
    task_state_wait_count_00f71718, task_state_wait_limit_00754d24, task_state_background_count_00754d28
};

void set_task_registration(volatile core::TaskStateRegistration& row, const char* name,
                           core::TaskStateRead read, core::TaskStateRelease release) {
    row.name = name;
    row.read = read;
    row.release = release;
    row.active = 0;
}
}

// 005F8620, 005F8660, 005F8690. Both unregistered labels have separate homes.
void __cdecl initialize_task_states_005f8620() {
    for (auto& row : task_state_registrations_00f713c8)
        set_task_registration(row, task_state_unregistered_00754d2c, nullptr, nullptr);
}

void __cdecl register_task_state_005f8660(std::uint32_t index, const char* name,
                                        core::TaskStateRead read, core::TaskStateRelease release) {
    set_task_registration(task_state_registrations_00f713c8[index], name, read, release);
}

void __cdecl unregister_task_state_005f8690(std::uint32_t index) {
    set_task_registration(task_state_registrations_00f713c8[index], task_state_unregistered_00754d3c,
                          nullptr, nullptr);
}

void __cdecl acquire_task_states_005f86c0(std::uint32_t count, core::TaskStateRequest* requests,
                                        core::TaskStateCycles* elapsed) {
    core::task_state_exchange::acquire<background_running_005f77a0, background_count_005f77c0,
        disable_background_005f8450, enable_background_005f8490, ::rdtsc>(exchange, count, requests, elapsed);
}

void __cdecl release_task_states_005f87c0(std::uint32_t count, core::TaskStateRequest* requests) {
    core::task_state_exchange::release<disable_background_005f8450, enable_background_005f8490>(
        exchange.registrations, count, requests);
}

void __cdecl set_task_wait_limit_005f8820(std::int32_t limit) {
    task_state_wait_limit_00754d24 = limit < 1 ? 1 : limit > 8 ? 8 : limit;
}

namespace {
#pragma pack(push, 1)
struct TaskUpdateRequest {
    std::uint32_t first_cookie, first;
    std::uint8_t pending;
    std::uint32_t second, last_cookie;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TaskUpdateRequest) == 17 && offsetof(TaskUpdateRequest, pending) == 8), "");

volatile TaskUpdateRequest& task_update_fields(std::uint8_t* bytes) {
    return *reinterpret_cast<volatile TaskUpdateRequest*>(bytes);
}

auto& task_update_callback_00f717b8() {
    return *reinterpret_cast<core::TaskUpdateCallback volatile*>(server_zero_state_00760000 + (0xf717b8 - 0x760000));
}

auto& task_update_queue_00f717a4() {
    return *reinterpret_cast<network::RtsRingDescriptor*>(server_zero_state_00760000 + (0xf717a4 - 0x760000));
}

constexpr char task_update_overflow_source_00754d4c[] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\fgmsg.c";
constexpr char task_update_cookie_source_00754d9c[] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\fgmsg.c";

constexpr std::uint32_t background_file_request_address = 0xc6833c;
constexpr std::uint32_t background_file_path_address = 0xc5e668;

// 005F8990 warns before reading the live pending byte.
bool task_update_complete_005f8990(std::uint8_t* request) {
    auto& fields = task_update_fields(request);
    if (fields.first_cookie != 0x4d414421u || fields.last_cookie != 0x434f5753u)
        warn_General(4, "Bad cookie(1)!", task_update_cookie_source_00754d9c, 0xb3);
    return fields.pending == 0;
}
}

// 005F8880 publishes the callback before queue setup at 005F8850.
void __cdecl set_task_update_callback_005f8880(core::TaskUpdateCallback callback) {
    task_update_callback_00f717b8() = callback;
}

void __cdecl initialize_task_updates_005f8850(core::TaskUpdateCallback callback) {
    set_task_update_callback_005f8880(callback);
    ringbufInit(&task_update_queue_00f717a4(), 33, 4, server_zero_state_00760000 + (0xf71720 - 0x760000));
}

// 005F8890 leaves queued pointers in place.
void __cdecl detach_task_update_callback_005f8890() {
    ringbufUsed(&task_update_queue_00f717a4());
    task_update_callback_00f717b8() = nullptr;
}

// 005F8900 sets both argument words and clears the pending byte.
void __cdecl initialize_task_update_request_005f8900(std::uint8_t* request, std::uint32_t first, std::uint32_t second) {
    auto& fields = task_update_fields(request);
    fields.first = first;
    fields.second = second;
    fields.pending = 0;
    fields.first_cookie = 0x4d414421u;
    fields.last_cookie = 0x434f5753u;
}

// 005F88B0. The request may be null when the caller only checks capacity.
__declspec(noinline) bool __cdecl task_update_available_005f88b0(std::uint8_t* request) {
    if (!background_running_005f77a0()) return true;
    return ringbufAvail(&task_update_queue_00f717a4()) > 0 && (!request || task_update_complete_005f8990(request));
}

// 005F8930 publishes the pending byte before adding the request pointer.
__declspec(noinline) void __cdecl submit_task_update_005f8930(std::uint8_t* request) {
    if (!background_running_005f77a0()) return;
    auto& queue = task_update_queue_00f717a4();
    if (ringbufAvail(&queue) > 0) {
        task_update_fields(request).pending = 1;
        ringbufWrite(&queue, 1, &request);
    } else {
        warn_General(4, "Too many messages posted!", task_update_overflow_source_00754d4c, 0xa0);
    }
}

// Server 00571040..00571088. Copy routine 006C4610 matches Main 006C4B00 byte for byte.
__declspec(noinline) std::int32_t __cdecl post_background_file_kind_1_00571040(const char*) {
    auto* const request = server_zero_state_00760000 + (background_file_request_address - 0x760000);
    if (!task_update_available_005f88b0(request)) return 0;
    const auto* const path_home = static_cast<const char* const volatile*>(_AddressOfReturnAddress()) + 1;
    auto* const destination = server_zero_state_00760000 + (background_file_path_address - 0x760000);
    core::copy_n_006c4b00(reinterpret_cast<char*>(destination), *path_home, 0x100);
    auto* const bytes = static_cast<volatile std::uint8_t*>(destination);
    bytes[0xff] = 0;
    bytes[0x100] = 1;
    submit_task_update_005f8930(request);
    return 1;
}

// Server 00571090..005710D6. Same request and path, with kind 0.
__declspec(noinline) std::int32_t __cdecl post_background_file_kind_0_00571090(const char*) {
    auto* const request = server_zero_state_00760000 + (background_file_request_address - 0x760000);
    if (!task_update_available_005f88b0(request)) return 0;
    const auto* const path_home = static_cast<const char* const volatile*>(_AddressOfReturnAddress()) + 1;
    auto* const destination = server_zero_state_00760000 + (background_file_path_address - 0x760000);
    core::copy_n_006c4b00(reinterpret_cast<char*>(destination), *path_home, 0x100);
    auto* const bytes = static_cast<volatile std::uint8_t*>(destination);
    bytes[0xff] = 0;
    bytes[0x100] = 0;
    submit_task_update_005f8930(request);
    return 1;
}

// 005F8A10 clears pending after the callback returns, even with no callback.
void __cdecl dispatch_task_update_005f8a10(std::uint8_t* request) {
    const auto callback = task_update_callback_00f717b8();
    auto& fields = task_update_fields(request);
    if (callback) {
        const auto second = fields.second;
        const auto first = fields.first;
        callback(first, second);
    }
    fields.pending = 0;
}

// 005F89D0 drains only the entries present at the first count.
void __cdecl drain_task_updates_005f89d0() {
    auto& queue = task_update_queue_00f717a4();
    for (auto remaining = ringbufUsed(&queue); remaining > 0; --remaining) {
        std::uint8_t* request;
        ringbufRead(&request, 1, &queue);
        dispatch_task_update_005f8a10(request);
    }
}

// Server 0056EE90. Indices 86 and 87 each use a bank of eight records.
void __cdecl initialize_game_task_updates_0056ee90() {
    struct RequestHome { std::uint32_t record, payload; };
    static constexpr RequestHome first[] = {
        {0xc69424, 0xc66900}, {0xc5e570, 0xc6e7c0}, {0xc6a4dc, 0},
        {0xc6940c, 0xc6682c}, {0xc68020, 0}, {0xc6e73c, 0},
        {0xc6eb48, 0}, {0xc667ec, 0}, {0xc693b0, 0},
        {0xc6ebb0, 0}, {0xc68060, 0}, {0xc6fe44, 0},
        {0xc6f404, 0}, {0xc6a5e8, 0}, {0xc6804c, 0},
        {0xc693dc, 0}, {0xc6a5fc, 0}, {0xc6f3d8, 0},
        {0xc682a4, 0}, {0xc693c8, 0}, {0xc69460, 0xc6eb00},
        {0xc680c0, 0}, {0xc66800, 0}, {0xc6fde0, 0xc681a0},
        {0xc6fe1c, 0}, {0xc5e544, 0}, {0xc6808c, 0xc6eb5c},
        {0xc68174, 0xc6ebd8}, {0xc5e530, 0xc682b8}, {0xc6fae8, 0xc681b8},
        {0xc6fe30, 0xc683a0}, {0xc6838c, 0xc68258}, {0xc68188, 0xc6a4d4},
        {0xc6e6f8, 0xc5e780}, {0xc693f8, 0xc6eb90}, {0xc6e960, 0},
        {0xc5e508, 0xc66848}, {0xc6e8c4, 0xc6a5b8}, {0xc682ec, 0xc68218},
        {0xc67108, 0xc6fafc}, {0xc68290, 0xc68300}, {0xc68268, 0xc694a8},
        {0xc6fb34, 0xc6a638}, {0xc68038, 0xc6943c}, {0xc5e64c, 0xc6a6e4},
        {0xc680d4, 0xc6fe58}, {0xc5e78c, 0xc6fdac}, {0xc6e790, 0xc6e9e0},
        {0xc6a590, 0xc69448}, {0xc681f0, 0xc693f4}, {0xc6a5c0, 0xc6eb8c},
        {0xc6eb78, 0}, {0xc66814, 0}, {0xc6fdcc, 0xc680bc},
        {0xc6eb9c, 0}, {0xc68230, 0}, {0xc6eb64, 0xc6fbb0},
        {0xc68378, 0xc66850}, {0xc68204, 0}, {0xc6ebc4, 0},
        {0xc66f08, 0}, {0xc68364, 0}, {0xc68328, 0xc6a6ec},
        {0xc681dc, 0}, {0xc6eb34, 0xc6e974}, {0xc6a4bc, 0xc6f418},
        {0xc6e77c, 0xc5e784}, {0xc6821c, 0xc69474}, {0xc680a4, 0xc6a4d0},
        {0xc6947c, 0xc68264}, {0xc68350, 0xc5e660}, {0xc6e728, 0xc6819c},
        {0xc6fb9c, 0xc66828}, {0xc5e51c, 0xc693f0}, {0xc66834, 0xc6f3ec},
        {0xc6eb04, 0xc680b8}, {0xc6a5a4, 0xc68185}, {0xc6e7a4, 0xc6fdf1},
        {0xc6fdb8, 0xc694a1}, {0xc667b8, 0xc6a4d8}, {0xc6944c, 0xc6684d},
        {0xc6a610, 0xc5e788}, {0xc6a4f0, 0xc67120}, {0xc69490, 0},
        {0xc5e638, 0}, {0xc68160, 0},
    };
    static constexpr RequestHome last[] = {
        {0xc6e714, 0xc5e588}, {0xc5e55c, 0xc66f20}, {0xc6a624, 0xc680a0},
        {0xc68244, 0xc6e710}, {0xc6f3f0, 0}, {0xc6a5d4, 0},
        {0xc6e9ec, 0}, {0xc680fc, 0}, {0xc680e8, 0},
        {0xc6fd84, 0xc6ea00}, {background_file_request_address, background_file_path_address}, {0xc6e754, 0xc6e980},
        {0xc6827c, 0xc68110}, {0xc667a4, 0xc6a648}, {0xc5e76c, 0xc6a6f8},
        {0xc6fdf4, 0xc5e7a0}, {0xc6eb18, 0xc6fd30}, {0xc6e768, 0xc6fb48},
        {0xc6fe08, 0}, {0xc6fd98, 0}, {0xc68074, 0},
        {0xc6fad4, 0xc68260}, {0xc681a4, 0},
    };
    NR_ASSERT_LAYOUT_32((sizeof(first) / sizeof(*first) == 86 && sizeof(last) / sizeof(*last) == 23), "");
    const auto initialize = [](std::uint32_t command, RequestHome home) {
        auto* const record = server_zero_state_00760000 + (home.record - 0x760000);
        auto* const payload = home.payload ? server_zero_state_00760000 + (home.payload - 0x760000) : nullptr;
        initialize_task_update_request_005f8900(record, command, reinterpret_cast<std::uintptr_t>(payload));
    };
    initialize_task_updates_005f8850(dispatch_game_task_update_005ba890);
    std::uint32_t command = 0;
    for (const auto& home : first) initialize(command++, home);
    for (std::uint32_t i = 0; i != 8; ++i)
        initialize(86, {0xc6e8d8 + 17 * i, 0xc670a8 + 12 * i});
    for (std::uint32_t i = 0; i != 8; ++i)
        initialize(87, {0xc6a508 + 17 * i, 0xc667cc + 4 * i});
    command = 88;
    for (const auto& home : last) initialize(command++, home);
}

// Server 0056F5E0.
void __cdecl end_game_task_updates_0056f5e0() {
    detach_task_update_callback_005f8890();
}

std::uint32_t __cdecl foreground_action_requested_005f7500() {
    return task_signals_00754a20.common.pending_action != nullptr;
}

std::int32_t __cdecl task_get_rate_005f7760() {
    return task_signals_00754a20.rate_override != 0
        ? 36 : static_cast<const volatile std::int32_t&>(task_rate_value_00754a1c);
}

namespace {

float feedback_count_00f711ac;
float feedback_rate_00f711b0;
float feedback_previous_00f711c0;

void update_task_feedback(std::int32_t measured_count) {
    const auto sample_rate = task_get_rate_005f7760();
    const float sample = core::x87_feedback_sample(feedback_count_00f711ac, sample_rate);
    const auto rate = task_get_rate_005f7760();
    float adjustment;
    core::x87_update_feedback(feedback_count_00f711ac, feedback_rate_00f711b0,
                              feedback_previous_00f711c0, task_signals_00754a20.common.rate_adjust,
                              sample, rate, measured_count, adjustment);
    set_task_rate_adjust_005f7640(adjustment);
}

void call_optional_communication(void* const volatile& slot) {
    if (slot != nullptr) {
        reinterpret_cast<TaskFunction>(slot)();
    }
}

} // namespace

// The Server context setup calls this entry after it installs its callbacks.
void __cdecl reset_task_rate_adjust_005f75f0() {
    feedback_count_00f711ac = 0.0f;
    feedback_previous_00f711c0 = 0.0f;
    const auto rate = task_get_rate_005f7760();
    feedback_rate_00f711b0 = core::x87_feedback_start(rate);
    set_task_rate_adjust_005f7640(1.0f);
}

void __cdecl service_tasks_005f7290(bool interrupts, bool communication) {
    auto& signals = task_signals_00754a20.common;
    auto& slots = signals.communication.functions;
    if (communication) {
        call_optional_communication(slots[1]);
    }
    if (interrupts) {
        const auto& interrupt = static_cast<TaskFunction const volatile&>(signals.interrupt_function);
        if (interrupt != nullptr) {
            interrupt();
        }
    }
    if (!communication) {
        return;
    }

    call_optional_communication(slots[2]);
    advance_server_signal_005f7450();
    call_optional_communication(slots[3]);
    call_optional_communication(slots[4]);
    using Measure = std::int32_t (__cdecl*)();
    const auto count = reinterpret_cast<Measure>(static_cast<void* volatile&>(slots[0]))();
    const auto context = primary_context_005c2860();
    if (context != nullptr && context_mode_005c2830(context) != 1) {
        update_task_feedback(count);
        advance_background_signal_005f7400();
        return;
    }

    set_task_rate_adjust_005f7640(1.0f);
    if (count > 0) {
        return;
    }
    if (count < 0) {
        advance_background_signal_005f7400();
    }
    advance_background_signal_005f7400();
}

void __cdecl service_foreground_request_005f7510() {
    auto& signals = task_signals_00754a20.common;
    while (signals.pending_action != nullptr && task_signals_00754a20.foreground_service_mode != 1) {
        signals.action_active = 1;
        const auto second = signals.action_second;
        const auto first = signals.action_first;
        const auto action = signals.pending_action;
        action(first, second);
        signals.action_active = 0;
        disable_background_005f8450();
        signals.pending_action = nullptr;
        advance_background_005f7a20();
        enable_background_005f8490();
    }
    const bool communication = task_signals_00754a20.rate_override != 0;
    const bool interrupts = signals.running == 0;
    service_tasks_005f7290(interrupts, communication);
}

void __cdecl foreground_sleep_005f7a80() {
    if (foreground_action_requested_005f7500()) {
        service_foreground_request_005f7510();
    } else {
        Sleep(2);
    }
}

// 005F7220. A missed interrupt still releases its signal.
void __cdecl timer_service_005f7220() {
    auto& state = task_signals_00754a20;
    auto& signals = state.common;
    if (core::acquire_task_signal_005f8f3e(&signals.second_signal)) {
        signals.interrupt_count = static_cast<LONG>(static_cast<std::uint32_t>(signals.interrupt_count) + 1);
        const auto previous = signals.execution_mode;
        signals.execution_mode = 3;
        service_tasks_005f7290(true, state.rate_override == 0);
        signals.execution_mode = previous;
    } else {
        signals.ignored_interrupt_count =
            static_cast<LONG>(static_cast<std::uint32_t>(signals.ignored_interrupt_count) + 1);
    }
    core::release_task_signal_005f8f51(&signals.second_signal);
}

DWORD WINAPI timer_thread_005f7d40(void*) {
    return core::run_task_timer(task_scheduler_00f711c4, task_signals_00754a20.common, cpu_rate_00f717c8,
        task_signals_00754a20.interrupt_watchdog, [] { return rdtsc(); },
        [](std::uint32_t code, bool report) { PapyExitProcess(code, report); });
}

void __cdecl timer_callback_005f7ad0() {
    auto& state = task_scheduler_00f711c4;
    if (state.tasks_enabled != 0) {
        state.expected_wake_low = state.next_wake_low;
        state.expected_wake_high = state.next_wake_high;
        timer_service_005f7220();
    }
}

void __cdecl set_task_timer_rate_005f7fd0(std::int32_t rate) {
    const auto cpu_rate = static_cast<std::int64_t>(cpu_rate_00f717c8);
    task_scheduler_00f711c4.timer_rate = rate;
    task_scheduler_00f711c4.cycles_to_milliseconds = core::x87_milliseconds_per_cycle(cpu_rate);
}

namespace {

// 005F8FC0 samples the cycle count at the next millisecond tick.
void sample_tick_cycles_005f8fc0(DWORD& tick, std::uint64_t& cycles) {
    const auto first = GetTickCount();
    do {
        tick = GetTickCount();
        cycles = rdtsc();
    } while (tick == first);
}

// 005F8E60.
std::uint64_t sample_cpu_rate_005f8e60() {
    const auto thread = GetCurrentThread();
    const auto priority = GetThreadPriority(thread);
    const bool raised = priority != THREAD_PRIORITY_TIME_CRITICAL &&
                        SetThreadPriority(thread, THREAD_PRIORITY_TIME_CRITICAL);
    std::uint64_t samples[11];
    for (auto& sample : samples) {
        DWORD start_tick, end_tick;
        std::uint64_t start_cycles, end_cycles;
        sample_tick_cycles_005f8fc0(start_tick, start_cycles);
        do {
            sample_tick_cycles_005f8fc0(end_tick, end_cycles);
        } while (end_tick - start_tick < 75);
        sample = ((end_cycles - start_cycles) / (end_tick - start_tick)) * 1000;
    }
    if (raised) SetThreadPriority(thread, priority);
    return core::select_cpu_sample(samples);
}

// 005F9090.
std::uint64_t query_cpu_driver_005f9090(PDevice& device) {
    BYTE buffer[0x6c];
    unsigned long bytes;
    DWORD result = 0;
    if (cpu_driver_00f717d0) {
        device.DeviceIoControl(0x80002004u, buffer, sizeof(buffer), &result, sizeof(result), &bytes);
    } else {
        const DWORD query = 1;
        std::memcpy(buffer + 0x10, &query, sizeof(query));
        device.DeviceIoControl(1, buffer, sizeof(buffer), buffer, sizeof(buffer), &bytes);
        std::memcpy(&result, buffer + 0x1c, sizeof(result));
    }
    return static_cast<std::uint64_t>(result) << 8;
}

// 005F9170.
void __cdecl end_time_period_005f9170() {
    if (timer_period_00f717d4 != 0) {
        timeEndPeriod(timer_period_00f717d4);
        timer_period_00f717d4 = 0;
    }
}

} // namespace

// 005F8FF0.
void __cdecl calibrate_cpu_005f8ff0() {
    cpu_calibrated_00f717c0 = 1;
    PDevice device;
    const auto version = server_windows_version_006e8534();
    bool opened = false;
    if (version == 1) {
        opened = device.CreateFileA("\\\\.\\vcpu2.vxd");
        cpu_driver_00f717d0 = 0;
    } else if (version == 2) {
        opened = device.CreateFileA("\\\\.\\PAPYCPU2");
        cpu_driver_00f717d0 = opened;
    }
    if (opened) {
        cpu_rate_00f717c8 = query_cpu_driver_005f9090(device);
        device.CloseHandle();
    } else {
        cpu_rate_00f717c8 = sample_cpu_rate_005f8e60();
    }
}

// 005F9110.
void __cdecl initialize_time_period_005f9110() {
    timer_period_initialized_00f717d8 = 1;
    register_exit_006c4a50(end_time_period_005f9170);
    TIMECAPS capabilities;
    timeGetDevCaps(&capabilities, sizeof(capabilities));
    timer_period_00f717d4 = 1;
    if (capabilities.wPeriodMin > 1) timer_period_00f717d4 = capabilities.wPeriodMin;
    if (capabilities.wPeriodMax < timer_period_00f717d4) timer_period_00f717d4 = capabilities.wPeriodMax;
    timeBeginPeriod(timer_period_00f717d4);
}

namespace {

void resume_scheduler_thread(HANDLE volatile& thread, std::uint32_t line, const char* message) {
    for (int attempt = 0; attempt < 10; ++attempt) {
        if (core::resume_task_thread_005f8f70(thread, task_source, line) != 0) {
            return;
        }
    }
    char error[80];
    format_006c4a91(error, message);
    OutputDebugStringA(error);
    PapyExitProcess(1, true);
}

void begin_task_timer_005f7b90(TaskFunction function, std::int32_t rate) {
    initialize_time_period_005f9110();
    calibrate_cpu_005f8ff0();
    if (std::strstr(GetCommandLineA(), "-kh0") == nullptr &&
        std::strstr(GetCommandLineA(), "-KH0") == nullptr) {
        SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
    }
    if (const HMODULE kernel = LoadLibraryA("kernel32")) {
        using SetBoost = BOOL (WINAPI*)(HANDLE, BOOL);
        const auto set_boost = reinterpret_cast<SetBoost>(GetProcAddress(kernel, "SetProcessPriorityBoost"));
        if (set_boost != nullptr) {
            set_boost(GetCurrentProcess(), TRUE);
        }
        FreeLibrary(kernel);
    }
    auto& state = task_scheduler_00f711c4;
    state.foreground_running = 0;
    state.timer_callback = function;
    if (rate < 1) {
        rate = 100;
    }
    set_task_timer_rate_005f7fd0(rate);
    state.callback_cycles = static_cast<std::uint32_t>((cpu_rate_00f717c8 / static_cast<std::uint64_t>(rate)) >> 9);
    state.timer_enabled = 1;
    state.pending_interrupts = 0;
    state.timer_running = 1;
    state.timer_thread = CreateThread(nullptr, 0, timer_thread_005f7d40, nullptr, CREATE_SUSPENDED, &state.timer_thread_id);
    SetThreadPriority(state.timer_thread, THREAD_PRIORITY_HIGHEST);
    DWORD_PTR process_mask;
    DWORD_PTR system_mask;
    if (GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask) != 0 && process_mask != 0) {
        SetThreadAffinityMask(state.timer_thread, process_mask & (DWORD_PTR{0} - process_mask));
    }
    resume_scheduler_thread(state.timer_thread, 0x205, "Couldn't start timer thread.");
}

void end_task_timer_005f8040() {
    auto& state = task_scheduler_00f711c4;
    state.timer_enabled = 0;
    while (state.timer_running != 0) {
        Sleep(5);
    }
}

void __cdecl background_callback_005f79b0() {
    if (task_callbacks_00754a10[1] != nullptr) {
        task_callbacks_00754a10[1]();
    }
    task_signals_00754a20.common.background_running = 0;
}

void __cdecl server_callback_005f7a00() {
    if (task_callbacks_00754a10[2] != nullptr) {
        task_callbacks_00754a10[2]();
    }
    task_signals_00754a20.common.server_running = 0;
}

void initialize_task_thread_005f8af0(core::TaskThread& state, TaskFunction function, const char* name) {
    for (char& character : state.name) {
        character = *name;
        if (character != '\0') {
            ++name;
        }
    }
    state.initialized = 0;
    state.running = 1;
    state.value_78 = 1;
    state.name[8] = '\0';
    state.function = function;
    state.value_5c = 0;
    InitializeCriticalSection(&state.first_lock);
    InitializeCriticalSection(&state.second_lock);
    InitializeCriticalSection(&state.third_lock);
    InitializeCriticalSection(&state.fourth_lock);
    EnterCriticalSection(&state.first_lock);
    state.first_count = 1;
    EnterCriticalSection(&state.second_lock);
    state.second_count = 1;
    state.third_count = 0;
    const HANDLE thread = CreateThread(nullptr, 0, core::task_thread_entry_005f92c0, &state,
                                       CREATE_SUSPENDED, &state.thread_id);
    state.thread = thread;
    SetThreadPriority(thread, THREAD_PRIORITY_NORMAL);
    constexpr char source[] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\task\\papythread.cpp";
    for (int attempt = 0; attempt < 10; ++attempt) {
        if (core::resume_task_thread_005f8f70(thread, source, 0x7D) != 0) {
            break;
        }
        if (attempt == 9) {
            char error[80];
            format_006c4a91(error, "Couldn't start %s thread.", state.name);
            OutputDebugStringA(error);
            PapyExitProcess(1, true);
        }
    }
    while (state.initialized == 0) {
        Sleep(5);
    }
}

void start_background_server_005f7980() {
    auto& state = task_scheduler_00f711c4;
    auto& signals = task_signals_00754a20.common;
    signals.server_running = 1;
    initialize_task_thread_005f8af0(state.server, server_callback_005f7a00, "sv");
    state.server_owner = state.server.thread_id;
    signals.background_running = 1;
    initialize_task_thread_005f8af0(state.background, background_callback_005f79b0, "bg");
    state.background_owner = state.background.thread_id;
}

DWORD WINAPI foreground_thread_005f8310(void*) {
    task_callbacks_00754a10[0]();
    task_signals_00754a20.common.foreground_begin = 0;
    while (background_running_005f77a0() || server_running_005f77b0()) {
        service_foreground_request_005f7510();
        Sleep(1);
    }
    auto& state = task_scheduler_00f711c4;
    const DWORD interrupt_thread_id = state.interrupt_thread_id;
    state.foreground_running = 0;
    state.foreground_thread_id = interrupt_thread_id;
    return 0;
}

} // namespace

void __cdecl task_begin_005f7b10() {
    auto& state = task_scheduler_00f711c4;
    state.foreground_thread_id = GetCurrentThreadId();
    state.saved_foreground = replaceInForegroundFct(in_foreground_005f8360);
    state.saved_background = replaceInBackgroundFct(in_background_005f8380);
    state.saved_server = replaceInServerFct(in_server_005f83a0);
    state.saved_action_request = replaceBgRequestFGActionFct(request_foreground_action_005f74b0);
    ++state.begin_count;
    set_task_rate_adjust_005f7640(1.0f);
    state.tasks_enabled = 0;
    begin_task_timer_005f7b90(timer_callback_005f7ad0, 0x24);
}

void __cdecl task_end_005f8000() {
    auto& state = task_scheduler_00f711c4;
    state.tasks_enabled = 0;
    end_task_timer_005f8040();
    replaceInForegroundFct(state.saved_foreground);
    replaceInBackgroundFct(state.saved_background);
    replaceInServerFct(state.saved_server);
    replaceBgRequestFGActionFct(state.saved_action_request);
}

void __cdecl task_start_005f8070(TaskFunction first, TaskFunction second, TaskFunction third,
                                std::int32_t rate, bool option) {
    auto& state = task_scheduler_00f711c4;
    auto& signals = task_signals_00754a20.common;
    state.active = 1;
    signals.counter_bc = 0;
    signals.counter_c0 = 0;
    signals.interrupt_count = 0;
    signals.count_d4 = 0;
    signals.pending_action = nullptr;
    signals.action_second = nullptr;
    signals.action_first = nullptr;
    task_callbacks_00754a10[0] = first;
    task_callbacks_00754a10[1] = second;
    task_callbacks_00754a10[2] = third;
    task_rate_value_00754a1c = rate;
    signals.rate_adjust = 1.0f;
    signals.running = 0;
    task_signals_00754a20.rate_override = option;
    signals.execution_mode = 0;
    register_task_communication_005f7590(nullptr);
    register_interrupt_005f7720(nullptr);
    core::initialize_task_signal_005f8f30(&signals.first_signal);
    core::initialize_task_signal_005f8f30(&signals.second_signal);
    core::initialize_task_signal_005f8f30(&signals.third_signal);
    signals.foreground_begin = 1;
    start_background_server_005f7980();
    if (rate != 0 || !option) {
        set_task_timer_rate_005f7fd0(rate);
    }
    state.foreground_thread = CreateThread(nullptr, 0, foreground_thread_005f8310, nullptr,
                                           CREATE_SUSPENDED, &state.foreground_thread_id);
    SetThreadPriority(state.foreground_thread, THREAD_PRIORITY_BELOW_NORMAL);
    state.interrupt_thread_id = GetCurrentThreadId();
    state.main_thread = GetCurrentThread();
    SetThreadPriority(state.main_thread, THREAD_PRIORITY_ABOVE_NORMAL);
    const HANDLE target_process = GetCurrentProcess();
    const HANDLE source_thread = state.main_thread;
    const HANDLE source_process = GetCurrentProcess();
    DuplicateHandle(source_process, source_thread, target_process, &state.main_thread, 0, FALSE, DUPLICATE_SAME_ACCESS);
    signals.running = 1;
    state.tasks_enabled = 1;
    state.foreground_running = 1;
    resume_scheduler_thread(state.foreground_thread, 0x36E, "Couldn't start fg thread.");

    std::uint32_t line = 0x384;
    for (;;) {
        core::suspend_task_thread_005f8f90(GetCurrentThread(), task_source, line);
        if (!background_running_005f77a0() && !server_running_005f77b0()) {
            break;
        }
        for (;;) {
            if (InterlockedDecrement(&state.pending_interrupts) < 0) {
                InterlockedIncrement(&state.pending_interrupts);
                break;
            }
            if (state.timer_callback != nullptr) {
                const auto start = rdtsc();
                state.timer_callback();
                const auto elapsed = rdtsc() - start;
                state.callback_cycles = static_cast<std::uint32_t>(elapsed >> 8);
            }
        }
        line = 0x3B4;
    }
    if (signals.running != 0) {
        state.tasks_enabled = 0;
        signals.running = 0;
    }
    while (state.foreground_running != 0) {
        Sleep(5);
    }
    SetThreadPriority(state.main_thread, THREAD_PRIORITY_NORMAL);
    CloseHandle(state.main_thread);
    state.background.close_005f9100();
    state.server.close_005f9100();
    state.active = 0;
}

} // namespace nr2003::server
