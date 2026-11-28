#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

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

static_assert(sizeof(CRITICAL_SECTION) == 24);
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

static_assert(sizeof(RuntimeMessage) == 8);
static_assert(offsetof(RuntimeMessageData, adjacent_filter) == 0x90);
static_assert(offsetof(RuntimeMessageData, adjacent_message) == 0x94);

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
        __try {
            thread_terminate_handler(dxg_crt_get_thread_data_1008c7ef())();
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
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
