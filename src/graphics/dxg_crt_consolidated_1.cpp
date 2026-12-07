#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include <cstdlib>
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include "dxg_crt_stream.h"
#include <cstdarg>
#include <limits>
#include <climits>
#include <malloc.h>

// === src/graphics/dxg_crt_failure.cpp ===
namespace nr::graphics {

void __cdecl fail_dxg_crt_10086cca(std::int32_t code);
void __cdecl dxg_crt_restore_filter_10092b3b();
void* __cdecl dxg_crt_allocate_10088075(std::uint32_t bytes);
void __cdecl dxg_crt_free_10087447(void*);
void* __cdecl dxg_crt_reallocate_1008878b(void*, std::uint32_t);
std::uint32_t __cdecl dxg_crt_allocation_size_10088aba(void*);
void* __cdecl dxg_crt_get_thread_data_1008c7ef();
std::int32_t __cdecl dxg_crt_flush_all_1008b639();
std::int32_t __cdecl dxg_crt_close_open_streams_1008b52e();
std::int32_t __cdecl dxg_crt_raise_10090a2c(std::int32_t signal);
LONG WINAPI dxg_crt_unhandled_exception_filter_10092ae4(EXCEPTION_POINTERS* exception);

using DxgErrorHook = void (__cdecl*)();
using DxgErrorExit = void (__cdecl*)(std::uint32_t);

volatile std::int32_t dxg_crt_error_mode_100c7d64;
volatile std::int32_t dxg_crt_application_type_100c7d68;
DxgErrorHook volatile dxg_crt_banner_hook_100c7ee8;
DxgErrorHook* volatile dxg_crt_exit_begin_100e28f0;
DxgErrorHook* volatile dxg_crt_exit_end_100e28ec;
volatile std::uint8_t dxg_crt_exit_return_100c7d48;
volatile std::int32_t dxg_crt_exit_started_100c7d4c;
volatile std::int32_t dxg_crt_exit_complete_100c7d50;

// 10085CB5. Initialize only the first slot in the 32-entry exit list.
void __cdecl dxg_crt_initialize_exit_list_10085cb5() {
    auto* callbacks = static_cast<DxgErrorHook*>(dxg_crt_allocate_10088075(0x80));
    dxg_crt_exit_begin_100e28f0 = callbacks;
    if (!callbacks) {
        fail_dxg_crt_10086cca(24);
        callbacks = dxg_crt_exit_begin_100e28f0;
    }
    *static_cast<volatile DxgErrorHook*>(callbacks) = nullptr;
    dxg_crt_exit_end_100e28ec = dxg_crt_exit_begin_100e28f0;
}

namespace {
LPTOP_LEVEL_EXCEPTION_FILTER volatile previous_filter_100c7fa8;
CRITICAL_SECTION signal_lock_100c7d78;
CRITICAL_SECTION creation_lock_100c7d90;
CRITICAL_SECTION heap_lock_100c7da8;
CRITICAL_SECTION exit_lock_100c7dc0;

NR_ASSERT_LAYOUT_32((sizeof(CRITICAL_SECTION) == 24), "");
CRITICAL_SECTION* volatile locks_100b21b0[48]{
    nullptr, &signal_lock_100c7d78, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, &heap_lock_100c7da8, nullptr, nullptr,
    nullptr, &exit_lock_100c7dc0, nullptr, nullptr,
    nullptr, &creation_lock_100c7d90,
};

// 100867E3. A returning full exit also closes the open streams.
void __cdecl close_exit_streams_100867e3() {
    dxg_crt_flush_all_1008b639();
    if (dxg_crt_exit_return_100c7d48) dxg_crt_close_open_streams_1008b52e();
}

DxgErrorHook const preterminators_100a3344[2]{nullptr, close_exit_streams_100867e3};
DxgErrorHook const terminators_100a3350[2]{nullptr, dxg_crt_restore_filter_10092b3b};

}

// 100866E5. Run each non-null entry in forward order.
void __cdecl run_dxg_crt_initializers_100866e5(const volatile DxgErrorHook* first, const volatile DxgErrorHook* end) {
    for (; first < end; ++first) {
        if (auto callback = *first) callback();
    }
}

// 1008B15C. Thread startup initializes the four static locks in this order.
void __cdecl dxg_crt_initialize_locks_1008b15c() {
    InitializeCriticalSection(locks_100b21b0[17]);
    InitializeCriticalSection(locks_100b21b0[13]);
    InitializeCriticalSection(locks_100b21b0[9]);
    InitializeCriticalSection(locks_100b21b0[1]);
}

void __cdecl dxg_crt_delete_locks_1008b185() {
    for (unsigned i = 0; i != 48; ++i) {
        auto* const lock = locks_100b21b0[i];
        if (lock && i != 1 && i != 9 && i != 13 && i != 17) {
            DeleteCriticalSection(lock);
            dxg_crt_free_10087447(locks_100b21b0[i]);
        }
    }
    DeleteCriticalSection(locks_100b21b0[9]);
    DeleteCriticalSection(locks_100b21b0[13]);
    DeleteCriticalSection(locks_100b21b0[17]);
    DeleteCriticalSection(locks_100b21b0[1]);
}

void __cdecl dxg_crt_unlock_1008b252(std::int32_t index) {
    LeaveCriticalSection(locks_100b21b0[index]);
}

// 1008B1F1. Publish a lazy lock only while holding slot 17.
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t index) {
    auto& slot = locks_100b21b0[index];
    if (!slot) {
        auto* lock = static_cast<CRITICAL_SECTION*>(dxg_crt_allocate_10088075(sizeof(CRITICAL_SECTION)));
        if (!lock) fail_dxg_crt_10086cca(17);
        dxg_crt_lock_1008b1f1(17);
        if (!slot) {
            InitializeCriticalSection(lock);
            slot = lock;
        } else {
            dxg_crt_free_10087447(lock);
        }
        dxg_crt_unlock_1008b252(17);
    }
    EnterCriticalSection(slot);
}

// 10085C25. Grow the exit list by four entries when the next slot will not fit.
DxgErrorHook __cdecl dxg_crt_onexit_10085c25(DxgErrorHook callback) {
    dxg_crt_lock_1008b1f1(13);
    const auto capacity = dxg_crt_allocation_size_10088aba(dxg_crt_exit_begin_100e28f0);
    auto* begin = dxg_crt_exit_begin_100e28f0;
    auto* next = dxg_crt_exit_end_100e28ec;
    if (capacity < (next - begin + 1) * sizeof(DxgErrorHook)) {
        const auto bytes = dxg_crt_allocation_size_10088aba(begin) + 16;
        auto* grown = static_cast<DxgErrorHook*>(dxg_crt_reallocate_1008878b(dxg_crt_exit_begin_100e28f0, bytes));
        if (!grown) {
            dxg_crt_unlock_1008b252(13);
            return nullptr;
        }
        next = grown + (dxg_crt_exit_end_100e28ec - dxg_crt_exit_begin_100e28f0);
        dxg_crt_exit_begin_100e28f0 = grown;
        dxg_crt_exit_end_100e28ec = next;
    }
    *next = callback;
    dxg_crt_exit_end_100e28ec = next + 1;
    dxg_crt_unlock_1008b252(13);
    return callback;
}

// 10085CA3. Report success as zero.
std::int32_t __cdecl dxg_crt_atexit_10085ca3(DxgErrorHook callback) {
    return dxg_crt_onexit_10085c25(callback) ? 0 : -1;
}

// 10085C1C. All abstract DirectX slots share this fatal callback.
void __cdecl pure_call_10085c1c() { fail_dxg_crt_10086cca(25); }

// 1008662E. Quick exit skips the reverse callback list and preterminators.
void __cdecl dxg_crt_doexit_1008662e(std::uint32_t status, std::int32_t quick, std::int32_t returns) {
    dxg_crt_lock_1008b1f1(13);
    if (dxg_crt_exit_complete_100c7d50 == 1) TerminateProcess(GetCurrentProcess(), status);
    dxg_crt_exit_started_100c7d4c = 1;
    dxg_crt_exit_return_100c7d48 = static_cast<std::uint8_t>(returns);
    if (!quick) {
        if (const auto begin = dxg_crt_exit_begin_100e28f0) {
            auto entry = reinterpret_cast<std::uintptr_t>(dxg_crt_exit_end_100e28ec) - sizeof(DxgErrorHook);
            if (entry >= reinterpret_cast<std::uintptr_t>(begin)) {
                do {
                    if (auto callback = *reinterpret_cast<DxgErrorHook volatile*>(entry)) callback();
                    entry -= sizeof(DxgErrorHook);
                } while (entry >= reinterpret_cast<std::uintptr_t>(dxg_crt_exit_begin_100e28f0));
            }
        }
        run_dxg_crt_initializers_100866e5(preterminators_100a3344, preterminators_100a3344 + 2);
    }
    run_dxg_crt_initializers_100866e5(terminators_100a3350, terminators_100a3350 + 2);
    if (returns) {
        dxg_crt_unlock_1008b252(13);
        return;
    }
    dxg_crt_exit_complete_100c7d50 = 1;
    ExitProcess(status);
}

// 1008661F. Run full cleanup and return to the DLL entry point.
void __cdecl dxg_crt_cexit_1008661f() {
    dxg_crt_doexit_1008662e(0, 0, 1);
}

// 1008660E. Quick exit still runs the module's terminator table.
void __cdecl dxg_crt_quick_exit_1008660e(std::uint32_t status) {
    dxg_crt_doexit_1008662e(status, 1, 0);
}

DxgErrorExit volatile dxg_crt_error_exit_100b1c40 = dxg_crt_quick_exit_1008660e;

namespace {

struct RuntimeMessage {
    std::uint32_t code;
    const char* message;
};

constexpr std::size_t message_count = 18;
struct RuntimeMessageData {
    RuntimeMessage messages[message_count];
    LPTOP_LEVEL_EXCEPTION_FILTER adjacent_filter;
    const char* adjacent_message;
};

NR_ASSERT_LAYOUT_32((sizeof(RuntimeMessage) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(RuntimeMessageData, adjacent_filter) == 0x90), "");
NR_ASSERT_LAYOUT_32((offsetof(RuntimeMessageData, adjacent_message) == 0x94), "");

volatile RuntimeMessageData messages_100b2408 = {
    {
        {2, "R6002\r\n- floating point not loaded\r\n"},
        {8, "R6008\r\n- not enough space for arguments\r\n"},
        {9, "R6009\r\n- not enough space for environment\r\n"},
        {10, "\r\nabnormal program termination\r\n"},
        {16, "R6016\r\n- not enough space for thread data\r\n"},
        {17, "R6017\r\n- unexpected multithread lock error\r\n"},
        {18, "R6018\r\n- unexpected heap error\r\n"},
        {19, "R6019\r\n- unable to open console device\r\n"},
        {24, "R6024\r\n- not enough space for _onexit/atexit table\r\n"},
        {25, "R6025\r\n- pure virtual function call\r\n"},
        {26, "R6026\r\n- not enough space for stdio initialization\r\n"},
        {27, "R6027\r\n- not enough space for lowio initialization\r\n"},
        {28, "R6028\r\n- unable to initialize heap\r\n"},
        {120, "DOMAIN error\r\n"},
        {121, "SING error\r\n"},
        {122, "TLOSS error\r\n"},
        {252, "\r\n"},
        {255, "runtime error "},
    },
    dxg_crt_unhandled_exception_filter_10092ae4,
    nullptr,
};

using MessageBoxFn = int (WINAPI*)(HWND, LPCSTR, LPCSTR, UINT);
using ActiveWindowFn = HWND (WINAPI*)();
using LastActivePopupFn = HWND (WINAPI*)(HWND);
MessageBoxFn volatile message_box_100c7f9c;
ActiveWindowFn volatile active_window_100c7fa0;
LastActivePopupFn volatile last_active_popup_100c7fa4;

bool writes_to_standard_error() {
    const auto mode = dxg_crt_error_mode_100c7d64;
    return mode == 1 || (mode == 0 && dxg_crt_application_type_100c7d68 == 1);
}

// 10092A5B. Load USER32 only when the GUI path needs it.
int __cdecl show_runtime_message_10092a5b(const char* text, const char* title, UINT flags) {
    if (!message_box_100c7f9c) {
        const auto module = LoadLibraryA("user32.dll");
        if (!module) return 0;
        const auto box = reinterpret_cast<MessageBoxFn>(GetProcAddress(module, "MessageBoxA"));
        message_box_100c7f9c = box;
        if (!box) return 0;
        active_window_100c7fa0 = reinterpret_cast<ActiveWindowFn>(GetProcAddress(module, "GetActiveWindow"));
        last_active_popup_100c7fa4 = reinterpret_cast<LastActivePopupFn>(GetProcAddress(module, "GetLastActivePopup"));
    }
    HWND owner = nullptr;
    if (const auto active = active_window_100c7fa0) {
        owner = active();
        if (owner) {
            if (const auto popup = last_active_popup_100c7fa4) owner = popup(owner);
        }
    }
    return message_box_100c7f9c(owner, text, title, flags);
}

} // namespace

// 1008CFE1. A table miss compares the adjacent exception-filter relocation.
void __cdecl dxg_crt_write_error_1008cfe1(std::uint32_t code) {
    std::size_t index = 0;
    while (index < message_count && code != messages_100b2408.messages[index].code) ++index;
    const auto candidate = index == message_count
        ? reinterpret_cast<std::uintptr_t>(messages_100b2408.adjacent_filter)
        : messages_100b2408.messages[index].code;
    if (code != candidate) return;

    const char* const volatile& message = index == message_count
        ? messages_100b2408.adjacent_message : messages_100b2408.messages[index].message;
    if (writes_to_standard_error()) {
        const auto length = static_cast<DWORD>(std::strlen(message));
        const auto buffer = message;
        const auto handle = GetStdHandle(STD_ERROR_HANDLE);
        DWORD written;
        WriteFile(handle, buffer, length, &written, nullptr);
        return;
    }
    if (code == 252) return;

    constexpr char unknown_program[] = "<program name unknown>";
    constexpr char prefix[] = "Runtime Error!\n\nProgram: ";
    constexpr char separator[] = "\n\n";
    char path[260];
    if (!GetModuleFileNameA(nullptr, path, sizeof(path))) std::memcpy(path, unknown_program, sizeof(unknown_program));
    auto length = std::strlen(path);
    char* shown = path;
    if (length > 59) {
        shown += length - 59;
        std::memcpy(shown, "...", 3);
        length = 59;
    }
    char text[160];
    char* end = text;
    std::memcpy(end, prefix, sizeof(prefix) - 1);
    end += sizeof(prefix) - 1;
    std::memcpy(end, shown, length);
    end += length;
    std::memcpy(end, separator, sizeof(separator) - 1);
    end += sizeof(separator) - 1;
    const char* const error = message;
    std::memcpy(end, error, std::strlen(error) + 1);
    show_runtime_message_10092a5b(text, "Microsoft Visual C++ Runtime Library", 0x12010);
}

