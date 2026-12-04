#include "crt_thread.h"
#include "../core/crt_error.h"

// === src/network/crt_thread_data.cpp ===
namespace nr2003::core {

DWORD crt_tls_index_0075d74c = TLS_OUT_OF_INDEXES;
std::int32_t crt_fp_action_first_0075da50 = 3;
std::int32_t crt_fp_action_count_0075da54 = 7;
std::int32_t crt_action_count_0075da5c = 10;
ThreadHook crt_thread_begin_hook_0075cb9c = crt_empty_thread_hook_006c4e79;
ThreadHook crt_thread_end_hook_0075cba0 = crt_empty_thread_hook_006c4e79;
ThreadExceptionAction crt_default_actions_0075d9d8[10] = {
    {0xC0000005UL, 11, 0},
    {0xC000001DUL, 4, 0},
    {0xC0000096UL, 4, 0},
    {0xC000008DUL, 8, 0},
    {0xC000008EUL, 8, 0},
    {0xC000008FUL, 8, 0},
    {0xC0000090UL, 8, 0},
    {0xC0000091UL, 8, 0},
    {0xC0000092UL, 8, 0},
    {0xC0000093UL, 8, 0},
};
const ThreadErrorMap crt_error_map_0075d870[45] = {
    {1, 22},
    {2, 2},
    {3, 2},
    {4, 24},
    {5, 13},
    {6, 9},
    {7, 12},
    {8, 12},
    {9, 12},
    {10, 7},
    {11, 8},
    {12, 22},
    {13, 22},
    {15, 2},
    {16, 13},
    {17, 18},
    {18, 2},
    {33, 13},
    {53, 2},
    {65, 13},
    {67, 2},
    {80, 17},
    {82, 13},
    {83, 13},
    {87, 22},
    {89, 11},
    {108, 13},
    {109, 32},
    {112, 28},
    {114, 9},
    {6, 22},
    {128, 10},
    {129, 10},
    {130, 9},
    {131, 22},
    {132, 13},
    {145, 41},
    {158, 13},
    {161, 2},
    {164, 11},
    {167, 13},
    {183, 17},
    {206, 2},
    {215, 11},
    {1816, 12},
};

}

// === src/network/crt_thread_init.cpp ===
namespace nr2003::core {

void __cdecl initialize_thread_data_006cfae6(CrtThreadData* data) {
    data->actions = crt_default_actions_0075d9d8;
    data->random_seed = 1;
}

void __cdecl crt_empty_thread_hook_006c4e79() {
    // Original body is one RET instruction.
}

}

// === src/network/crt_thread_start.cpp ===
namespace nr2003::core {

HANDLE __cdecl begin_thread_006c737b(ThreadCallback callback,
                                   std::uint32_t stack_size, void* argument) {
    auto* data = static_cast<CrtThreadData*>(crt_callocate_006d2a92(1, 0x74));
    DWORD error = 0;
    if (data != nullptr) {
        initialize_thread_data_006cfae6(data);
        data->callback = callback;
        data->callback_argument = argument;
        const HANDLE handle = CreateThread(nullptr, stack_size, crt_thread_entry_006c73f2,
                                           data, CREATE_SUSPENDED, &data->thread_id);
        data->handle = handle;
        if (handle != nullptr && ResumeThread(handle) != 0xFFFFFFFFUL)
            return handle;
        error = GetLastError();
    }
    crt_free_006c6751(data);
    if (error != 0) map_thread_error_006d0513(error);
    return INVALID_HANDLE_VALUE;
}

}

