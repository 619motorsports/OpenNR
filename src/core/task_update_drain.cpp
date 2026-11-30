#include "task_update_drain.h"
#include "task_thread.h"

#include <intrin.h>

__declspec(dllimport) void __cdecl warn_General(std::int32_t, const char*, const char*, unsigned long);

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
void __cdecl dispatch_game_task_update_005bad80(std::uint32_t command, std::uint32_t payload);

namespace {
constexpr std::uint32_t background_file_request_address = 0xc692cc;
constexpr std::uint32_t background_file_path_address = 0xc5f5f8;

constexpr std::uint32_t main_zero_base = 0x761000;
enum : std::uint32_t {
    braking_help_request_offset = 0xc70d48 - main_zero_base,
    braking_help_payload_offset = 0xc6a431 - main_zero_base,
    traction_help_request_offset = 0xc67748 - main_zero_base,
    traction_help_payload_offset = 0xc6b468 - main_zero_base,
    stability_control_request_offset = 0xc6a3dc - main_zero_base,
    stability_control_payload_offset = 0xc677dd - main_zero_base,
    steering_assist_request_offset = 0xc6b5a0 - main_zero_base,
    steering_assist_payload_offset = 0xc5f718 - main_zero_base,
};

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

// NR2003.exe 0056F380. Commands 86 and 87 each use eight packed 17-byte requests.
__declspec(noinline) void __cdecl initialize_game_task_updates_0056f380() {
    struct RequestHome { std::uint32_t record, payload; };
    static constexpr RequestHome first[] = {
        {0xc6a3b4, 0xc67890}, {0xc5f500, 0xc6f750}, {0xc6b46c, 0},
        {0xc6a39c, 0xc677bc}, {0xc68fb0, 0}, {0xc6f6cc, 0},
        {0xc6fad8, 0}, {0xc6777c, 0}, {0xc6a340, 0},
        {0xc6fb40, 0}, {0xc68ff0, 0}, {0xc70dd4, 0},
        {0xc70394, 0}, {0xc6b578, 0}, {0xc68fdc, 0},
        {0xc6a36c, 0}, {0xc6b58c, 0}, {0xc70368, 0},
        {0xc69234, 0}, {0xc6a358, 0}, {0xc6a3f0, 0xc6fa90},
        {0xc69050, 0}, {0xc67790, 0}, {0xc70d70, 0xc69130},
        {0xc70dac, 0}, {0xc5f4d4, 0}, {0xc6901c, 0xc6faec},
        {0xc69104, 0xc6fb68}, {0xc5f4c0, 0xc69248}, {0xc70a78, 0xc69148},
        {0xc70dc0, 0xc69330}, {0xc6931c, 0xc691e8}, {0xc69118, 0xc6b464},
        {0xc6f688, 0xc5f710}, {0xc6a388, 0xc6fb20}, {0xc6f8f0, 0},
        {0xc5f498, 0xc677d8}, {0xc6f854, 0xc6b548}, {0xc6927c, 0xc691a8},
        {0xc68098, 0xc70a8c}, {0xc69220, 0xc69290}, {0xc691f8, 0xc6a438},
        {0xc70ac4, 0xc6b5c8}, {0xc68fc8, 0xc6a3cc}, {0xc5f5dc, 0xc6b674},
        {0xc69064, 0xc70de8}, {0xc5f71c, 0xc70d3c}, {0xc6f720, 0xc6f970},
        {0xc6b520, 0xc6a3d8}, {0xc69180, 0xc6a384}, {0xc6b550, 0xc6fb1c},
        {0xc6fb08, 0}, {0xc677a4, 0}, {0xc70d5c, 0xc6904c},
        {0xc6fb2c, 0}, {0xc691c0, 0}, {0xc6faf4, 0xc70b40},
        {0xc69308, 0xc677e0}, {0xc69194, 0}, {0xc6fb54, 0},
        {0xc67e98, 0}, {0xc692f4, 0}, {0xc692b8, 0xc6b67c},
        {0xc6916c, 0}, {0xc6fac4, 0xc6f904}, {0xc6b44c, 0xc703a8},
        {0xc6f70c, 0xc5f714}, {0xc691ac, 0xc6a404}, {0xc69034, 0xc6b460},
        {0xc6a40c, 0xc691f4}, {0xc692e0, 0xc5f5f0}, {0xc6f6b8, 0xc6912c},
        {0xc70b2c, 0xc677b8}, {0xc5f4ac, 0xc6a380}, {0xc677c4, 0xc7037c},
        {0xc6fa94, 0xc69048}, {0xc6b534, 0xc69115}, {0xc6f734, 0xc70d81},
        {main_zero_base + braking_help_request_offset, main_zero_base + braking_help_payload_offset},
        {main_zero_base + traction_help_request_offset, main_zero_base + traction_help_payload_offset},
        {main_zero_base + stability_control_request_offset, main_zero_base + stability_control_payload_offset},
        {main_zero_base + steering_assist_request_offset, main_zero_base + steering_assist_payload_offset},
        {0xc6b480, 0xc680b0}, {0xc6a420, 0},
        {0xc5f5c8, 0}, {0xc690f0, 0},
    };
    static constexpr RequestHome last[] = {
        {0xc6f6a4, 0xc5f518}, {0xc5f4ec, 0xc67eb0}, {0xc6b5b4, 0xc69030},
        {0xc691d4, 0xc6f6a0}, {0xc70380, 0}, {0xc6b564, 0},
        {0xc6f97c, 0}, {0xc6908c, 0}, {0xc69078, 0},
        {0xc70d14, 0xc6f990}, {background_file_request_address, background_file_path_address}, {0xc6f6e4, 0xc6f910},
        {0xc6920c, 0xc690a0}, {0xc67734, 0xc6b5d8}, {0xc5f6fc, 0xc6b688},
        {0xc70d84, 0xc5f730}, {0xc6faa8, 0xc70cc0}, {0xc6f6f8, 0xc70ad8},
        {0xc70d98, 0}, {0xc70d28, 0}, {0xc69004, 0},
        {0xc70a64, 0xc691f0}, {0xc69134, 0},
    };
    static_assert(sizeof(first) / sizeof(*first) == 86 && sizeof(last) / sizeof(*last) == 23);
    const auto initialize = [](std::uint32_t command, RequestHome home) {
        auto* const record = main_zero_state_00761000 + (home.record - main_zero_base);
        auto* const payload = home.payload ? main_zero_state_00761000 + (home.payload - main_zero_base) : nullptr;
        initialize_task_update_request_005f8df0(record, command, reinterpret_cast<std::uintptr_t>(payload));
    };
    initialize_task_updates_005f8d40(dispatch_game_task_update_005bad80);
    std::uint32_t command = 0;
    for (const auto& home : first) initialize(command++, home);
    for (std::uint32_t i = 0; i != 8; ++i)
        initialize(86, {0xc6f868 + 17 * i, 0xc68038 + 12 * i});
    for (std::uint32_t i = 0; i != 8; ++i)
        initialize(87, {0xc6b498 + 17 * i, 0xc6775c + 4 * i});
    command = 88;
    for (const auto& home : last) initialize(command++, home);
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

// Main 00571040..005710FF: commands 78–81 share the storage registered at
// 0056F884..0056F8C7. Do not read the incoming argument until availability succeeds.
__declspec(naked) std::int32_t __cdecl publish_braking_help_00571040(std::uint8_t) {
    __asm {
        push offset main_zero_state_00761000 + braking_help_request_offset
        call task_update_available_005f8da0
        add esp, 4
        test al, al
        jz unavailable
        mov al, byte ptr [esp + 4]
        push offset main_zero_state_00761000 + braking_help_request_offset
        mov byte ptr [main_zero_state_00761000 + braking_help_payload_offset], al
        call submit_task_update_005f8e20
        add esp, 4
        mov eax, 1
        ret
    unavailable:
        xor eax, eax
        ret
    }
}

__declspec(naked) std::int32_t __cdecl publish_traction_help_00571070(std::uint8_t) {
    __asm {
        push offset main_zero_state_00761000 + traction_help_request_offset
        call task_update_available_005f8da0
        add esp, 4
        test al, al
        jz unavailable
        mov al, byte ptr [esp + 4]
        push offset main_zero_state_00761000 + traction_help_request_offset
        mov byte ptr [main_zero_state_00761000 + traction_help_payload_offset], al
        call submit_task_update_005f8e20
        add esp, 4
        mov eax, 1
        ret
    unavailable:
        xor eax, eax
        ret
    }
}

__declspec(naked) std::int32_t __cdecl publish_stability_control_005710a0(std::uint8_t) {
    __asm {
        push offset main_zero_state_00761000 + stability_control_request_offset
        call task_update_available_005f8da0
        add esp, 4
        test al, al
        jz unavailable
        mov al, byte ptr [esp + 4]
        push offset main_zero_state_00761000 + stability_control_request_offset
        mov byte ptr [main_zero_state_00761000 + stability_control_payload_offset], al
        call submit_task_update_005f8e20
        add esp, 4
        mov eax, 1
        ret
    unavailable:
        xor eax, eax
        ret
    }
}

__declspec(naked) std::int32_t __cdecl publish_steering_assist_005710d0(std::int32_t) {
    __asm {
        push offset main_zero_state_00761000 + steering_assist_request_offset
        call task_update_available_005f8da0
        add esp, 4
        test al, al
        jz unavailable
        mov eax, dword ptr [esp + 4]
        push offset main_zero_state_00761000 + steering_assist_request_offset
        mov dword ptr [main_zero_state_00761000 + steering_assist_payload_offset], eax
        call submit_task_update_005f8e20
        add esp, 4
        mov eax, 1
        ret
    unavailable:
        xor eax, eax
        ret
    }
}

// NR2003.exe 00571530..00571578. Read the original path argument only after availability succeeds.
__declspec(noinline) std::int32_t __cdecl post_background_file_kind_1_00571530(const char*) {
    auto* const request = main_zero_state_00761000 + (background_file_request_address - 0x761000);
    if (!task_update_available_005f8da0(request)) return 0;
    const auto* const path_home = static_cast<const char* const volatile*>(_AddressOfReturnAddress()) + 1;
    auto* const destination = main_zero_state_00761000 + (background_file_path_address - 0x761000);
    copy_n_006c4b00(reinterpret_cast<char*>(destination), *path_home, 0x100);
    auto* const bytes = static_cast<volatile std::uint8_t*>(destination);
    bytes[0xff] = 0;
    bytes[0x100] = 1;
    submit_task_update_005f8e20(request);
    return 1;
}

// NR2003.exe 00571580..005715C6. Same request and path, with kind 0.
__declspec(noinline) std::int32_t __cdecl post_background_file_kind_0_00571580(const char*) {
    auto* const request = main_zero_state_00761000 + (background_file_request_address - 0x761000);
    if (!task_update_available_005f8da0(request)) return 0;
    const auto* const path_home = static_cast<const char* const volatile*>(_AddressOfReturnAddress()) + 1;
    auto* const destination = main_zero_state_00761000 + (background_file_path_address - 0x761000);
    copy_n_006c4b00(reinterpret_cast<char*>(destination), *path_home, 0x100);
    auto* const bytes = static_cast<volatile std::uint8_t*>(destination);
    bytes[0xff] = 0;
    bytes[0x100] = 0;
    submit_task_update_005f8e20(request);
    return 1;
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