// 1008CFA8. The banner rechecks the mode before writing anything.
void __cdecl dxg_crt_error_banner_1008cfa8() {
    if (!writes_to_standard_error()) return;
    dxg_crt_write_error_1008cfe1(252);
    if (const auto hook = dxg_crt_banner_hook_100c7ee8) hook();
    dxg_crt_write_error_1008cfe1(255);
}

// 10086CCA. The indirect call can return to the original caller.
void __cdecl fail_dxg_crt_10086cca(std::int32_t code) {
    if (writes_to_standard_error()) dxg_crt_error_banner_1008cfa8();
    dxg_crt_write_error_1008cfe1(static_cast<std::uint32_t>(code));
    dxg_crt_error_exit_100b1c40(255);
}

void __cdecl dxg_crt_install_filter_10092b2a() {
    previous_filter_100c7fa8 = SetUnhandledExceptionFilter(dxg_crt_unhandled_exception_filter_10092ae4);
}

void __cdecl dxg_crt_restore_filter_10092b3b() {
    SetUnhandledExceptionFilter(previous_filter_100c7fa8);
}

// 10092B98. Raise SIGABRT after writing the runtime message.
void __cdecl dxg_crt_abort_10092b98() {
    dxg_crt_write_error_1008cfe1(10);
    dxg_crt_raise_10090a2c(22);
    dxg_crt_quick_exit_1008660e(3);
}

namespace {
DxgErrorHook thread_terminate_handler(void* thread) {
    auto* bytes = static_cast<std::uint8_t*>(thread);
    return *reinterpret_cast<DxgErrorHook volatile*>(bytes + 0x60);
}
}

// 1008D98C. Ignore exceptions from the user terminate handler.
void __cdecl dxg_crt_terminate_1008d98c() {
    if (thread_terminate_handler(dxg_crt_get_thread_data_1008c7ef())) {
        thread_terminate_handler(dxg_crt_get_thread_data_1008c7ef())();
    }
    dxg_crt_abort_10092b98();
}

// 10092AE4. Dispatch MSVC throws to terminate. Other exceptions use the saved filter.
LONG WINAPI dxg_crt_unhandled_exception_filter_10092ae4(EXCEPTION_POINTERS* exception) {
    const auto* record = exception->ExceptionRecord;
    if (record->ExceptionCode == 0xe06d7363 && record->NumberParameters == 3 &&
        record->ExceptionInformation[0] == 0x19930520) {
        dxg_crt_terminate_1008d98c();
        __assume(0);
    }
    const auto saved = previous_filter_100c7fa8;
    if (!saved || IsBadCodePtr(reinterpret_cast<FARPROC>(saved))) return EXCEPTION_CONTINUE_SEARCH;
    return previous_filter_100c7fa8(exception);
}

} // namespace nr::graphics

// === src/graphics/dxg_crt_thread.cpp ===
namespace nr::graphics {

void __cdecl fail_dxg_crt_10086cca(std::int32_t);
void __cdecl dxg_crt_initialize_locks_1008b15c();
void __cdecl dxg_crt_delete_locks_1008b185();
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void __cdecl dxg_crt_quick_exit_1008660e(std::uint32_t);
void* __cdecl dxg_crt_calloc_100881af(std::uint32_t, std::uint32_t);
void __cdecl dxg_crt_free_10087447(void*);

namespace {
using Word = std::uint32_t;
using SignalHandler = void (__cdecl*)(std::int32_t);
using FloatingSignalHandler = void (__cdecl*)(std::int32_t, std::int32_t);

struct SignalAction {
    Word exception_code;
    std::int32_t signal;
    std::uintptr_t volatile handler;
};
NR_ASSERT_LAYOUT_32((sizeof(SignalAction) == 12), "");

struct ThreadState {
    DWORD volatile thread_id;
    HANDLE volatile thread_handle;
    std::byte reserved_08[0x0c];
    Word volatile random_seed;
    std::byte reserved_18[0x0c];
    void* volatile pointers_24[9];
    std::byte reserved_48[8];
    SignalAction* volatile actions;
    void* volatile exception_info;
    std::int32_t volatile floating_code;
    std::byte reserved_5c[0x18];
};
NR_ASSERT_LAYOUT_32((sizeof(ThreadState) == 0x74), "");
NR_ASSERT_LAYOUT_32((offsetof(ThreadState, actions) == 0x50), "");

SignalAction signals_100b4df0[10]{
    {0xc0000005, 11, 0},
    {0xc000001d, 4, 0}, {0xc0000096, 4, 0},
    {0xc000008d, 8, 0}, {0xc000008e, 8, 0}, {0xc000008f, 8, 0},
    {0xc0000090, 8, 0}, {0xc0000091, 8, 0}, {0xc0000092, 8, 0}, {0xc0000093, 8, 0},
};
volatile std::int32_t first_floating_action_100b4e68 = 3;
volatile std::int32_t floating_actions_100b4e6c = 7;
volatile Word signal_actions_100b4e74 = 10;

// 1008C7DC. The zero-filled record uses the shared exception table.
void __cdecl initialize_thread_state_1008c7dc(ThreadState* state) {
    state->actions = signals_100b4df0;
    state->random_seed = 1;
}

ThreadState* allocate_thread_state() {
    auto* memory = dxg_crt_calloc_100881af(1, sizeof(ThreadState));
    return memory ? ::new (memory) ThreadState : nullptr;
}

void set_thread_identity(ThreadState* state) {
    const auto id = GetCurrentThreadId();
    state->thread_handle = INVALID_HANDLE_VALUE;
    state->thread_id = id;
}

// 10090BAE. Multiple exceptions can map to one signal.
SignalAction* __cdecl find_signal_action_10090bae(std::int32_t signal, SignalAction* actions) {
    auto* end = actions + signal_actions_100b4e74;
    for (auto* action = actions; action != end; ++action) {
        if (action->signal == signal) return action;
    }
    return nullptr;
}
} // namespace

volatile DWORD dxg_crt_tls_slot_100b2400 = TLS_OUT_OF_INDEXES;
volatile std::uintptr_t dxg_crt_int_handler_100c7f78;
volatile std::uintptr_t dxg_crt_break_handler_100c7f7c;
volatile std::uintptr_t dxg_crt_abort_handler_100c7f80;
volatile std::uintptr_t dxg_crt_term_handler_100c7f84;

// 1008C76A. Initialize the CRT locks before allocating the thread slot.
std::uint32_t __cdecl dxg_crt_initialize_thread_data_1008c76a() {
    dxg_crt_initialize_locks_1008b15c();
    const auto slot = TlsAlloc();
    dxg_crt_tls_slot_100b2400 = slot;
    if (slot == TLS_OUT_OF_INDEXES) return 0;
    auto* state = allocate_thread_state();
    if (!state || !TlsSetValue(dxg_crt_tls_slot_100b2400, state)) return 0;
    initialize_thread_state_1008c7dc(state);
    set_thread_identity(state);
    return 1;
}

void __cdecl dxg_crt_shutdown_thread_data_1008c7be() {
    dxg_crt_delete_locks_1008b185();
    const auto slot = dxg_crt_tls_slot_100b2400;
    if (slot != TLS_OUT_OF_INDEXES) {
        TlsFree(slot);
        dxg_crt_tls_slot_100b2400 = TLS_OUT_OF_INDEXES;
    }
}

// 1008C7EF. Preserve the Windows last-error value across lazy TLS allocation.
void* __cdecl dxg_crt_get_thread_data_1008c7ef() {
    const auto error = GetLastError();
    auto* state = static_cast<ThreadState*>(TlsGetValue(dxg_crt_tls_slot_100b2400));
    if (!state) {
        state = allocate_thread_state();
        if (state && TlsSetValue(dxg_crt_tls_slot_100b2400, state)) {
            initialize_thread_state_1008c7dc(state);
            set_thread_identity(state);
        } else {
            fail_dxg_crt_10086cca(16);
        }
    }
    SetLastError(error);
    return state;
}

void __cdecl dxg_crt_free_thread_data_1008c856(void* thread) {
    const auto slot = dxg_crt_tls_slot_100b2400;
    if (slot == TLS_OUT_OF_INDEXES) return;
    auto* state = static_cast<ThreadState*>(thread ? thread : TlsGetValue(slot));
    if (state) {
        static constexpr unsigned cache_indices[]{0, 1, 3, 5, 7, 8};
        for (auto i : cache_indices) {
            if (auto* pointer = state->pointers_24[i]) dxg_crt_free_10087447(pointer);
        }
        if (auto* actions = state->actions; actions != signals_100b4df0) dxg_crt_free_10087447(actions);
        dxg_crt_free_10087447(state);
    }
    TlsSetValue(dxg_crt_tls_slot_100b2400, nullptr);
}

// 10090A2C. Signal handlers run after the one-shot action is cleared.
std::int32_t __cdecl dxg_crt_raise_10090a2c(std::int32_t signal) {
    ThreadState* state = nullptr;
    volatile std::uintptr_t* action;
    switch (signal) {
    case 2: action = &dxg_crt_int_handler_100c7f78; break;
    case 15: action = &dxg_crt_term_handler_100c7f84; break;
    case 21: action = &dxg_crt_break_handler_100c7f7c; break;
    case 22: action = &dxg_crt_abort_handler_100c7f80; break;
    case 4:
    case 8:
    case 11:
        state = static_cast<ThreadState*>(dxg_crt_get_thread_data_1008c7ef());
        action = &find_signal_action_10090bae(signal, state->actions)->handler;
        break;
    default: return -1;
    }
    const auto handler = *action;
    if (!state) dxg_crt_lock_1008b1f1(1);
    if (handler == 1) {
        if (!state) dxg_crt_unlock_1008b252(1);
        return 0;
    }
    if (!handler) {
        if (!state) dxg_crt_unlock_1008b252(1);
        dxg_crt_quick_exit_1008660e(3);
        __assume(0);
    }

    void* saved_info = nullptr;
    std::int32_t saved_floating_code = 0;
    if (state) {
        saved_info = state->exception_info;
        state->exception_info = nullptr;
    }
    if (signal == 8) {
        saved_floating_code = state->floating_code;
        state->floating_code = 0x8c;
        for (auto i = first_floating_action_100b4e68; i <
            first_floating_action_100b4e68 + floating_actions_100b4e6c; ++i) {
            state->actions[i].handler = 0;
        }
    } else {
        *action = 0;
    }
    if (!state) dxg_crt_unlock_1008b252(1);
    if (signal == 8) reinterpret_cast<FloatingSignalHandler>(handler)(signal, state->floating_code);
    else reinterpret_cast<SignalHandler>(handler)(signal);
    if (state) state->exception_info = saved_info;
    if (signal == 8) state->floating_code = saved_floating_code;
    return 0;
}

} // namespace nr::graphics

