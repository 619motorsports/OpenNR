#include "../platform/msvc_alias.h"
#include "runtime/crt_exit_registration.h"

#include <atomic>
#include <windows.h>

namespace nr::graphics {
using ExitCallback = void (__cdecl*)();
using ExitProcessCallback = void (__cdecl*)(std::int32_t);

extern "C" {
void* __cdecl rendserv_crt_allocate_1002a7cf(std::uint32_t);
std::uint32_t __cdecl rendserv_crt_allocation_size_1002a6e1(void*);
void __cdecl rendserv_crt_free_100307e5(void*);
void* __cdecl rendserv_crt_reallocate_1002a3b2(void*, std::uint32_t);
void __cdecl rendserv_crt_print_banner_1002e449();
void __cdecl rendserv_crt_print_message_1002e482(std::int32_t);
void __cdecl rendserv_crt_flush_streams_10029932();
void __cdecl rendserv_crt_fatal_10029ee0(std::int32_t);
}

volatile std::int32_t rendserv_crt_error_mode_10042e40;
volatile std::int32_t rendserv_crt_application_type_10042e44;
volatile std::int32_t rendserv_exit_in_progress_10042e28;
volatile std::uint8_t rendserv_callable_exit_10042e24;

namespace {
ExitCallback* first_exit_10058930;
ExitCallback* next_exit_1005892c;
volatile std::int32_t process_exiting_10042e2c;

CRITICAL_SECTION critical_sections_10042e48[4];
NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 0x18), "");
std::atomic<CRITICAL_SECTION*> lock_table_1003f050[48]{
    nullptr, &critical_sections_10042e48[0], nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, &critical_sections_10042e48[2], nullptr, nullptr,
    nullptr, &critical_sections_10042e48[3], nullptr, nullptr,
    nullptr, &critical_sections_10042e48[1],
};
constexpr std::int32_t fixed_locks[] = {17, 13, 9, 1};
constexpr std::int32_t fixed_lock_teardown[] = {9, 13, 17, 1};

} // namespace

extern "C" void __cdecl rendserv_crt_init_locks_1002c542() {
    for (const auto index : fixed_locks)
        InitializeCriticalSection(lock_table_1003f050[index].load(std::memory_order_relaxed));
}

extern "C" void __cdecl rendserv_crt_delete_locks_1002c56b() {
    for (std::int32_t index = 0; index != 48; ++index) {
        if (index == 1 || index == 9 || index == 13 || index == 17)
            continue;
        if (auto* const section = lock_table_1003f050[index].load(std::memory_order_relaxed)) {
            DeleteCriticalSection(section);
            rendserv_crt_free_100307e5(section);
        }
    }
    for (const auto index : fixed_lock_teardown)
        DeleteCriticalSection(lock_table_1003f050[index].load(std::memory_order_relaxed));
}

extern "C" void __cdecl rendserv_crt_unlock_1002c638(std::int32_t index) {
    LeaveCriticalSection(lock_table_1003f050[index].load(std::memory_order_relaxed));
}

extern "C" void __cdecl rendserv_crt_lock_1002c5d7(std::int32_t index) {
    auto& slot = lock_table_1003f050[index];
    if (slot.load(std::memory_order_acquire) == nullptr) {
        auto* const candidate = static_cast<CRITICAL_SECTION*>(
            rendserv_crt_allocate_1002a7cf(sizeof(CRITICAL_SECTION)));
        if (candidate == nullptr)
            rendserv_crt_fatal_10029ee0(17);
        rendserv_crt_lock_1002c5d7(17);
        if (slot.load(std::memory_order_relaxed) == nullptr) {
            InitializeCriticalSection(candidate);
            slot.store(candidate, std::memory_order_release);
        } else {
            rendserv_crt_free_100307e5(candidate);
        }
        rendserv_crt_unlock_1002c638(17);
    }
    EnterCriticalSection(slot.load(std::memory_order_relaxed));
}

namespace {
void lock_exit_10029822() { rendserv_crt_lock_1002c5d7(13); }
void unlock_exit_1002982b() { rendserv_crt_unlock_1002c638(13); }

// 1002977D. Keep the vector base live across callbacks.
void finish_exit(std::int32_t code, bool quick, bool callable) {
    lock_exit_10029822();
    if (process_exiting_10042e2c == 1)
        TerminateProcess(GetCurrentProcess(), static_cast<UINT>(code));
    rendserv_exit_in_progress_10042e28 = 1;
    rendserv_callable_exit_10042e24 = static_cast<std::uint8_t>(callable);
    if (!quick) {
        auto* volatile& base = first_exit_10058930;
        if (const auto start = reinterpret_cast<std::uintptr_t>(base); start != 0) {
            auto position = reinterpret_cast<std::uintptr_t>(next_exit_1005892c) - sizeof(ExitCallback);
            if (position >= start) {
                do {
                    const auto fn = *reinterpret_cast<ExitCallback volatile*>(position);
                    if (fn) fn();
                    position -= sizeof(ExitCallback);
                } while (position >= reinterpret_cast<std::uintptr_t>(base));
            }
        }
        rendserv_crt_flush_streams_10029932();
    }
    if (callable) {
        unlock_exit_1002982b();
        return;
    }
    process_exiting_10042e2c = 1;
    ExitProcess(static_cast<UINT>(code));
}

void __cdecl fatal_exit_1002975d(std::int32_t code) { finish_exit(code, true, false); }
ExitProcessCallback volatile fatal_exit_target_1003ed68 = fatal_exit_1002975d;
} // namespace

extern "C" ExitCallback __cdecl rendserv_append_exit_10029169(volatile ExitCallback callback) {
    return nr::runtime::append_exit<lock_exit_10029822, unlock_exit_1002982b,
        rendserv_crt_allocation_size_1002a6e1, rendserv_crt_reallocate_1002a3b2>(
        callback, first_exit_10058930, next_exit_1005892c);
}

// 100291F9. The C initializer owns the exit vector's first allocation.
extern "C" void __cdecl rendserv_crt_init_exit_100291f9() {
    auto* volatile& base = first_exit_10058930;
    base = static_cast<ExitCallback*>(rendserv_crt_allocate_1002a7cf(128));
    if (!base) rendserv_crt_fatal_10029ee0(24);
    *base = nullptr;
    next_exit_1005892c = base;
}

extern "C" void __cdecl rendserv_crt_detach_exit_1002976e() { finish_exit(0, false, true); }

// 10029EE0. Print the optional banner before the numbered message.
extern "C" void __cdecl rendserv_crt_fatal_10029ee0(std::int32_t error) {
    const auto mode = rendserv_crt_error_mode_10042e40;
    if (mode == 1 || (mode == 0 && rendserv_crt_application_type_10042e44 == 1))
        rendserv_crt_print_banner_1002e449();
    rendserv_crt_print_message_1002e482(error);
    fatal_exit_target_1003ed68(255);
}
} // namespace nr::graphics
