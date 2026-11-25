#include "crt_thread.h"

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