// === src/graphics/dxg_crt_stdio.cpp ===
namespace nr::graphics {

void __cdecl fail_dxg_crt_10086cca(std::int32_t);
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_calloc_100881af(std::uint32_t, std::uint32_t);
void __cdecl dxg_crt_free_10087447(void*);

// These providers own the DirectX CRT descriptor table, not the main EXE's table.
struct DxgCrtDescriptor;
extern DxgCrtDescriptor* volatile dxg_crt_descriptor_blocks_100e17c0[64];
std::int32_t __cdecl dxg_crt_write_descriptor_10091a4a(std::int32_t, const void*, std::uint32_t);
std::int32_t __cdecl dxg_crt_commit_descriptor_10091ee7(std::int32_t);
std::int32_t __cdecl dxg_crt_close_descriptor_100937f5(std::int32_t);

namespace {

struct LockedStream {
    DxgCrtStream stream;
    CRITICAL_SECTION lock;
};

NR_ASSERT_LAYOUT_32((sizeof(DxgCrtStream) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(DxgCrtStream, flags) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(DxgCrtStream, descriptor) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(DxgCrtStream, temporary_name) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(LockedStream, lock) == 0x20), "");

constexpr std::int32_t static_stream_count = 20;
constexpr std::int32_t first_static_stream_lock = 28;
constexpr std::int32_t stream_table_lock = 2;
constexpr std::uint32_t active_stream_flags = 0x83;
constexpr std::uint32_t write_flag = 0x02;
constexpr std::uint32_t owned_buffer_flag = 0x08;
constexpr std::uint32_t error_flag = 0x20;
constexpr std::uint32_t string_stream_flag = 0x40;
constexpr std::uint32_t read_write_flag = 0x80;
constexpr std::uint32_t buffered_flags = 0x108;
constexpr std::uint32_t commit_flag = 0x4000;

CRITICAL_SECTION* stream_lock(DxgCrtStream* stream) {
    return &reinterpret_cast<LockedStream*>(stream)->lock;
}

std::uint8_t low_flags(const DxgCrtStream* stream) {
    return *reinterpret_cast<const volatile std::uint8_t*>(&stream->flags);
}

// 10089DD0. Align first, then check four bytes at a time.
std::int32_t string_stream_length_10089dd0(const std::uint8_t* input) {
    const auto* cursor = input;
    while ((reinterpret_cast<std::uintptr_t>(cursor) & 3) != 0) {
        if (!*cursor) return static_cast<std::int32_t>(cursor - input);
        ++cursor;
    }
    for (;; cursor += 4) {
        std::uint32_t word;
        std::memcpy(&word, cursor, sizeof(word));
        if ((((word + 0x7efefeffu) ^ ~word) & 0x81010100u) == 0) continue;
        for (unsigned index = 0; index < 4; ++index) {
            if (!cursor[index]) return static_cast<std::int32_t>(cursor + index - input);
        }
    }
}

} // namespace

// 100860FE. The scan stream reads directly from the caller's string.
int __cdecl dxg_crt_sscanf_100860fe(const char* input, const char* format, ...) {
    auto* buffer = reinterpret_cast<std::uint8_t*>(const_cast<char*>(input));
    DxgCrtStream stream;
    stream.current = stream.buffer = buffer;
    stream.flags = 0x49;
    stream.remaining = string_stream_length_10089dd0(buffer);
    std::va_list arguments;
    va_start(arguments, format);
    const auto count = dxg_crt_scan_stream_10089311(&stream, format, arguments);
    va_end(arguments);
    return count;
}

// 10087361. The string stream keeps the native byte limit and termination rule.
int __cdecl dxg_crt_vsnprintf_10087361(char* output, std::int32_t limit, const char* format, std::va_list arguments) {
    auto* buffer = reinterpret_cast<std::uint8_t*>(output);
    DxgCrtStream stream;
    stream.current = stream.buffer = buffer;
    stream.flags = 0x42;
    stream.remaining = limit;
    const auto count = dxg_crt_format_stream_10089fd8(&stream, format, arguments);
    const auto count_before_end = stream.remaining;
    const auto remaining = count_before_end == (std::numeric_limits<std::int32_t>::min)()
        ? (std::numeric_limits<std::int32_t>::max)() : count_before_end - 1;
    stream.remaining = remaining;
    if (remaining >= 0) *stream.current = 0;
    else dxg_crt_flush_character_10089ec0(0, &stream);
    return count;
}

int __cdecl dxg_crt_snprintf_10086da3(char* output, std::int32_t limit, const char* format, ...) {
    std::va_list arguments;
    va_start(arguments, format);
    const auto count = dxg_crt_vsnprintf_10087361(output, limit, format, arguments);
    va_end(arguments);
    return count;
}

int __cdecl dxg_crt_sprintf_1008620b(char* output, const char* format, ...) {
    std::va_list arguments;
    va_start(arguments, format);
    const auto count = dxg_crt_vsnprintf_10087361(output, (std::numeric_limits<std::int32_t>::max)(), format, arguments);
    va_end(arguments);
    return count;
}

std::uint8_t dxg_crt_stdin_buffer_100e18e0[0x1000];
DxgCrtStream dxg_crt_static_streams_100b1960[static_stream_count]{
    {dxg_crt_stdin_buffer_100e18e0, 0, dxg_crt_stdin_buffer_100e18e0, 0x101, 0, 0, 0x1000, nullptr},
    {nullptr, 0, nullptr, 2, 1, 0, 0, nullptr},
    {nullptr, 0, nullptr, 2, 2, 0, 0, nullptr},
};
DxgCrtStream* volatile* volatile dxg_crt_stream_table_100e18d4;
volatile std::int32_t dxg_crt_stream_count_100e28e0;

// 1008673B. The C initializer publishes the allocation before checking it.
void __cdecl dxg_crt_initialize_streams_1008673b() {
    auto count = dxg_crt_stream_count_100e28e0;
    if (count == 0) {
        count = 512;
        dxg_crt_stream_count_100e28e0 = count;
    } else if (count < static_stream_count) {
        count = static_stream_count;
        dxg_crt_stream_count_100e28e0 = count;
    }
    auto* table = static_cast<DxgCrtStream**>(
        dxg_crt_calloc_100881af(static_cast<std::uint32_t>(count), sizeof(DxgCrtStream*)));
    dxg_crt_stream_table_100e18d4 = table;
    if (!table) {
        dxg_crt_stream_count_100e28e0 = static_stream_count;
        table = static_cast<DxgCrtStream**>(dxg_crt_calloc_100881af(static_stream_count, sizeof(DxgCrtStream*)));
        dxg_crt_stream_table_100e18d4 = table;
        if (!table) fail_dxg_crt_10086cca(26);
    }
    for (std::int32_t index = 0; index < static_stream_count; ++index) {
        dxg_crt_stream_table_100e18d4[index] = &dxg_crt_static_streams_100b1960[index];
    }
    for (std::int32_t index = 0; index < 3; ++index) {
        const auto* entry = reinterpret_cast<const std::byte*>(dxg_crt_descriptor_blocks_100e17c0[0]) + index * 0x24;
        const auto handle = *reinterpret_cast<HANDLE const volatile*>(entry);
        if (!handle || handle == INVALID_HANDLE_VALUE) dxg_crt_static_streams_100b1960[index].descriptor = -1;
    }
}

namespace {

// 10086826 and 10086878: the table index selects the lock.
void lock_stream_index(std::int32_t index, DxgCrtStream* stream) {
    if (index < static_stream_count) dxg_crt_lock_1008b1f1(index + first_static_stream_lock);
    else EnterCriticalSection(stream_lock(stream));
}

void unlock_stream_index(std::int32_t index, DxgCrtStream* stream) {
    if (index < static_stream_count) dxg_crt_unlock_1008b252(index + first_static_stream_lock);
    else LeaveCriticalSection(stream_lock(stream));
}

} // namespace

// 100867F7 and 10086849: the single-stream paths use pointer membership instead.
void __cdecl dxg_crt_lock_stream_100867f7(DxgCrtStream* stream) {
    const auto offset = reinterpret_cast<std::uintptr_t>(stream) -
        reinterpret_cast<std::uintptr_t>(dxg_crt_static_streams_100b1960);
    if (offset <= sizeof(dxg_crt_static_streams_100b1960) - sizeof(*stream)) {
        dxg_crt_lock_1008b1f1(first_static_stream_lock + static_cast<std::int32_t>(offset / sizeof(*stream)));
    } else {
        EnterCriticalSection(stream_lock(stream));
    }
}

void __cdecl dxg_crt_unlock_stream_10086849(DxgCrtStream* stream) {
    const auto offset = reinterpret_cast<std::uintptr_t>(stream) -
        reinterpret_cast<std::uintptr_t>(dxg_crt_static_streams_100b1960);
    if (offset <= sizeof(dxg_crt_static_streams_100b1960) - sizeof(*stream)) {
        dxg_crt_unlock_1008b252(first_static_stream_lock + static_cast<std::int32_t>(offset / sizeof(*stream)));
    } else {
        LeaveCriticalSection(stream_lock(stream));
    }
}

// 1008B5DD. Even a failed write resets the count and current pointer.
std::int32_t __cdecl dxg_crt_flush_buffer_1008b5dd(DxgCrtStream* stream) {
    std::int32_t result = 0;
    const auto flags = stream->flags;
    if ((flags & 3) == write_flag && (flags & buffered_flags) != 0) {
        const auto* const buffer = stream->buffer;
        const auto count = reinterpret_cast<std::uintptr_t>(stream->current) -
            reinterpret_cast<std::uintptr_t>(buffer);
        if (static_cast<std::int32_t>(count) > 0) {
            if (dxg_crt_write_descriptor_10091a4a(stream->descriptor, buffer, count) != static_cast<std::int32_t>(count)) {
                stream->flags |= error_flag;
                result = -1;
            } else if (const auto updated_flags = stream->flags; updated_flags & read_write_flag) {
                stream->flags = updated_flags & ~write_flag;
            }
        }
    }
    auto* const buffer = stream->buffer;
    stream->remaining = 0;
    stream->current = buffer;
    return result;
}

// 1008B5AF. Commit only after a successful buffer flush.
std::int32_t __cdecl dxg_crt_flush_stream_1008b5af(DxgCrtStream* stream) {
    if (dxg_crt_flush_buffer_1008b5dd(stream) != 0) return -1;
    if ((reinterpret_cast<const volatile std::uint8_t*>(&stream->flags)[1] & (commit_flag >> 8)) != 0 &&
        dxg_crt_commit_descriptor_10091ee7(stream->descriptor) != 0) return -1;
    return 0;
}

// 1008B642. Re-read the table after acquiring and before releasing each stream lock.
std::int32_t __cdecl dxg_crt_flush_streams_1008b642(std::int32_t mode) {
    std::int32_t flushed = 0;
    std::int32_t result = 0;
    dxg_crt_lock_1008b1f1(stream_table_lock);
    for (std::int32_t index = 0; index < dxg_crt_stream_count_100e28e0; ++index) {
        auto* stream = dxg_crt_stream_table_100e18d4[index];
        if (!stream || (low_flags(stream) & active_stream_flags) == 0) continue;
        lock_stream_index(index, stream);
        stream = dxg_crt_stream_table_100e18d4[index];
        const auto flags = stream->flags;
        if ((flags & active_stream_flags) != 0) {
            if (mode == 1) {
                if (dxg_crt_flush_stream_1008b5af(stream) != -1) ++flushed;
            } else if (mode == 0 && (flags & write_flag) != 0) {
                if (dxg_crt_flush_stream_1008b5af(stream) == -1) result = -1;
            }
        }
        unlock_stream_index(index, dxg_crt_stream_table_100e18d4[index]);
    }
    dxg_crt_unlock_1008b252(stream_table_lock);
    return mode == 1 ? flushed : result;
}

// 1008B639. Mode 1 counts all successful flushes, including input streams.
std::int32_t __cdecl dxg_crt_flush_all_1008b639() {
    return dxg_crt_flush_streams_1008b642(1);
}

// 100938D5. Do not release caller-supplied buffers.
void __cdecl dxg_crt_free_stream_buffer_100938d5(DxgCrtStream* stream) {
    const auto flags = stream->flags;
    if ((flags & active_stream_flags) != 0 && (flags & owned_buffer_flag) != 0) {
        dxg_crt_free_10087447(stream->buffer);
        *reinterpret_cast<volatile std::uint16_t*>(&stream->flags) &= 0xfbf7;
        stream->current = nullptr;
        stream->buffer = nullptr;
        stream->remaining = 0;
    }
}

// 10091E9B. Descriptor failure leaves the temporary name allocated.
std::int32_t __cdecl dxg_crt_close_stream_locked_10091e9b(DxgCrtStream* stream) {
    std::int32_t result = -1;
    if ((low_flags(stream) & active_stream_flags) != 0) {
        result = dxg_crt_flush_buffer_1008b5dd(stream);
        dxg_crt_free_stream_buffer_100938d5(stream);
        if (dxg_crt_close_descriptor_100937f5(stream->descriptor) < 0) {
            result = -1;
        } else if (auto* name = stream->temporary_name) {
            dxg_crt_free_10087447(name);
            stream->temporary_name = nullptr;
        }
    }
    stream->flags = 0;
    return result;
}

// 10091E6A. String streams clear their flags without touching a descriptor.
std::int32_t __cdecl dxg_crt_close_stream_10091e6a(DxgCrtStream* stream) {
    if ((low_flags(stream) & string_stream_flag) != 0) {
        stream->flags = 0;
        return -1;
    }
    dxg_crt_lock_stream_100867f7(stream);
    const auto result = dxg_crt_close_stream_locked_10091e9b(stream);
    dxg_crt_unlock_stream_10086849(stream);
    return result;
}

// 1008B52E. Keep standard streams and discard each allocated record, even if inactive.
std::int32_t __cdecl dxg_crt_close_open_streams_1008b52e() {
    std::int32_t closed = 0;
    dxg_crt_lock_1008b1f1(stream_table_lock);
    for (std::int32_t index = 3; index < dxg_crt_stream_count_100e28e0; ++index) {
        auto* const stream = dxg_crt_stream_table_100e18d4[index];
        if (!stream) continue;
        if ((low_flags(stream) & active_stream_flags) != 0 && dxg_crt_close_stream_10091e6a(stream) != -1) ++closed;
        if (index >= static_stream_count) {
            DeleteCriticalSection(stream_lock(dxg_crt_stream_table_100e18d4[index]));
            dxg_crt_free_10087447(dxg_crt_stream_table_100e18d4[index]);
            dxg_crt_stream_table_100e18d4[index] = nullptr;
        }
    }
    dxg_crt_unlock_1008b252(stream_table_lock);
    return closed;
}

} // namespace nr::graphics

// === src/graphics/dxg_crt_format.cpp ===
namespace nr::graphics {

extern DxgCrtStream dxg_crt_static_streams_100b1960[20];
std::int32_t __cdecl dxg_crt_write_descriptor_10091a4a(std::int32_t, const void*, std::uint32_t);
std::int32_t __cdecl dxg_crt_seek_descriptor_10091972(std::int32_t, std::int32_t, int);
std::int32_t __cdecl dxg_crt_descriptor_is_device_10091c7e(std::int32_t);
bool dxg_crt_descriptor_is_append(std::int32_t);

extern const volatile std::uint16_t* volatile dxg_crt_character_classes_100b1e70;
extern volatile LONG dxg_crt_locale_gate_100e18c4, dxg_crt_locale_users_100e18c8;
extern volatile LCID dxg_crt_ctype_locale_100c7f14;
extern volatile UINT dxg_crt_locale_page_100c7f24;
extern volatile std::int32_t dxg_crt_character_width_100b207c;
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_get_thread_data_1008c7ef();

using FloatHook = void (__cdecl*)(); // The startup owner installs all six raw cells.
extern FloatHook volatile dxg_crt_float_format_100b1db4;
extern FloatHook volatile dxg_crt_float_crop_100b1db8;
extern FloatHook volatile dxg_crt_float_decimal_100b1dc0;

namespace {

NR_ASSERT_LAYOUT_32((sizeof(int) == 4 && sizeof(void*) == 4 && sizeof(wchar_t) == 2), "");

constexpr int subtract32(int left, int right) {
    return static_cast<int>(static_cast<unsigned>(left) - static_cast<unsigned>(right));
}

constexpr std::uint32_t stream_read = 0x01, stream_write = 0x02, stream_unbuffered = 0x04;
constexpr std::uint32_t stream_eof = 0x10, stream_error = 0x20, stream_string = 0x40, stream_update = 0x80;
constexpr std::uint32_t stream_buffered = 0x108;

} // namespace

// 10089EC0. Stage the new first byte even if the previous buffer failed to write.
int __cdecl dxg_crt_flush_character_10089ec0(unsigned char value, DxgCrtStream* stream) {
    auto flags = stream->flags;
    if (!(flags & (stream_write | stream_update)) || (flags & stream_string)) {
        stream->flags = flags | stream_error;
        return -1;
    }
    const auto descriptor = stream->descriptor;
    if (flags & stream_read) {
        stream->remaining = 0;
        if (!(flags & stream_eof)) {
            stream->flags = flags | stream_error;
            return -1;
        }
        stream->current = stream->buffer;
        stream->flags = flags & ~stream_read;
    }

    flags = (stream->flags & ~stream_eof) | stream_write;
    stream->remaining = 0;
    stream->flags = flags;
    if (!(flags & (stream_buffered | stream_unbuffered))) {
        const bool standard_output = stream == &dxg_crt_static_streams_100b1960[1] ||
                                     stream == &dxg_crt_static_streams_100b1960[2];
        if (!standard_output || !dxg_crt_descriptor_is_device_10091c7e(descriptor))
            dxg_crt_allocate_stream_buffer_10091c3a(stream);
    }

    int expected;
    int written = 0;
    if (stream->flags & stream_buffered) {
        auto* buffer = stream->buffer;
        expected = static_cast<int>(reinterpret_cast<std::uintptr_t>(stream->current) -
                                    reinterpret_cast<std::uintptr_t>(buffer));
        stream->current = buffer + 1;
        stream->remaining = subtract32(stream->buffer_size, 1);
        if (expected > 0) written = dxg_crt_write_descriptor_10091a4a(descriptor, buffer, expected);
        else if (dxg_crt_descriptor_is_append(descriptor)) dxg_crt_seek_descriptor_10091972(descriptor, 0, FILE_END);
        *stream->buffer = value;
    } else {
        expected = 1;
        written = dxg_crt_write_descriptor_10091a4a(descriptor, &value, 1);
    }
    if (written == expected) return value;
    stream->flags = stream->flags | stream_error;
    return -1;
}

namespace {

// 10091D00. This writes DXG's EILSEQ, not the host CRT's errno.
int convert_wide_character(char* destination, wchar_t character) {
    if (!destination) return 0;
    if (dxg_crt_ctype_locale_100c7f14 == 0) {
        if (character <= 0xff) {
            *destination = static_cast<char>(character);
            return 1;
        }
    } else {
        BOOL used_default = FALSE;
        const int length = WideCharToMultiByte(dxg_crt_locale_page_100c7f24, WC_COMPOSITECHECK | WC_SEPCHARS,
            &character, 1, destination, dxg_crt_character_width_100b207c, nullptr, &used_default);
        if (length && !used_default) return length;
    }
    auto* thread = static_cast<std::uint8_t*>(dxg_crt_get_thread_data_1008c7ef());
    *reinterpret_cast<int*>(thread + 8) = 42;
    return -1;
}

// 10091CA7. Match the read side of the locale gate for each code unit.
int write_wide_character(char* destination, wchar_t character) {
    InterlockedIncrement(&dxg_crt_locale_users_100e18c8);
    const bool locked = dxg_crt_locale_gate_100e18c4 != 0;
    if (locked) {
        InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
        dxg_crt_lock_1008b1f1(0x13);
    }
    const auto result = convert_wide_character(destination, character);
    if (locked) dxg_crt_unlock_1008b252(0x13);
    else InterlockedDecrement(&dxg_crt_locale_users_100e18c8);
    return result;
}

class Output {
public:
    explicit Output(DxgCrtStream* stream) : stream_(stream) {}
    int count() const { return count_; }

