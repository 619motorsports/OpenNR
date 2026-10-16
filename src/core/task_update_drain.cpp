#include "task_update_drain.h"

__declspec(dllimport) void __cdecl warn_General(std::int32_t, const char*, const char*, unsigned long);

namespace nr2003::core {
namespace {
template<class T> T volatile& field(std::uint8_t* record, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uint32_t>(record) + offset);
}
void __cdecl drain(volatile std::uint32_t* scratch) {
    struct {
        volatile std::uint32_t* volatile scratch;
        volatile std::uint32_t remaining;
    } captured;
    captured.scratch = scratch;
    captured.remaining = static_cast<std::uint32_t>(ringbufUsed(&task_update_queue_00f72734));
    while (captured.remaining != 0) {
        ringbufRead(const_cast<std::uint32_t*>(captured.scratch), 1, &task_update_queue_00f72734);
        dispatch_task_update_005f8f00(reinterpret_cast<std::uint8_t*>(*captured.scratch));
        captured.remaining = captured.remaining - 1u;
    }
}
}

// NR2003.exe 005F8D10, 36 bytes. Both limits use signed DWORD comparisons.
__declspec(noinline) void __cdecl set_task_state_wait_limit_005f8d10(std::int32_t input) {
    auto value = static_cast<volatile std::int32_t&>(input);
    if (value < 1) value = 1;
    else if (value > 8) value = 8;
    task_state_wait_limit_00755cbc = value;
}

// NR2003.exe 005F8D40, 33 bytes. The callback update precedes all queue initialization writes.
__declspec(noinline) void __cdecl initialize_task_updates_005f8d40(TaskUpdateCallback input) {
    const auto callback = static_cast<TaskUpdateCallback volatile&>(input);
    set_task_update_callback_005f8d70(callback);
    ringbufInit(&task_update_queue_00f72734, 33, 4, task_update_storage_00f726b0);
}

// NR2003.exe 005F8D70, 10 bytes.
__declspec(noinline) void __cdecl set_task_update_callback_005f8d70(TaskUpdateCallback input) {
    task_update_callback_00f72748 = static_cast<TaskUpdateCallback volatile&>(input);
}

// NR2003.exe 005F8D80, 24 bytes. The native used-count query is not a queue clear.
__declspec(noinline) void __cdecl detach_task_update_callback_005f8d80() {
    ringbufUsed(&task_update_queue_00f72734);
    task_update_callback_00f72748 = nullptr;
}

// NR2003.exe 005F8DA0, 74 bytes. Native callers consume only AL.
__declspec(noinline) bool __cdecl task_update_available_005f8da0(std::uint8_t* input) {
    if (!background_running_005f7c90()) return true;
    struct {
        std::uint8_t* volatile request;
        volatile std::int32_t space;
    } captured;
    captured.request = static_cast<std::uint8_t* volatile&>(input);
    captured.space = ringbufAvail(&task_update_queue_00f72734);
    if (captured.request == nullptr) return captured.space > 0;
    return captured.space > 0 && task_update_complete_005f8e80(captured.request) != 0;
}

// NR2003.exe 005F8DF0, 36 bytes. Capture all three incoming words before the first request store.
__declspec(noinline) void __cdecl initialize_task_update_request_005f8df0(
    std::uint8_t* input, std::uint32_t first, std::uint32_t second) {
    auto* const record = static_cast<std::uint8_t* volatile&>(input);
    const auto first_word = static_cast<volatile std::uint32_t&>(first);
    const auto second_word = static_cast<volatile std::uint32_t&>(second);
    field<std::uint32_t>(record, 4) = first_word;
    field<std::uint32_t>(record, 9) = second_word;
    field<std::uint8_t>(record, 8) = 0;
    field<std::uint32_t>(record, 0) = 0x4D414421;
    field<std::uint32_t>(record, 13) = 0x434F5753;
}

// NR2003.exe 005F8E20, 81 bytes. The queue reads the actual incoming pointer word after the BYTE store.
__declspec(noinline) void __cdecl submit_task_update_005f8e20(std::uint8_t* input) {
    if (!background_running_005f7c90()) return;
    if (ringbufAvail(&task_update_queue_00f72734) > 0) {
        auto* const record = static_cast<std::uint8_t* volatile&>(input);
        field<std::uint8_t>(record, 8) = 1;
        ringbufWrite(&task_update_queue_00f72734, 1, &input);
    } else {
        warn_General(4, task_update_overflow_00755d18, task_update_source_00755ce4, 0xA0);
    }
}

// NR2003.exe 005F8E80, 59 bytes. A warning does not skip the final live pending-BYTE read.
__declspec(noinline) std::uint32_t __cdecl task_update_complete_005f8e80(std::uint8_t* input) {
    struct {
        std::uint8_t* volatile request;
        volatile std::uint32_t first;
    } captured;
    captured.request = static_cast<std::uint8_t* volatile&>(input);
    captured.first = field<std::uint32_t>(captured.request, 0);
    if (captured.first != 0x4D414421 || field<std::uint32_t>(captured.request, 13) != 0x434F5753)
        warn_General(4, task_update_cookie_00755d68, task_update_source_00755d34, 0xB3);
    return field<std::uint8_t>(captured.request, 8) == 0 ? 1u : 0u;
}

// NR2003.exe 005F8EC0, 57 bytes. Keep the actual PUSH ECX scratch, including a zero-byte ring read.
__declspec(naked) void __cdecl drain_task_updates_005f8ec0() {
    __asm {
        push ecx
        mov eax, esp
        push eax
        call drain
        add esp, 4
        pop ecx
        _emit 0c3h
    }
}

// NR2003.exe 005F8F00, 42 bytes. Capture the callback before the request and retain the request after callback.
__declspec(noinline) void __cdecl dispatch_task_update_005f8f00(std::uint8_t* input) {
    struct {
        TaskUpdateCallback volatile callback;
        std::uint8_t* volatile request;
    } captured;
    captured.callback = task_update_callback_00f72748;
    captured.request = static_cast<std::uint8_t* volatile&>(input);
    if (captured.callback != nullptr) {
        const auto second = field<std::uint32_t>(captured.request, 9);
        const auto first = field<std::uint32_t>(captured.request, 4);
        captured.callback(first, second);
    }
    field<std::uint8_t>(captured.request, 8) = 0;
}
}
