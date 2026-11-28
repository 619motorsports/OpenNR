#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <new>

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
static_assert(sizeof(SignalAction) == 12);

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
static_assert(sizeof(ThreadState) == 0x74);
static_assert(offsetof(ThreadState, actions) == 0x50);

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