    // 1008A719. Each successful byte advances the count, including a NUL byte.
    void byte(unsigned char value) {
        const auto remaining = subtract32(stream_->remaining, 1);
        stream_->remaining = remaining;
        if (remaining >= 0) {
            *stream_->current = value;
            stream_->current = stream_->current + 1;
        } else if (dxg_crt_flush_character_10089ec0(value, stream_) == -1) {
            count_ = -1;
            return;
        }
        count_ = subtract32(count_, -1);
    }

    // 1008A74E and 1008A77F. A new segment attempts its first byte even after a failed segment.
    void repeat(unsigned char value, int length) {
        for (; length > 0; --length) {
            byte(value);
            if (count_ == -1) break;
        }
    }

    void span(const char* text, int length) {
        for (; length > 0; --length) {
            byte(static_cast<unsigned char>(*text++));
            if (count_ == -1) break;
        }
    }

private:
    DxgCrtStream* stream_;
    int count_ = 0;
};

// 1008A7B7, 1008A7C4, 1008A7D4. Win32 uses one four-byte slot for
// promoted characters, integers and pointers, and two slots for I64 and doubles.
template<class T>
T load_unaligned(const void* address) {
    T result;
    std::memcpy(&result, address, sizeof result);
    return result;
}

template<class T>
T take_argument(std::va_list& arguments) {
    NR_ASSERT_LAYOUT_32((sizeof(T) == 4 || sizeof(T) == 8), "");
    const auto value = load_unaligned<T>(arguments);
    arguments += sizeof(T);
    return value;
}

enum State : unsigned char { literal, percent, flag, width, dot, precision, size, conversion };

// 1009FEB0 packs this state table and the character classes in one array.
constexpr State transitions[][8]{
    {literal, literal, literal, literal, literal, literal, literal, literal},
    {percent, literal, literal, literal, literal, literal, literal, percent},
    {literal, dot, dot, dot, literal, literal, literal, literal},
    {literal, width, width, literal, precision, literal, literal, literal},
    {literal, flag, flag, width, precision, precision, literal, literal},
    {literal, width, width, width, precision, precision, literal, literal},
    {literal, flag, flag, literal, literal, literal, literal, literal},
    {literal, size, size, size, size, size, size, literal},
    {literal, conversion, conversion, conversion, conversion, conversion, conversion, literal},
};

constexpr unsigned character_class(unsigned char c) {
    if (c >= '1' && c <= '9') return 5;
    switch (c) {
    case '%': return 1;
    case '.': return 2;
    case '*': return 3;
    case '0': return 4;
    case ' ': case '#': case '+': case '-': return 6;
    case 'F': case 'I': case 'L': case 'N': case 'h': case 'l': case 'w': return 7;
    case 'B': case 'C': case 'E': case 'G': case 'S': case 'X': case 'Z':
    case 'c': case 'd': case 'e': case 'f': case 'g': case 'i': case 'n':
    case 'o': case 'p': case 's': case 'u': case 'x': return 8;
    default: return 0;
    }
}

constexpr unsigned plus = 1, space = 2, left = 4, zero_pad = 8, long_size = 0x10;
constexpr unsigned short_size = 0x20, signed_output = 0x40, alternate = 0x80;
constexpr unsigned negative = 0x100, wide_size = 0x800, integer64 = 0x8000;

struct Options {
    unsigned flags = 0;
    int width = 0;
    int precision = -1;
};

struct Text {
    const char* bytes = nullptr;
    int length = 0;
    int leading_zeroes = 0;
};

constexpr char null_narrow_1009ff1c[] = "(null)";
constexpr wchar_t null_wide_1009ff0c[] = L"(null)";
const char* volatile null_narrow_100b2088 = null_narrow_1009ff1c;
const wchar_t* volatile null_wide_100b208c = null_wide_1009ff0c;

constexpr std::size_t scratch_size = 512;

int append_digit(int value, unsigned digit) {
    return static_cast<int>(static_cast<unsigned>(value) * 10u + digit);
}

template<class T>
int string_length(const T* data, int limit) {
    auto remaining = limit == -1 ? static_cast<unsigned>(INT_MAX) : static_cast<unsigned>(limit);
    const auto* end = data;
    while (remaining && *end) {
        --remaining;
        ++end;
    }
    return static_cast<int>(end - data);
}

std::uint64_t integer_argument(std::va_list& arguments, unsigned flags) {
    if (flags & integer64) return take_argument<std::uint64_t>(arguments);
    const auto word = take_argument<std::uint32_t>(arguments);
    if (flags & short_size) {
        if (flags & signed_output) return static_cast<std::int16_t>(word);
        return static_cast<std::uint16_t>(word);
    }
    if (flags & signed_output) return static_cast<std::int32_t>(word);
    return word;
}

Text format_integer(char* end, unsigned char type, Options& options, std::va_list& arguments,
                    char (&prefix)[2], int& prefix_length) {
    auto& flags = options.flags;
    if (type == 'd' || type == 'i') flags |= signed_output;
    if (type == 'p') options.precision = 8;
    const unsigned radix = (type == 'x' || type == 'X' || type == 'p') ? 16 : type == 'o' ? 8 : 10;
    if (options.precision >= 0) flags &= ~zero_pad;
    const int minimum = options.precision < 0 ? 1 : options.precision;

    auto value = integer_argument(arguments, flags);
    if ((flags & signed_output) && (value >> 63)) {
        flags |= negative;
        value = 0u - value;
    }
    if (radix == 16 && (flags & alternate) && value) {
        prefix[0] = '0';
        prefix[1] = type == 'x' ? 'x' : 'X';
        prefix_length = 2;
    }

    // 10091D70 and 10086AB0 supply unsigned remainder and quotient.
    const char* digits = type == 'x' ? "0123456789abcdef" : "0123456789ABCDEF";
    auto* begin = end;
    while (value) {
        const auto quotient = value / radix;
        *--begin = digits[static_cast<unsigned>(value - quotient * radix)];
        value = quotient;
    }
    const auto length = static_cast<int>(end - begin);
    auto leading_zeroes = minimum > length ? minimum - length : 0;
    if (radix == 8 && (flags & alternate) && !leading_zeroes) ++leading_zeroes;
    return {begin, length, leading_zeroes};
}

Text format_float(char* buffer, unsigned char type, Options& options, std::va_list& arguments) {
    const int capitals = type == 'E' || type == 'G';
    if (capitals) type += 'a' - 'A';
    auto& precision = options.precision;
    if (precision < 0) precision = 6;
    else if (!precision && type == 'g') precision = 1;

    // Copy both words without loading through x87 before the native hook.
    double value;
    std::memcpy(&value, arguments, sizeof value);
    arguments += sizeof value;
    using FormatFloat = char* (__cdecl*)(const double*, char*, int, int, int);
    using CropZeros = char* (__cdecl*)(char*);
    using ForceDecimal = void (__cdecl*)(char*);
    reinterpret_cast<FormatFloat>(dxg_crt_float_format_100b1db4)(&value, buffer, type, precision, capitals);
    if (options.flags & alternate) {
        if (!precision) reinterpret_cast<ForceDecimal>(dxg_crt_float_decimal_100b1dc0)(buffer);
    } else if (type == 'g') {
        reinterpret_cast<CropZeros>(dxg_crt_float_crop_100b1db8)(buffer);
    }
    options.flags |= signed_output;
    if (*buffer == '-') {
        options.flags |= negative;
        ++buffer;
    }
    return {buffer, static_cast<int>(std::strlen(buffer))};
}

void write_field(Output& output, const Options& options, const Text& text, bool wide,
                 char (&prefix)[2], int prefix_length) {
    const auto flags = options.flags;
    if ((flags & signed_output) && (flags & (negative | plus | space))) {
        prefix[0] = flags & negative ? '-' : flags & plus ? '+' : ' ';
        prefix_length = 1;
    }
    const auto padding = subtract32(subtract32(options.width, prefix_length), text.leading_zeroes);
    const auto remaining = subtract32(padding, text.length);
    if (!(flags & (left | zero_pad))) output.repeat(' ', remaining);
    output.span(prefix, prefix_length);
    if ((flags & (left | zero_pad)) == zero_pad) output.repeat('0', remaining);
    if (wide && text.length > 0) {
        auto* units = reinterpret_cast<const wchar_t*>(text.bytes);
        for (int i = 0; i < text.length; ++i) {
            char bytes[4];
            const auto length = write_wide_character(bytes, units[i]);
            if (length <= 0) break;
            output.span(bytes, length);
        }
    } else if (text.leading_zeroes) {
        // The precision zeros and digits form one native text segment.
        output.repeat('0', text.leading_zeroes);
        if (output.count() != -1) output.span(text.bytes, text.length);
    } else {
        output.span(text.bytes, text.length);
    }
    if (flags & left) output.repeat(' ', remaining);
}

} // namespace

// 10089FD8. Decode the format, consume the native argument slots, and write each field.
int __cdecl dxg_crt_format_stream_10089fd8(DxgCrtStream* stream, const char* format, std::va_list arguments) {
    Output output(stream);
    State state = literal;
    Options options;
    Text text;
    char scratch[scratch_size];
    for (auto c = static_cast<unsigned char>(*format++); c && output.count() >= 0;
         c = static_cast<unsigned char>(*format++)) {
        state = transitions[character_class(c)][state];
        if (state == size && c == 'I') {
            if (format[0] == '6' && format[1] == '4') {
                options.flags |= integer64;
                format += 2;
                continue;
            }
            state = literal;
        }
        switch (state) {
        case literal:
            if (dxg_crt_character_classes_100b1e70[c] & 0x8000) {
                output.byte(c);
                c = static_cast<unsigned char>(*format++);
            }
            output.byte(c);
            break;
        case percent:
            options = {};
            break;
        case flag:
            switch (c) {
            case '+': options.flags |= plus; break;
            case ' ': options.flags |= space; break;
            case '-': options.flags |= left; break;
            case '0': options.flags |= zero_pad; break;
            case '#': options.flags |= alternate; break;
            }
            break;
        case width:
            if (c == '*') {
                options.width = take_argument<int>(arguments);
                if (options.width < 0) {
                    options.flags |= left;
                    options.width = subtract32(0, options.width);
                }
            } else {
                options.width = append_digit(options.width, c - '0');
            }
            break;
        case dot:
            options.precision = 0;
            break;
        case precision:
            if (c == '*') {
                options.precision = take_argument<int>(arguments);
                if (options.precision < 0) options.precision = -1;
            } else {
                options.precision = append_digit(options.precision, c - '0');
            }
            break;
        case size:
            if (c == 'h') options.flags |= short_size;
            else if (c == 'l') options.flags |= long_size;
            else if (c == 'w') options.flags |= wide_size;
            break;
        case conversion: {
            char prefix[2];
            int prefix_length = 0;
            bool wide = false;
            if ((c == 'C' || c == 'S') && !(options.flags & (long_size | short_size | wide_size)))
                options.flags |= wide_size;
            switch (c) {
            case 'c': case 'C': {
                const auto value = take_argument<std::uint32_t>(arguments);
                if (options.flags & (long_size | wide_size)) {
                    text = {scratch, write_wide_character(scratch, static_cast<wchar_t>(value))};
                    if (text.length < 0) continue;
                } else {
                    scratch[0] = static_cast<char>(value);
                    text = {scratch, 1};
                }
                break;
            }
            case 's': case 'S':
                if (options.flags & (long_size | wide_size)) {
                    auto* string = take_argument<const wchar_t*>(arguments);
                    if (!string) string = null_wide_100b208c;
                    wide = true;
                    text = {reinterpret_cast<const char*>(string), string_length(string, options.precision)};
                } else {
                    auto* string = take_argument<const char*>(arguments);
                    if (!string) string = null_narrow_100b2088;
                    text = {string, string_length(string, options.precision)};
                }
                break;
            case 'Z': { // Length (two bytes), capacity (two bytes), buffer (four bytes).
                const auto* record = take_argument<const std::uint8_t*>(arguments);
                const auto* data = record ? load_unaligned<const char*>(record + 4) : nullptr;
                if (data) {
                    const int length = load_unaligned<std::int16_t>(record);
                    wide = (options.flags & wide_size) != 0;
                    text = {data, wide ? static_cast<int>(static_cast<unsigned>(length) >> 1) : length};
                } else {
                    data = null_narrow_100b2088;
                    text = {data, static_cast<int>(std::strlen(data))};
                }
                break;
            }
            case 'n': {
                auto* destination = take_argument<void*>(arguments);
                const int count = output.count();
                if (options.flags & short_size) {
                    const auto word = static_cast<std::uint16_t>(count);
                    std::memcpy(destination, &word, sizeof word);
                } else {
                    std::memcpy(destination, &count, sizeof count);
                }
                continue;
            }
            case 'd': case 'i': case 'u': case 'o': case 'x': case 'X': case 'p':
                text = format_integer(scratch + sizeof scratch, c, options, arguments, prefix, prefix_length);
                break;
            case 'e': case 'E': case 'f': case 'g': case 'G':
                text = format_float(scratch, c, options, arguments);
                break;
            case 'B':
                // The table admits B. It consumes no argument and reuses the previous text.
                break;
            }
            write_field(output, options, text, wide, prefix, prefix_length);
            break;
        }
        }
    }
    return output.count();
}

} // namespace nr::graphics