// === src/network/crt_thread_tls.cpp ===
namespace nr2003::core {

std::int32_t __cdecl initialize_thread_tls_006cfa74() {
    initialize_crt_locks_006d01a1();
    crt_tls_index_0075d74c = TlsAlloc();
    if (crt_tls_index_0075d74c != TLS_OUT_OF_INDEXES) {
        auto* data = static_cast<CrtThreadData*>(crt_callocate_006d2a92(1, 0x74));
        if (data != nullptr && TlsSetValue(crt_tls_index_0075d74c, data)) {
            initialize_thread_data_006cfae6(data);
            const DWORD thread_id = GetCurrentThreadId();
            data->handle = INVALID_HANDLE_VALUE;
            data->thread_id = thread_id;
            return 1;
        }
    }
    return 0;
}

CrtThreadData* __cdecl get_thread_data_006cfaf9() {
    const DWORD saved_error = GetLastError();
    auto* data = static_cast<CrtThreadData*>(TlsGetValue(crt_tls_index_0075d74c));
    if (data == nullptr) {
        data = static_cast<CrtThreadData*>(crt_callocate_006d2a92(1, 0x74));
        if (data != nullptr && TlsSetValue(crt_tls_index_0075d74c, data)) {
            initialize_thread_data_006cfae6(data);
            const DWORD thread_id = GetCurrentThreadId();
            data->handle = INVALID_HANDLE_VALUE;
            data->thread_id = thread_id;
        } else {
            crt_message_exit_006c6708(16);
        }
    }
    SetLastError(saved_error);
    return data;
}

// Main 006C5BF8 saves the new 32-bit seed before returning its 15-bit sample.
std::int32_t __cdecl crt_random_006c5bf8() {
    auto& seed = get_thread_data_006cfaf9()->random_seed;
    seed = seed * 214013u + 2531011u;
    return static_cast<std::int32_t>((seed >> 16) & 0x7fffu);
}

void __cdecl free_thread_data_006cfb60(CrtThreadData* data) {
    if (crt_tls_index_0075d74c == TLS_OUT_OF_INDEXES) return;
    if (data == nullptr)
        data = static_cast<CrtThreadData*>(TlsGetValue(crt_tls_index_0075d74c));
    if (data != nullptr) {
        if (data->allocation_24 != nullptr) crt_free_006c6751(data->allocation_24);
        if (data->allocation_28 != nullptr) crt_free_006c6751(data->allocation_28);
        if (data->allocation_30 != nullptr) crt_free_006c6751(data->allocation_30);
        if (data->allocation_38 != nullptr) crt_free_006c6751(data->allocation_38);
        if (data->allocation_40 != nullptr) crt_free_006c6751(data->allocation_40);
        if (data->allocation_44 != nullptr) crt_free_006c6751(data->allocation_44);
        if (data->actions != crt_default_actions_0075d9d8)
            crt_free_006c6751(data->actions);
        crt_free_006c6751(data);
    }
    TlsSetValue(crt_tls_index_0075d74c, nullptr);
}

}

// === src/network/crt_thread_entry.cpp ===
namespace nr2003::core {

DWORD WINAPI crt_thread_entry_006c73f2(void* argument) {
    auto* data = static_cast<CrtThreadData*>(argument);
    if (!TlsSetValue(crt_tls_index_0075d74c, data)) crt_message_exit_006c6708(16);
    if (crt_thread_begin_hook_0075cb9c != nullptr) crt_thread_begin_hook_0075cb9c();
    DWORD saved_exception = 0;
    __try {
        data->callback(data->callback_argument);
        end_thread_006c7485();
    } __except ((saved_exception = GetExceptionCode(),
                crt_exception_filter_006d0598(saved_exception, GetExceptionInformation()))) {
        crt_immediate_exit_006c7ad0(static_cast<std::int32_t>(saved_exception));
    }
    return 0;
}

void __cdecl end_thread_006c7485() {
    if (crt_thread_end_hook_0075cba0 != nullptr) crt_thread_end_hook_0075cba0();
    auto* data = get_thread_data_006cfaf9();
    if (data == nullptr) crt_message_exit_006c6708(16);
    if (data->handle != INVALID_HANDLE_VALUE) CloseHandle(data->handle);
    free_thread_data_006cfb60(data);
    ExitThread(0);
}

}

// === src/network/crt_thread_error.cpp ===
namespace nr2003::core {

std::int32_t* __cdecl thread_errno_006d0586() {
    return &get_thread_data_006cfaf9()->errno_value;
}

DWORD* __cdecl thread_dos_errno_006d058f() {
    return &get_thread_data_006cfaf9()->dos_errno;
}

void __cdecl map_thread_error_006d0513(DWORD error) {
    *thread_dos_errno_006d058f() = error;
    for (const auto& entry : crt_error_map_0075d870) {
        if (error == entry.os_error) {
            *thread_errno_006d0586() = entry.errno_value;
            return;
        }
    }
    if (error > 18 && error < 37) {
        *thread_errno_006d0586() = 13;
        return;
    }
    if (error > 187 && error < 203) {
        *thread_errno_006d0586() = 8;
        return;
    }
    *thread_errno_006d0586() = 22;
}

}
