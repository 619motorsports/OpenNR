#include "crt_thread.h"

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