// === src/graphics/dxg_crt_locale.cpp ===
namespace nr::graphics {

void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_allocate_10088075(std::uint32_t);
void* __cdecl dxg_crt_calloc_100881af(std::uint32_t, std::uint32_t);
void __cdecl dxg_crt_free_10087447(void*);
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char*, const char*);
int __cdecl dxg_crt_map_string_10090778(LCID, DWORD, const char*, int, char*, int, UINT, int);
BOOL __cdecl dxg_crt_string_type_10091829(DWORD, const char*, int, WORD*, UINT, LCID, int);
extern volatile LONG dxg_crt_locale_gate_100e18c4, dxg_crt_locale_users_100e18c8;
extern volatile LCID dxg_crt_ctype_locale_100c7f14;
extern volatile UINT dxg_crt_locale_page_100c7f24;
extern volatile char dxg_crt_decimal_point_100b2080;

struct DxgLocaleId {
    WORD language, country, page;
};
struct DxgLocaleParts {
    char language[64], country[64], page[8];
};
NR_ASSERT_LAYOUT_32((sizeof(DxgLocaleId) == 6), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgLocaleParts) == 0x88), "");

int __cdecl dxg_crt_qualify_locale_1008fe75(const DxgLocaleParts*, DxgLocaleId*, DxgLocaleParts*);

namespace {

enum CategoryIndex { all, collate, ctype, monetary, numeric, time, category_count };
constexpr int locale_lock = 0x13;
constexpr std::size_t cache_size = 0x84;
char c_locale[] = "C";                         // 100B1C54
char last_expression_100b1c58[cache_size] = "C";
char last_expansion_100b1cdc[cache_size] = "C";
DxgLocaleId last_id_100c7d6c;
UINT last_page_100c7d74;
LCID category_handles_100c7f0c[category_count];
DxgLocaleId category_ids_100c7f2c[category_count];
volatile UINT collate_page_100c7f28;

struct LocaleAlias {
    const char* search;
    char abbreviation[4];
};
NR_ASSERT_LAYOUT_32((sizeof(LocaleAlias) == 8), "");

constexpr LocaleAlias country_aliases_100b4988[]{
    {"america", "USA"}, {"britain", "GBR"}, {"china", "CHN"}, {"czech", "CZE"},
    {"england", "GBR"}, {"great britain", "GBR"}, {"holland", "NLD"}, {"hong-kong", "HKG"},
    {"new-zealand", "NZL"}, {"nz", "NZL"}, {"pr china", "CHN"}, {"pr-china", "CHN"},
    {"puerto-rico", "PRI"}, {"slovak", "SVK"}, {"south africa", "ZAF"}, {"south korea", "KOR"},
    {"south-africa", "ZAF"}, {"south-korea", "KOR"}, {"trinidad & tobago", "TTO"}, {"uk", "GBR"},
    {"united-kingdom", "GBR"}, {"united-states", "USA"}, {"us", "USA"},
};

constexpr LocaleAlias language_aliases_100b4a40[]{
    {"american", "ENU"}, {"american english", "ENU"}, {"american-english", "ENU"},
    {"australian", "ENA"}, {"belgian", "NLB"}, {"canadian", "ENC"}, {"chh", "ZHH"},
    {"chi", "ZHI"}, {"chinese", "CHS"}, {"chinese-hongkong", "ZHH"},
    {"chinese-simplified", "CHS"}, {"chinese-singapore", "ZHI"}, {"chinese-traditional", "CHT"},
    {"dutch-belgian", "NLB"}, {"english-american", "ENU"}, {"english-aus", "ENA"},
    {"english-belize", "ENL"}, {"english-can", "ENC"}, {"english-caribbean", "ENB"},
    {"english-ire", "ENI"}, {"english-jamaica", "ENJ"}, {"english-nz", "ENZ"},
    {"english-south africa", "ENS"}, {"english-trinidad y tobago", "ENT"},
    {"english-uk", "ENG"}, {"english-us", "ENU"}, {"english-usa", "ENU"},
    {"french-belgian", "FRB"}, {"french-canadian", "FRC"}, {"french-luxembourg", "FRL"},
    {"french-swiss", "FRS"}, {"german-austrian", "DEA"}, {"german-lichtenstein", "DEC"},
    {"german-luxembourg", "DEL"}, {"german-swiss", "DES"}, {"irish-english", "ENI"},
    {"italian-swiss", "ITS"}, {"norwegian", "NOR"}, {"norwegian-bokmal", "NOR"},
    {"norwegian-nynorsk", "NON"}, {"portuguese-brazilian", "PTB"},
    {"spanish-argentina", "ESS"}, {"spanish-bolivia", "ESB"}, {"spanish-chile", "ESL"},
    {"spanish-colombia", "ESO"}, {"spanish-costa rica", "ESC"}, {"spanish-dominican republic", "ESD"},
    {"spanish-ecuador", "ESF"}, {"spanish-el salvador", "ESE"}, {"spanish-guatemala", "ESG"},
    {"spanish-honduras", "ESH"}, {"spanish-mexican", "ESM"}, {"spanish-modern", "ESN"},
    {"spanish-nicaragua", "ESI"}, {"spanish-panama", "ESA"}, {"spanish-paraguay", "ESZ"},
    {"spanish-peru", "ESR"}, {"spanish-puerto rico", "ESU"}, {"spanish-uruguay", "ESY"},
    {"spanish-venezuela", "ESV"}, {"swedish-finland", "SVF"}, {"swiss", "DES"},
    {"uk", "ENG"}, {"us", "ENU"}, {"usa", "ENU"},
};

// 1008FFF2. The caller's upper bounds, 0x16 and 0x40, are inclusive.
template<std::size_t N>
const char* resolve_alias(const LocaleAlias (&aliases)[N], const char* text) {
    if (!*text) return text;
    std::size_t first = 0, last = N;
    while (first < last) {
        const auto index = first + (last - first - 1) / 2;
        const auto relation = dxg_crt_compare_case_10087be0(text, aliases[index].search);
        if (relation < 0) last = index;
        else if (relation > 0) first = index + 1;
        else return aliases[index].abbreviation;
    }
    return text;
}

struct LegacyLocaleInfo {
    LCID locale;
    char id[8];
    const char* language;
    char language_abbreviation[4];
    const char* country;
    char country_abbreviation[4];
    char oem_page[8] = "850";
    char ansi_page[8] = "1252";
};
NR_ASSERT_LAYOUT_32((sizeof(LegacyLocaleInfo) == 0x2c), "");

constexpr LegacyLocaleInfo legacy_locale_info_100b44d0[]{
    {0x040a, "040a", "Spanish - Traditional Sort", "ESP", "Spain", "ESP"},
    {0x040b, "040b", "Finnish", "FIN", "Finland", "FIN"},
    {0x040c, "040c", "French", "FRA", "France", "FRA"},
    {0x040f, "040f", "Icelandic", "ISL", "Iceland", "ISL"},
    {0x041d, "041d", "Swedish", "SVE", "Sweden", "SWE"},
    {0x042d, "042d", "Basque", "EUQ", "Spain", "ESP"},
    {0x080a, "080a", "Spanish", "ESM", "Mexico", "MEX"},
    {0x080c, "080c", "French", "FRB", "Belgium", "BEL"},
    {0x0c07, "0c07", "German", "DEA", "Austria", "AUT"},
    {0x0c09, "0c09", "English", "ENA", "Australia", "AUS"},
    {0x0c0a, "0c0a", "Spanish - Modern Sort", "ESN", "Spain", "ESP"},
    {0x0c0c, "0c0c", "French", "FRC", "Canada", "CAN"},
    {0x100a, "100a", "Spanish", "ESG", "Guatemala", "GTM"},
    {0x100c, "100c", "French", "FRS", "Switzerland", "CHE"},
    {0x140a, "140a", "Spanish", "ESC", "Costa Rica", "CRI"},
    {0x140c, "140c", "French", "FRL", "Luxembourg", "LUX"},
    {0x180a, "180a", "Spanish", "ESA", "Panama", "PAN"},
    {0x1c09, "1c09", "English", "ENS", "South Africa", "ZAF", "437"},
    {0x1c0a, "1c0a", "Spanish", "ESD", "Dominican Republic", "DOM"},
    {0x200a, "200a", "Spanish", "ESV", "Venezuela", "VEN"},
    {0x240a, "240a", "Spanish", "ESO", "Colombia", "COL"},
    {0x280a, "280a", "Spanish", "ESR", "Peru", "PER"},
    {0x2c0a, "2c0a", "Spanish", "ESS", "Argentina", "ARG"},
    {0x300a, "300a", "Spanish", "ESF", "Ecuador", "ECU"},
    {0x340a, "340a", "Spanish", "ESL", "Chile", "CHL"},
    {0x380a, "380a", "Spanish", "ESY", "Uruguay", "URY"},
    {0x3c0a, "3c0a", "Spanish", "ESZ", "Paraguay", "PRY"},
};

// 100905DC. The non-NT path overrides selected fields, padding the output.
int WINAPI legacy_locale_info(LCID id, LCTYPE type, char* output, int capacity) {
    if (capacity < 1) return GetLocaleInfoA(id, type, output, capacity);
    std::size_t first = 0, last = sizeof(legacy_locale_info_100b44d0) / sizeof(LegacyLocaleInfo);
    while (first < last) {
        const auto index = first + (last - first - 1) / 2;
        const auto& entry = legacy_locale_info_100b44d0[index];
        if (id < entry.locale) last = index;
        else if (id > entry.locale) first = index + 1;
        else {
            const char* text;
            switch (type) {
            case LOCALE_ILANGUAGE: text = entry.id; break;
            case LOCALE_SABBREVLANGNAME: text = entry.language_abbreviation; break;
            case LOCALE_SABBREVCTRYNAME: text = entry.country_abbreviation; break;
            case LOCALE_IDEFAULTCODEPAGE: text = entry.oem_page; break;
            case LOCALE_IDEFAULTANSICODEPAGE: text = entry.ansi_page; break;
            case LOCALE_SENGLANGUAGE: text = entry.language; break;
            case LOCALE_SENGCOUNTRY: text = entry.country; break;
            default: return GetLocaleInfoA(id, type, output, capacity);
            }
            const auto length = std::strlen(text);
            const auto limit = static_cast<std::size_t>(capacity - 1);
            const auto copied = length < limit ? length : limit;
            std::memcpy(output, text, copied);
            std::memset(output + copied, 0, capacity - copied);
            return 1;
        }
    }
    return GetLocaleInfoA(id, type, output, capacity);
}

decltype(&GetLocaleInfoA) qualifier_locale_info_100c7f70;

// 100905A6.
void select_qualifier_locale_info() {
    if (!qualifier_locale_info_100c7f70) {
        OSVERSIONINFOA version{};
        version.dwOSVersionInfoSize = sizeof(version);
        qualifier_locale_info_100c7f70 = GetVersionExA(&version) && version.dwPlatformId == VER_PLATFORM_WIN32_NT
            ? GetLocaleInfoA : legacy_locale_info;
    }
}

// 100906C2 and 100906FB.
LCID parse_locale_id(const char* text) {
    LCID result = 0;
    for (int c; (c = static_cast<signed char>(*text++)) != 0;) {
        if (c >= 'a' && c <= 'f') c -= 'a' - '0' - 10;
        else if (c >= 'A' && c <= 'F') c -= 'A' - '0' - 10;
        result = (result << 4) + (c - '0');
    }
    return result;
}

std::size_t language_prefix_length(const char* language) {
    const auto* end = language;
    while ((*end >= 'A' && *end <= 'Z') || (*end >= 'a' && *end <= 'z')) ++end;
    return end - language;
}

// 10092F40 / 10087D1F. The qualifier runs under locale lock 0x13.
bool equal_language_prefix(const char* language, const char* name, std::size_t count) {
    const auto ctype_locale = dxg_crt_ctype_locale_100c7f14;
    const auto lower = [ctype_locale](unsigned char value) -> unsigned {
        if (!ctype_locale) return value >= 'A' && value <= 'Z' ? value + ('a' - 'A') : value;
        if (!(dxg_crt_character_classes_100b1e70[value] & C1_UPPER)) return value;
        const char input = static_cast<char>(value);
        unsigned char output[3];
        const auto length = dxg_crt_map_string_10090778(ctype_locale, LCMAP_LOWERCASE,
            &input, 1, reinterpret_cast<char*>(output), sizeof(output), 0, 1);
        if (!length) return value;
        return length == 1 ? output[0] : output[0] | (output[1] << 8);
    };
    while (count--) {
        const auto left = static_cast<unsigned char>(*language++);
        const auto right = static_cast<unsigned char>(*name++);
        if (!left || !right) return left == right;
        if (lower(left) != lower(right)) return false;
    }
    return true;
}

// 10090525. These LANGIDs cannot supply a country by themselves.
bool is_default_country(LCID locale) {
    constexpr WORD exclusions_100b4974[]{0x0c0c, 0x0c1a, 0x1007, 0x0436, 0x080c,
        0x042d, 0x0403, 0x100c, 0x0810, 0x081d};
    for (const auto excluded : exclusions_100b4974)
        if (LANGIDFROMLCID(locale) == excluded) return false;
    return true;
}

// 10090544. Read the primary language's default before accepting a fallback.
bool is_default_language(LCID locale, bool require_primary_default) {
    char id[0x78];
    const auto primary_default = MAKELANGID(PRIMARYLANGID(locale), SUBLANG_DEFAULT);
    return qualifier_locale_info_100c7f70(primary_default, LOCALE_ILANGUAGE, id, sizeof(id)) &&
        (!require_primary_default || parse_locale_id(id) == locale);
}

enum LocaleMatch : unsigned {
    country_default = 0x01, country_prefix = 0x02, complete_match = 0x04,
    usable_language = 0x100, exact_language = 0x200,
};

struct LocaleQualification {
    const char* language;
    const char* country;
    LCTYPE language_field = 0;
    LCTYPE country_field = 0;
    std::size_t language_prefix = 0;
    bool bare_language = false;
    unsigned matches = 0;
    LCID language_id = 0;
    LCID country_id = 0;

