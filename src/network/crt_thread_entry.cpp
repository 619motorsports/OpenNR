#include "crt_thread.h"
#include "../core/crt_error.h"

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