    bool matches_language_prefix(const char* name) const {
        return language_prefix && equal_language_prefix(language, name, language_prefix);
    }

    BOOL select_both(LCID id) {
        matches |= complete_match;
        language_id = country_id = id;
        return FALSE;
    }
};

// EnumSystemLocalesA has no context argument and runs synchronously under the locale lock.
LocaleQualification* active_qualification;

// 100900D1. Prefer an exact pair, then a language prefix in the country,
// then the country's default. A split pair also needs an exact language hit.
BOOL CALLBACK qualify_language_country(char* locale_id) {
    auto& state = *active_qualification;
    const auto id = parse_locale_id(locale_id);
    char name[0x78];
    if (!qualifier_locale_info_100c7f70(id, state.country_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    if (!dxg_crt_compare_case_10087be0(state.country, name)) {
        if (!qualifier_locale_info_100c7f70(id, state.language_field, name, sizeof(name))) {
            state.matches = 0;
            return TRUE;
        }
        if (!dxg_crt_compare_case_10087be0(state.language, name)) {
            state.matches |= usable_language | exact_language;
            return state.select_both(id);
        }
        if (!(state.matches & country_prefix)) {
            if (state.matches_language_prefix(name)) {
                state.matches |= country_prefix;
                state.country_id = id;
                if (state.bare_language) state.language_id = id;
            } else if (!(state.matches & country_default) && is_default_country(id)) {
                state.matches |= country_default;
                state.country_id = id;
            }
        }
    }
    constexpr auto language_match = usable_language | exact_language;
    if ((state.matches & language_match) == language_match) return TRUE;
    if (!qualifier_locale_info_100c7f70(id, state.language_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    const bool exact = !dxg_crt_compare_case_10087be0(state.language, name);
    if (exact) {
        state.matches |= exact_language;
        if (state.bare_language && !is_default_language(id, true)) return TRUE;
    } else if (state.language_field == LOCALE_SABBREVLANGNAME || !state.matches_language_prefix(name) ||
               !is_default_language(id, false)) {
        return TRUE;
    }
    state.matches |= usable_language;
    if (!state.language_id) state.language_id = id;
    return TRUE;
}

// 1009032B and 1009041F.
BOOL CALLBACK qualify_language(char* locale_id) {
    auto& state = *active_qualification;
    const auto id = parse_locale_id(locale_id);
    char name[0x78];
    if (!qualifier_locale_info_100c7f70(id, state.language_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    const bool exact = !dxg_crt_compare_case_10087be0(state.language, name);
    const bool abbreviated = state.language_field == LOCALE_SABBREVLANGNAME;
    if (exact && abbreviated) return state.select_both(id);
    if (!abbreviated && (exact || state.matches_language_prefix(name)) &&
        is_default_language(id, exact && state.bare_language)) return state.select_both(id);
    return TRUE;
}

BOOL CALLBACK qualify_country(char* locale_id) {
    auto& state = *active_qualification;
    const auto id = parse_locale_id(locale_id);
    char name[0x78];
    if (!qualifier_locale_info_100c7f70(id, state.country_field, name, sizeof(name))) {
        state.matches = 0;
        return TRUE;
    }
    if (!dxg_crt_compare_case_10087be0(state.country, name) && is_default_country(id))
        return state.select_both(id);
    return TRUE;
}

// 1009004A, 100902D5, 100903E8, and 100904A5.
bool resolve_locale_ids(LocaleQualification& state) {
    const auto language_length = std::strlen(state.language);
    const bool has_language = language_length != 0;
    const bool has_country = *state.country != '\0';
    if (!has_language && !has_country) {
        state.language_id = state.country_id = GetUserDefaultLCID();
        return true;
    }
    state.language_field = language_length == 3 ? LOCALE_SABBREVLANGNAME : LOCALE_SENGLANGUAGE;
    state.country_field = std::strlen(state.country) == 3 ? LOCALE_SABBREVCTRYNAME : LOCALE_SENGCOUNTRY;
    state.language_prefix = language_length == 3 ? 2 : language_prefix_length(state.language);
    state.bare_language = state.language_prefix == language_length;
    active_qualification = &state;
    EnumSystemLocalesA(has_language ? (has_country ? qualify_language_country : qualify_language) : qualify_country,
        LCID_INSTALLED);
    active_qualification = nullptr;
    if (has_language && has_country) {
        constexpr auto language_match = usable_language | exact_language;
        return (state.matches & language_match) == language_match &&
            (state.matches & (complete_match | country_prefix | country_default));
    }
    return (state.matches & complete_match) != 0;
}

// 100904BF. Page keywords are case sensitive.
std::int32_t resolve_locale_page(LCID country, const char* text) {
    LCTYPE page_field = 0;
    if (!*text || !std::strcmp(text, "ACP")) page_field = LOCALE_IDEFAULTANSICODEPAGE;
    else if (!std::strcmp(text, "OCP")) page_field = LOCALE_IDEFAULTCODEPAGE;
    char page[8];
    if (page_field) {
        if (!qualifier_locale_info_100c7f70(country, page_field, page, sizeof(page))) return 0;
        text = page;
    }
    return dxg_crt_parse_decimal_100873b1(text);
}

// 10092EAC. Both the input and the NLS page field allow seven characters.
void write_locale_page(char* text, std::int32_t page) {
    std::uint32_t value = static_cast<std::uint32_t>(page);
    if (page < 0) {
        *text++ = '-';
        value = 0u - value;
    }
    auto* end = text;
    do {
        *end++ = static_cast<char>('0' + value % 10);
        value /= 10;
    } while (value);
    *end = '\0';
    for (--end; text < end; ++text, --end) {
        const auto digit = *text;
        *text = *end;
        *end = digit;
    }
}

LCID locale_handle(int category) {
    return category == ctype ? dxg_crt_ctype_locale_100c7f14 : category_handles_100c7f0c[category];
}

void set_locale_handle(int category, LCID handle) {
    if (category == ctype) dxg_crt_ctype_locale_100c7f14 = handle;
    else category_handles_100c7f0c[category] = handle;
}

char* allocate_text(std::size_t length) {
    return static_cast<char*>(dxg_crt_allocate_10088075(static_cast<std::uint32_t>(length)));
}

// 10093CD7 and 10093DEA. Each wrapper probes the wide entry independently.
int locale_info_mode(int& mode) {
    if (!mode) {
        if (GetLocaleInfoW(0, LOCALE_ILANGUAGE, nullptr, 0)) mode = 1;
        else if (GetLocaleInfoA(0, LOCALE_ILANGUAGE, nullptr, 0)) mode = 2;
    }
    return mode;
}

int narrow_locale_info(LCID id, LCTYPE type, char* destination, int capacity) {
    static int mode_100c8080;
    const int mode = locale_info_mode(mode_100c8080);
    if (mode == 2) return GetLocaleInfoA(id, type, destination, capacity);
    if (mode != 1) return 0;
    const auto page = dxg_crt_locale_page_100c7f24;
    const int length = GetLocaleInfoW(id, type, nullptr, 0);
    if (!length) return 0;
    wchar_t* text = static_cast<wchar_t*>(std::malloc(length * sizeof(*text)));
    if (!text) return 0;
    auto _free_text = ::nr::make_scope_exit([&]() { std::free(text); });
    if (!GetLocaleInfoW(id, type, text, length)) return 0;
    return WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS, text, -1,
        capacity ? destination : nullptr, capacity, nullptr, nullptr);
}

int wide_locale_info(LCID id, LCTYPE type, wchar_t* destination, int capacity) {
    static int mode_100c807c;
    const int mode = locale_info_mode(mode_100c807c);
    if (mode == 1) return GetLocaleInfoW(id, type, destination, capacity);
    if (mode != 2) return 0;
    const auto page = dxg_crt_locale_page_100c7f24;
    const int length = GetLocaleInfoA(id, type, nullptr, 0);
    if (!length) return 0;
    char* text = static_cast<char*>(std::malloc(static_cast<std::size_t>(length)));
    if (!text) return 0;
    auto _free_text = ::nr::make_scope_exit([&]() { std::free(text); });
    if (!GetLocaleInfoA(id, type, text, length)) return 0;
    return MultiByteToWideChar(page, MB_PRECOMPOSED, text, -1,
        capacity ? destination : nullptr, capacity);
}

// 10092BAF, string mode. Large fields use a second temporary heap block.
int read_locale_string(LCID id, LCTYPE type, char*& destination) {
    char small[128];
    char* text = small;
    int length = narrow_locale_info(id, type, text, sizeof(small));
    if (!length) {
        if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) return -1;
        length = narrow_locale_info(id, type, nullptr, 0);
        if (!length) return -1;
        text = allocate_text(length);
        if (!text) return -1;
        length = narrow_locale_info(id, type, text, length);
    }
    if (length) {
        destination = allocate_text(length);
        if (destination) std::memcpy(destination, text, length);
    }
    if (text != small) dxg_crt_free_10087447(text);
    return length && destination ? 0 : -1;
}

// 10092BAF, byte mode. The native loop clears the result on each iteration.
int read_locale_byte(LCID id, LCTYPE type, std::uint8_t& destination) {
    static wchar_t text_100c7fac[4];
    if (!wide_locale_info(id, type, text_100c7fac, 4)) return -1;
    for (const auto character : text_100c7fac) {
        destination = 0;
        const auto byte = static_cast<std::uint8_t>(character);
        if (!(dxg_crt_character_classes_100b1e70[byte] & C1_DIGIT)) break;
        destination = byte - '0';
    }
    return 0;
}

// 10092CE7. The ANSI fallback must produce one class per input wide character.
BOOL wide_character_classes(const wchar_t* text, int count, WORD* classes) {
    static int mode_100c7fb8;
    if (!mode_100c7fb8) {
        WORD probe;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &probe)) mode_100c7fb8 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &probe)) mode_100c7fb8 = 2;
    }
    if (mode_100c7fb8 == 1) return GetStringTypeW(CT_CTYPE1, text, count, classes);
    if (mode_100c7fb8 != 2) return FALSE;
    const auto page = dxg_crt_locale_page_100c7f24;
    constexpr DWORD flags = WC_COMPOSITECHECK | WC_SEPCHARS;
    const int length = WideCharToMultiByte(page, flags, text, count, nullptr, 0, nullptr, nullptr);
    if (!length) return FALSE;
    char* encoded = static_cast<char*>(std::malloc(static_cast<std::size_t>(length)));
    if (!encoded) return FALSE;
    auto _free_encoded = ::nr::make_scope_exit([&]() { std::free(encoded); });
    std::memset(encoded, 0, length);
    if (!WideCharToMultiByte(page, flags, text, count, encoded, length, nullptr, nullptr)) return FALSE;
    WORD* converted = static_cast<WORD*>(std::malloc((length + 1) * sizeof(*converted)));
    if (!converted) return FALSE;
    auto _free_converted = ::nr::make_scope_exit([&]() { std::free(converted); });
    if (count > length) return FALSE;
    converted[count - 1] = converted[count] = 0xffff;
    const auto result = GetStringTypeA(dxg_crt_ctype_locale_100c7f14, CT_CTYPE1, encoded, length, converted);
    if (converted[count - 1] == 0xffff || converted[count] != 0xffff) return FALSE;
    std::memcpy(classes, converted, count * sizeof(*classes));
    return result;
}

// 1008F7E6. The narrow and wide tables share the C table at startup.
int __cdecl initialize_ctype() {
    static const auto default_classes = dxg_crt_character_classes_100b1e70;
    static WORD* owned_narrow_100c7f04;
    static WORD* owned_wide_100c7f08;
    static const volatile std::uint16_t* volatile wide_classes_100b1e74 = default_classes;
    if (!locale_handle(ctype)) {
        dxg_crt_character_classes_100b1e70 = default_classes;
        wide_classes_100b1e74 = default_classes;
        dxg_crt_free_10087447(owned_narrow_100c7f04);
        dxg_crt_free_10087447(owned_wide_100c7f08);
        owned_narrow_100c7f04 = owned_wide_100c7f08 = nullptr;
        return 0;
    }
    if (!dxg_crt_locale_page_100c7f24) {
        std::uint8_t page = 0;
        if (read_locale_byte(category_ids_100c7f2c[ctype].language, LOCALE_IDEFAULTANSICODEPAGE, page)) return 1;
        dxg_crt_locale_page_100c7f24 = page;
    }
    auto* narrow = static_cast<WORD*>(dxg_crt_allocate_10088075(0x202));
    auto* wide = static_cast<WORD*>(dxg_crt_allocate_10088075(0x202));
    auto* bytes = allocate_text(0x101);
    auto* words = static_cast<wchar_t*>(dxg_crt_allocate_10088075(0x202));
    const bool ready = [&] {
        if (!narrow || !wide || !bytes || !words) return false;
        for (int i = 0; i < 256; ++i) bytes[i] = static_cast<char>(i);
        CPINFO info;
        if (!GetCPInfo(dxg_crt_locale_page_100c7f24, &info) || info.MaxCharSize > 2) return false;
        dxg_crt_character_width_100b207c = static_cast<WORD>(info.MaxCharSize);
        if (info.MaxCharSize > 1) {
            for (auto* pair = info.LeadByte; pair[0] && pair[1]; pair += 2)
                for (int i = pair[0]; i <= pair[1]; ++i) bytes[i] = 0;
        }
        if (!dxg_crt_string_type_10091829(CT_CTYPE1, bytes, 256, narrow + 1, 0, 0, 0)) return false;
        narrow[0] = 0;
        for (int i = 0; i < 256; ++i) words[i] = static_cast<wchar_t>(i);
        if (!wide_character_classes(words, 256, wide + 1)) return false;
        wide[0] = 0;
        if (info.MaxCharSize > 1) {
            for (auto* pair = info.LeadByte; pair[0] && pair[1]; pair += 2)
                for (int i = pair[0]; i <= pair[1]; ++i) narrow[i + 1] = 0x8000;
        }
        return true;
    }();
    if (ready) {
        wide_classes_100b1e74 = wide + 1;
        dxg_crt_character_classes_100b1e70 = narrow + 1;
        dxg_crt_free_10087447(owned_narrow_100c7f04);
        owned_narrow_100c7f04 = narrow;
        dxg_crt_free_10087447(owned_wide_100c7f08);
        owned_wide_100c7f08 = wide;
    } else {
        dxg_crt_free_10087447(narrow);
        dxg_crt_free_10087447(wide);
    }
    dxg_crt_free_10087447(bytes);
    dxg_crt_free_10087447(words);
    return ready ? 0 : 1;
}

struct LocaleConversion {
    char* numeric[3];
    char* monetary[7];
    std::uint8_t monetary_flags[8];
};
NR_ASSERT_LAYOUT_32((sizeof(LocaleConversion) == 0x30), "");
NR_ASSERT_LAYOUT_32((offsetof(LocaleConversion, monetary_flags) == 0x28), "");

char empty_locale_field_100c7fb4[] = "";
char c_decimal_100b5028[] = ".";
LocaleConversion c_conversion_100b5030{
    {c_decimal_100b5028, empty_locale_field_100c7fb4, empty_locale_field_100c7fb4},
    {empty_locale_field_100c7fb4, empty_locale_field_100c7fb4, empty_locale_field_100c7fb4,
     empty_locale_field_100c7fb4, empty_locale_field_100c7fb4, empty_locale_field_100c7fb4,
     empty_locale_field_100c7fb4},
    {127, 127, 127, 127, 127, 127, 127, 127},
};
LocaleConversion* conversion_100b5060 = &c_conversion_100b5030;
LocaleConversion* owned_monetary_100c7f00;
char* numeric_fields_100c7ef4[3];
volatile int decimal_width_100b2084 = 1;

// 1008F761. Remove semicolons and convert the remaining ASCII digits in place.
void decode_grouping(char* grouping) {
    if (!grouping) return;
    auto* out = grouping;
    for (const char* in = grouping; *in; ++in) {
        if (*in != ';') *out++ = (*in >= '0' && *in <= '9') ? *in - '0' : *in;
    }
    *out = '\0';
}

// 1008F39F. The C reset allocates each field separately after releasing the staging strings.
int __cdecl initialize_numeric() {
    auto& active = conversion_100b5060->numeric;
    if (!locale_handle(numeric)) {
        for (auto*& field : numeric_fields_100c7ef4) {
            dxg_crt_free_10087447(field);
            field = nullptr;
        }
        for (unsigned i = 0; i < 3; ++i) {
            active[i] = allocate_text(2);
            if (!active[i]) return -1;
            if (i == 0) std::memcpy(active[i], ".", 2);
            else active[i][0] = '\0';
        }
    } else {
        constexpr LCTYPE fields[]{LOCALE_SDECIMAL, LOCALE_STHOUSAND, LOCALE_SGROUPING};
        const auto country = category_ids_100c7f2c[numeric].country;
        int error = 0;
        for (unsigned i = 0; i < 3; ++i)
            error |= read_locale_string(country, fields[i], numeric_fields_100c7ef4[i]);
        decode_grouping(numeric_fields_100c7ef4[2]);
        if (error) {
            for (auto*& field : numeric_fields_100c7ef4) {
                dxg_crt_free_10087447(field);
                field = nullptr;
            }
            return -1;
        }
        if (active[0] != c_decimal_100b5028)
            for (auto* field : active) dxg_crt_free_10087447(field);
        std::memcpy(active, numeric_fields_100c7ef4, sizeof(active));
    }
    decimal_width_100b2084 = 1;
    dxg_crt_decimal_point_100b2080 = active[0][0];
    return 0;
}

// 1008F63F and 1008F798. Monetary storage never owns the numeric string pointers.
int read_monetary_fields(LocaleConversion& result) {
    constexpr LCTYPE strings[]{LOCALE_SINTLSYMBOL, LOCALE_SCURRENCY, LOCALE_SMONDECIMALSEP,
        LOCALE_SMONTHOUSANDSEP, LOCALE_SMONGROUPING, LOCALE_SPOSITIVESIGN, LOCALE_SNEGATIVESIGN};
    constexpr LCTYPE flags[]{LOCALE_IINTLCURRDIGITS, LOCALE_ICURRDIGITS, LOCALE_IPOSSYMPRECEDES,
        LOCALE_IPOSSEPBYSPACE, LOCALE_INEGSYMPRECEDES, LOCALE_INEGSEPBYSPACE,
        LOCALE_IPOSSIGNPOSN, LOCALE_INEGSIGNPOSN};
    const auto country = category_ids_100c7f2c[monetary].country;
    int error = 0;
    for (unsigned i = 0; i < 7; ++i) {
        error |= read_locale_string(country, strings[i], result.monetary[i]);
        if (i == 4) decode_grouping(result.monetary[i]);
    }
    for (unsigned i = 0; i < 8; ++i)
        error |= read_locale_byte(country, flags[i], result.monetary_flags[i]);
    return error;
}

void release_monetary(LocaleConversion* conversion) {
    if (conversion && conversion->monetary[0] != empty_locale_field_100c7fb4)
        for (auto* field : conversion->monetary) dxg_crt_free_10087447(field);
    dxg_crt_free_10087447(conversion);
}

// 1008F574. Carry the active numeric strings across monetary replacement.
int __cdecl initialize_monetary() {
    auto* next = &c_conversion_100b5030;
    LocaleConversion* owned = nullptr;
    if (locale_handle(monetary)) {
        owned = static_cast<LocaleConversion*>(dxg_crt_calloc_100881af(1, sizeof(LocaleConversion)));
        if (!owned) return 1;
        if (read_monetary_fields(*owned)) {
            release_monetary(owned);
            return 1;
        }
        next = owned;
    }
    if (next != conversion_100b5060)
        std::memcpy(next->numeric, conversion_100b5060->numeric, sizeof(next->numeric));
    conversion_100b5060 = next;
    release_monetary(owned_monetary_100c7f00);
    owned_monetary_100c7f00 = owned;
    return 0;
}

struct TimeLocale {
    const char* fields[43];
};
NR_ASSERT_LAYOUT_32((sizeof(TimeLocale) == 0xac), "");
constexpr TimeLocale c_time_100b4f78{{
    "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat",
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday",
    "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec",
    "January", "February", "March", "April", "May", "June", "July", "August", "September",
    "October", "November", "December", "AM", "PM", "M/d/yy", "dddd, MMMM dd, yyyy", "H:mm:ss",
}};
const TimeLocale* volatile active_time_100b4f70 = &c_time_100b4f78;
TimeLocale* owned_time_100c7ef0;

// 1008EEC1. Windows lists Monday first, but the CRT stores Sunday first.
int read_time_fields(TimeLocale& result) {
    constexpr LCTYPE fields[]{
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30,
        0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
        0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43,
        LOCALE_S1159, LOCALE_S2359, LOCALE_SSHORTDATE, LOCALE_SLONGDATE, LOCALE_STIMEFORMAT,
    };
    const auto& id = category_ids_100c7f2c[time];
    int error = 0;
    for (unsigned i = 0; i < 43; ++i) {
        const unsigned index = i < 6 ? i + 1 : i == 6 ? 0 : i < 13 ? i + 1 : i == 13 ? 7 : i;
        char* value = nullptr;
        error |= read_locale_string(i < 40 ? id.language : id.country, fields[i], value);
        result.fields[index] = value;
    }
    return error;
}

// 1008F20F.
void release_time(TimeLocale* data) {
    if (data)
        for (const auto* field : data->fields) dxg_crt_free_10087447(const_cast<char*>(field));
    dxg_crt_free_10087447(data);
}

// 1008EE30.
int __cdecl initialize_time() {
    TimeLocale* next = nullptr;
    if (locale_handle(time)) {
        next = static_cast<TimeLocale*>(dxg_crt_calloc_100881af(1, sizeof(TimeLocale)));
        if (!next) return 1;
        if (read_time_fields(*next)) {
            release_time(next);
            return 1;
        }
    }
    active_time_100b4f70 = next ? next : &c_time_100b4f78;
    release_time(owned_time_100c7ef0);
    owned_time_100c7ef0 = next;
    return 0;
}

int __cdecl initialize_collate() { return 0; } // 1008FA2B

struct Category {
    const char* name;
    char* current;
    int (__cdecl* initialize)();
};
NR_ASSERT_LAYOUT_32((sizeof(Category) == 0x0c), "");
Category categories_100b1d60[category_count]{
    {"LC_ALL", nullptr, initialize_collate}, {"LC_COLLATE", c_locale, initialize_collate},
    {"LC_CTYPE", c_locale, initialize_ctype}, {"LC_MONETARY", c_locale, initialize_monetary},
    {"LC_NUMERIC", c_locale, initialize_numeric}, {"LC_TIME", c_locale, initialize_time},
};

// 10087AB2. A leading dot can specify a code page without a language.
bool split_expression(const char* expression, DxgLocaleParts& parts) {
    parts = {};
    if (!*expression) return true;
    if (*expression == '.' && expression[1]) {
        const auto length = std::strlen(expression + 1);
        if (length >= sizeof(parts.page)) return false;
        std::memcpy(parts.page, expression + 1, length);
        return true;
    }
    char* const fields[]{parts.language, parts.country, parts.page};
    constexpr std::size_t sizes[]{sizeof(parts.language), sizeof(parts.country), sizeof(parts.page)};
    for (unsigned i = 0; i < 3; ++i) {
        const auto length = std::strcspn(expression, "_.,");
        const char delimiter = expression[length];
        if (!length || length >= sizes[i]) return false;
        if ((i == 0 && delimiter == '.') || (i == 1 && delimiter == '_') ||
            (i == 2 && delimiter && delimiter != ',')) return false;
        std::memcpy(fields[i], expression, length);
        if (!delimiter || delimiter == ',') return true;
        expression += length + 1;
    }
    return false;
}

// 10087975 and 10087B7E. Cache both a nonempty request and its qualified spelling.
bool expand_locale(const char* expression, char* output, DxgLocaleId* id, UINT* page) {
    if (!expression) return false;
    if (std::strcmp(expression, "C") == 0) {
        std::memcpy(output, "C", 2);
        if (id) *id = {};
        if (page) *page = 0;
        return true;
    }
    if (std::strcmp(expression, last_expansion_100b1cdc) != 0 &&
        std::strcmp(expression, last_expression_100b1c58) != 0) {
        DxgLocaleParts parts;
        if (!split_expression(expression, parts) ||
            !dxg_crt_qualify_locale_1008fe75(&parts, &last_id_100c7d6c, &parts)) return false;
        last_page_100c7d74 = last_id_100c7d6c.page;
        const auto language = std::strlen(parts.language);
        const auto country = std::strlen(parts.country);
        const auto code_page = std::strlen(parts.page);
        if (language + (country ? country + 1 : 0) + (code_page ? code_page + 1 : 0) >= cache_size ||
            std::strlen(expression) >= cache_size) return false;
        auto* next = last_expansion_100b1cdc;
        std::memcpy(next, parts.language, language);
        next += language;
        if (country) {
            *next++ = '_';
            std::memcpy(next, parts.country, country);
            next += country;
        }
        if (code_page) {
            *next++ = '.';
            std::memcpy(next, parts.page, code_page);
            next += code_page;
        }
        *next = '\0';
        std::strcpy(last_expression_100b1c58, *expression ? expression : last_expansion_100b1cdc);
    }
    if (id) *id = last_id_100c7d6c;
    if (page) *page = last_page_100c7d74;
    std::strcpy(output, last_expansion_100b1cdc);
    return true;
}

// 100877A1. Install metadata before the category initializer runs.
char* set_category(int category, const char* expression) {
    char expanded[cache_size];
    DxgLocaleId id;
    UINT page;
    if (!expand_locale(expression, expanded, &id, &page)) return nullptr;
    const auto length = std::strlen(expanded) + 1;
    auto* next = allocate_text(length);
    if (!next) return nullptr;
    auto& entry = categories_100b1d60[category];
    auto* const previous = entry.current;
    const auto previous_handle = locale_handle(category);
    const auto previous_page = dxg_crt_locale_page_100c7f24;
    std::memcpy(next, expanded, length);
    entry.current = next;
    set_locale_handle(category, id.language);
    category_ids_100c7f2c[category] = id;
    if (category == ctype) dxg_crt_locale_page_100c7f24 = page;
    if (category == collate) collate_page_100c7f28 = page;
    if (entry.initialize()) {
        // The native failure path restores the name, handle, and CTYPE page only.
        entry.current = previous;
        dxg_crt_free_10087447(next);
        set_locale_handle(category, previous_handle);
        dxg_crt_locale_page_100c7f24 = previous_page;
        return nullptr;
    }
    if (previous != c_locale) dxg_crt_free_10087447(previous);
    return next;
}

// 100878BC. Uniform categories return the CTYPE string, not the aggregate buffer.
char* query_all() {
    auto*& aggregate = categories_100b1d60[all].current;
    if (!aggregate) {
        aggregate = allocate_text(0x351);
        if (!aggregate) return nullptr;
    }
    auto* out = aggregate;
    bool uniform = true;
    for (int i = collate; i < category_count; ++i) {
        const auto& category = categories_100b1d60[i];
        if (i != collate) {
            *out++ = ';';
            if (std::strcmp(categories_100b1d60[i - 1].current, category.current) != 0) uniform = false;
        }
        const auto name_length = std::strlen(category.name);
        std::memcpy(out, category.name, name_length);
        out += name_length;
        *out++ = '=';
        const auto value_length = std::strlen(category.current);
        std::memcpy(out, category.current, value_length);
        out += value_length;
    }
    *out = '\0';
    if (!uniform) return aggregate;
    dxg_crt_free_10087447(aggregate);
    aggregate = nullptr;
    return categories_100b1d60[ctype].current;
}

// 100875DA. Ignore unknown categories; malformed syntax does not undo prior updates.
char* set_composite(const char* expression) {
    bool changed = false;
    do {
        const auto* separator = std::strpbrk(expression, "=;");
        if (!separator || separator == expression || *separator == ';') return nullptr;
        const auto name_length = static_cast<std::size_t>(separator - expression);
        const auto* value = separator + 1;
        const auto length = std::strcspn(value, ";");
        if (!length && *value != ';') return nullptr;
        for (int i = collate; i < category_count; ++i) {
            const auto* const name = categories_100b1d60[i].name;
            if (std::strlen(name) == name_length && !std::memcmp(name, expression, name_length)) {
                char text[cache_size];
                if (length < sizeof(text)) {
                    std::memcpy(text, value, length);
                    text[length] = '\0';
                    if (set_category(i, text)) changed = true;
                }
                break;
            }
        }
        expression = value + length;
        if (!*expression) break;
    } while (*++expression);
    return changed ? query_all() : nullptr;
}

// 100876F8. An already-matching category counts as a success.
char* set_all(const char* expression) {
    char expanded[cache_size];
    if (!expand_locale(expression, expanded, nullptr, nullptr)) return nullptr;
    bool any_succeeded = false;
    bool all_succeeded = true;
    for (int i = collate; i < category_count; ++i) {
        if (std::strcmp(expanded, categories_100b1d60[i].current) == 0 || set_category(i, expanded))
            any_succeeded = true;
        else all_succeeded = false;
    }
    if (!any_succeeded) return nullptr;
    auto* result = query_all();
    if (all_succeeded) {
        auto*& aggregate = categories_100b1d60[all].current;
        dxg_crt_free_10087447(aggregate);
        aggregate = nullptr;
    }
    return result;
}

} // namespace

// 100873B1, also reached through 1008743C.
std::int32_t __cdecl dxg_crt_parse_decimal_100873b1(const char* text) {
    while (dxg_crt_has_class(static_cast<unsigned char>(*text), C1_SPACE)) ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;
    std::uint32_t result = 0;
    for (auto digit = static_cast<unsigned char>(*text); dxg_crt_has_class(digit, C1_DIGIT);
         digit = static_cast<unsigned char>(*++text)) result = result * 10 + digit - '0';
    return static_cast<std::int32_t>(negative ? 0u - result : result);
}

// 1008FE75. IDs are written before the optional names and survive a name lookup failure.
int __cdecl dxg_crt_qualify_locale_1008fe75(const DxgLocaleParts* input, DxgLocaleId* ids, DxgLocaleParts* names) {
    select_qualifier_locale_info();
    if (!input) return 0;
    LocaleQualification state{
        resolve_alias(language_aliases_100b4a40, input->language),
        resolve_alias(country_aliases_100b4988, input->country),
    };
    if (!resolve_locale_ids(state)) return 0;
    const auto page = resolve_locale_page(state.country_id, input->page);
    if (!page || !IsValidCodePage(static_cast<WORD>(page)) || !IsValidLocale(state.language_id, LCID_INSTALLED))
        return 0;
    if (ids) *ids = {static_cast<WORD>(state.language_id), static_cast<WORD>(state.country_id), static_cast<WORD>(page)};
    if (names) {
        if (!qualifier_locale_info_100c7f70(state.language_id, LOCALE_SENGLANGUAGE, names->language, sizeof(names->language)))
            return 0;
        if (!qualifier_locale_info_100c7f70(state.country_id, LOCALE_SENGCOUNTRY, names->country, sizeof(names->country)))
            return 0;
        write_locale_page(names->page, page);
    }
    return 1;
}

// 1008755B–100877A0. Release lock 0x13 before dropping the writer count.
char* __cdecl dxg_crt_set_locale_1008755b(int category, const char* expression) {
    if (category < all || category >= category_count) return nullptr;
    dxg_crt_lock_1008b1f1(locale_lock);
    InterlockedIncrement(&dxg_crt_locale_gate_100e18c4);
    while (dxg_crt_locale_users_100e18c8 != 0) Sleep(1);
    char* result;
    if (category != all)
        result = expression ? set_category(category, expression) : categories_100b1d60[category].current;
    else if (!expression) result = query_all();
    else if (std::strncmp(expression, "LC_", 3) == 0) result = set_composite(expression);
    else result = set_all(expression);
    dxg_crt_unlock_1008b252(locale_lock);
    InterlockedDecrement(&dxg_crt_locale_gate_100e18c4);
    return result;
}

} // namespace nr::graphics

// === src/graphics/dxg_crt_multibyte.cpp ===
namespace nr::graphics {
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
extern volatile std::uint8_t dxg_crt_multibyte_flags_100e1680[257];

volatile UINT dxg_crt_locale_page_100c7f24;
volatile LCID dxg_crt_ctype_locale_100c7f14;
volatile UINT dxg_crt_multibyte_page_100e1564;
volatile WORD dxg_crt_fullwidth_100e1570[6];
volatile int dxg_crt_multibyte_enabled_100e157c;
volatile std::uint8_t dxg_crt_byte_case_100e1580[256];
volatile LCID dxg_crt_multibyte_locale_100e1784;

namespace {
constexpr int multibyte_lock = 25;
constexpr DWORD multibyte_flags = MB_PRECOMPOSED;
int map_api_100c7f74;
int type_api_100c7f94;
int default_page_request_100c7f98;

struct Page {
    UINT id;
    WORD fullwidth[6];
    BYTE ranges[4][8];
};
NR_ASSERT_LAYOUT_32((sizeof(Page) == 48), "");

// 100B4E80. Range groups mark kana, punctuation, lead bytes, and trail bytes.
constexpr Page pages[]{
    {932, {0x8260, 0x8279, 0x21}, {{0xA6, 0xDF}, {0xA1, 0xA5}, {0x81, 0x9F, 0xE0, 0xFC}, {0x40, 0x7E, 0x80, 0xFC}}},
    {936, {0xA3C1, 0xA3DA, 0x20}, {{}, {}, {0x81, 0xFE}, {0x40, 0xFE}}},
    {949, {0xA3C1, 0xA3DA, 0x20}, {{}, {}, {0x81, 0xFE}, {0x41, 0xFE}}},
    {950, {0xA2CF, 0xA2E4, 0x1A, 0xA2E5, 0xA2E8, 0x5B}, {{}, {}, {0x81, 0xFE}, {0x40, 0x7E, 0xA1, 0xFE}}},
    {1361, {0xDA51, 0xDA5E, 0x20, 0xDA5F, 0xDA6A, 0x32}, {{}, {}, {0x81, 0xD3, 0xD8, 0xDE, 0xE0, 0xF9}, {0x31, 0x7E, 0x81, 0xFE}}},
};

// 100925F8.
UINT resolve_page(int request) {
    default_page_request_100c7f98 = false;
    switch (request) {
    case -2: default_page_request_100c7f98 = true; return GetOEMCP();
    case -3: default_page_request_100c7f98 = true; return GetACP();
    case -4: default_page_request_100c7f98 = true; return dxg_crt_locale_page_100c7f24;
    default: return static_cast<UINT>(request);
    }
}

// 10092642.
LCID locale_for_page(UINT page) {
    switch (page) {
    case 932: return 0x411;
    case 936: return 0x804;
    case 949: return 0x412;
    case 950: return 0x404;
    default: return 0;
    }
}
} // namespace

// 10091829. Strict conversion affects the sizing call only.
BOOL __cdecl dxg_crt_string_type_10091829(DWORD kind, const char* text, int count, WORD* types,
                                         UINT page, LCID locale, int strict) {
    if (!type_api_100c7f94) {
        WORD type;
        if (GetStringTypeW(CT_CTYPE1, L"", 1, &type)) type_api_100c7f94 = 1;
        else if (GetStringTypeA(0, CT_CTYPE1, "", 1, &type)) type_api_100c7f94 = 2;
    }
    if (type_api_100c7f94 == 2)
        return GetStringTypeA(locale ? locale : dxg_crt_ctype_locale_100c7f14, kind, text, count, types);
    if (type_api_100c7f94 != 1) return FALSE;
    if (!page) page = dxg_crt_locale_page_100c7f24;
    const auto probe_flags = multibyte_flags | (strict ? MB_ERR_INVALID_CHARS : 0);
    const int length = MultiByteToWideChar(page, probe_flags, text, count, nullptr, 0);
    if (!length) return FALSE;
    wchar_t* wide = static_cast<wchar_t*>(std::malloc(static_cast<std::size_t>(length) * sizeof(*wide)));
    if (!wide) return FALSE;
    auto _free_wide = ::nr::make_scope_exit([&]() { std::free(wide); });
    for (int i = 0; i < length; ++i) wide[i] = 0;
    const int written = MultiByteToWideChar(page, multibyte_flags, text, count, wide, length);
    return written ? GetStringTypeW(kind, wide, written, types) : FALSE;
}

// 10090778 and 1009099C. Mapping stops at the first null in a bounded string.
int __cdecl dxg_crt_map_string_10090778(LCID locale, DWORD flags, const char* text, int count,
                                        char* output, int capacity, UINT page, int strict) {
    if (!map_api_100c7f74) {
        if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, nullptr, 0)) map_api_100c7f74 = 1;
        else if (LCMapStringA(0, LCMAP_LOWERCASE, "", 1, nullptr, 0)) map_api_100c7f74 = 2;
    }
    if (!map_api_100c7f74) return 0;
    if (count > 0) {
        int length = 0;
        while (length < count && text[length]) ++length;
        count = length;
    }
    if (map_api_100c7f74 == 2) return LCMapStringA(locale, flags, text, count, output, capacity);
    if (map_api_100c7f74 != 1) return 0;
    if (!page) page = dxg_crt_locale_page_100c7f24;
    const auto probe_flags = multibyte_flags | (strict ? MB_ERR_INVALID_CHARS : 0);
    const int length = MultiByteToWideChar(page, probe_flags, text, count, nullptr, 0);
    if (!length) return 0;
    wchar_t* wide = static_cast<wchar_t*>(std::malloc(static_cast<std::size_t>(length) * sizeof(*wide)));
    if (!wide) return 0;
    auto _free_wide = ::nr::make_scope_exit([&]() { std::free(wide); });
    if (!MultiByteToWideChar(page, multibyte_flags, text, count, wide, length)) return 0;
    const int mapped = LCMapStringW(locale, flags, wide, length, nullptr, 0);
    if (!mapped) return 0;
    if (flags & LCMAP_SORTKEY) {
        if (!capacity) return mapped;
        return mapped <= capacity && LCMapStringW(locale, flags, wide, length,
            reinterpret_cast<wchar_t*>(output), capacity) ? mapped : 0;
    }
    wchar_t* mapped_text = static_cast<wchar_t*>(std::malloc(static_cast<std::size_t>(mapped) * sizeof(*mapped_text)));
    if (!mapped_text) return 0;
    auto _free_mapped_text = ::nr::make_scope_exit([&]() { std::free(mapped_text); });
    if (!LCMapStringW(locale, flags, wide, length, mapped_text, mapped)) return 0;
    return WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS, mapped_text, mapped,
        capacity ? output : nullptr, capacity, nullptr, nullptr);
}

namespace {

void clear_flags() {
    for (auto& flags : dxg_crt_multibyte_flags_100e1680) flags = 0;
}

void set_fullwidth(const WORD* words) {
    for (unsigned i = 0; i < 6; ++i) dxg_crt_fullwidth_100e1570[i] = words ? words[i] : 0;
}

// 10092675.
void clear_page() {
    clear_flags();
    dxg_crt_multibyte_page_100e1564 = 0;
    dxg_crt_multibyte_enabled_100e157c = 0;
    dxg_crt_multibyte_locale_100e1784 = 0;
    set_fullwidth(nullptr);
}

template<class Apply>
void walk_ranges(const BYTE* pairs, Apply apply) {
    for (; pairs[0] && pairs[1]; pairs += 2)
        for (unsigned byte = pairs[0]; byte <= pairs[1]; ++byte) apply(byte);
}

void mark(unsigned byte, BYTE flags) {
    auto& slot = dxg_crt_multibyte_flags_100e1680[byte + 1];
    slot = static_cast<BYTE>(slot | flags);
}

// 1009269E. Lead bytes are spaces in the one-byte case conversion input.
void build_byte_case() {
    const auto page = dxg_crt_multibyte_page_100e1564;
    CPINFO info;
    if (GetCPInfo(page, &info) == TRUE) {
        constexpr int count = 256;
        char input[count], lower[count]{}, upper[count]{};
        WORD types[count]{};
        input[0] = ' ';
        for (unsigned i = 1; i < count; ++i) input[i] = static_cast<char>(i);
        walk_ranges(info.LeadByte, [&](unsigned byte) { input[byte] = ' '; });
        const auto locale = dxg_crt_multibyte_locale_100e1784;
        dxg_crt_string_type_10091829(CT_CTYPE1, input, count, types, page, locale, 0);
        dxg_crt_map_string_10090778(locale, LCMAP_LOWERCASE, input, count, lower, count, page, 0);
        dxg_crt_map_string_10090778(locale, LCMAP_UPPERCASE, input, count, upper, count, page, 0);
        for (unsigned i = 0; i < count; ++i) {
            BYTE mapped = 0;
            if (types[i] & C1_UPPER) { mark(i, 0x10); mapped = static_cast<BYTE>(lower[i]); }
            else if (types[i] & C1_LOWER) { mark(i, 0x20); mapped = static_cast<BYTE>(upper[i]); }
            dxg_crt_byte_case_100e1580[i] = mapped;
        }
    } else {
        for (unsigned i = 0; i < 256; ++i) {
            BYTE mapped = 0;
            if (i >= 'A' && i <= 'Z') { mark(i, 0x10); mapped = static_cast<BYTE>(i + 0x20); }
            else if (i >= 'a' && i <= 'z') { mark(i, 0x20); mapped = static_cast<BYTE>(i - 0x20); }
            dxg_crt_byte_case_100e1580[i] = mapped;
        }
    }
}
}

// 1009244B. A failed implicit page request resets to the default byte table.
std::int32_t __cdecl dxg_crt_set_multibyte_page_1009244b(std::int32_t request) {
    dxg_crt_lock_1008b1f1(multibyte_lock);
    const UINT page = resolve_page(request);
    if (page != dxg_crt_multibyte_page_100e1564) {
        const Page* known = nullptr;
        for (const auto& entry : pages) if (entry.id == page) { known = &entry; break; }
        if (known) {
            clear_flags();
            for (unsigned i = 0; i < 4; ++i)
                walk_ranges(known->ranges[i], [i](unsigned byte) { mark(byte, static_cast<BYTE>(1u << i)); });
            dxg_crt_multibyte_enabled_100e157c = 1;
            dxg_crt_multibyte_page_100e1564 = page;
            dxg_crt_multibyte_locale_100e1784 = locale_for_page(page);
            set_fullwidth(known->fullwidth);
        } else if (!page) clear_page();
        else {
            CPINFO info;
            if (GetCPInfo(page, &info) == TRUE) {
                dxg_crt_multibyte_locale_100e1784 = 0;
                clear_flags();
                dxg_crt_multibyte_page_100e1564 = page;
                const bool multiple = info.MaxCharSize > 1;
                if (multiple) {
                    walk_ranges(info.LeadByte, [](unsigned byte) { mark(byte, 4); });
                    for (unsigned byte = 1; byte < 255; ++byte) mark(byte, 8);
                    dxg_crt_multibyte_locale_100e1784 = locale_for_page(page);
                }
                dxg_crt_multibyte_enabled_100e157c = multiple;
                set_fullwidth(nullptr);
            } else if (default_page_request_100c7f98) clear_page();
            else { dxg_crt_unlock_1008b252(multibyte_lock); return -1; }
        }
        build_byte_case();
    }
    dxg_crt_unlock_1008b252(multibyte_lock);
    return 0;
}
}
