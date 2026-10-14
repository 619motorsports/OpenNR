#include "ogl_crt_tls.h"
#include <initializer_list>

namespace nr::graphics {

// rend_ogl.dll 1005ED5C, 19 bytes. Only these two fields are initialized here.
void __cdecl initialize_ogl_thread_fields_1005ed5c(void* state) {
    ogl_thread_field<void*>(state, 0x50) = ogl_thread_actions_100750b0;
    ogl_thread_field<std::uint32_t>(state, 0x14) = 1;
}

// rend_ogl.dll 1005ECEA, 84 bytes.
std::int32_t __cdecl initialize_ogl_thread_runtime_1005ecea() {
    initialize_ogl_locks_1005b751();
    const auto index = TlsAlloc();
    ogl_tls_index_10072e30 = index;
    if (index == 0xffffffffu) return 0;
    void* state = allocate_zero_ogl_blocks_1005c32d(1, 0x74);
    if (!state || !TlsSetValue(ogl_tls_index_10072e30, state)) return 0;
    initialize_ogl_thread_fields_1005ed5c(state);
    const auto thread = GetCurrentThreadId();
    ogl_thread_field<std::uint32_t>(state, 4) |= 0xffffffffu;
    ogl_thread_field<std::uint32_t>(state, 0) = thread;
    return 1;
}

// rend_ogl.dll 1005ED3E, 30 bytes.
void __cdecl destroy_ogl_thread_runtime_1005ed3e() {
    destroy_ogl_locks_1005b77a();
    const auto index = ogl_tls_index_10072e30;
    if (index != 0xffffffffu) {
        TlsFree(index);
        ogl_tls_index_10072e30 |= 0xffffffffu;
    }
}

// rend_ogl.dll 1005ED6F, 103 bytes.
void* __cdecl get_ogl_thread_state_1005ed6f() {
    const auto saved_error = GetLastError();
    void* state = TlsGetValue(ogl_tls_index_10072e30);
    if (!state) {
        state = allocate_zero_ogl_blocks_1005c32d(1, 0x74);
        if (!state || !TlsSetValue(ogl_tls_index_10072e30, state)) ogl_amsg_exit_1005a5ba(16);
        else {
            initialize_ogl_thread_fields_1005ed5c(state);
            const auto thread = GetCurrentThreadId();
            ogl_thread_field<std::uint32_t>(state, 4) |= 0xffffffffu;
            ogl_thread_field<std::uint32_t>(state, 0) = thread;
        }
    }
    SetLastError(saved_error);
    return state;
}

// rend_ogl.dll 1005EDD6, 160 bytes.
void __cdecl release_ogl_thread_state_1005edd6(void* state) {
    const auto index = ogl_tls_index_10072e30;
    if (index == 0xffffffffu) return;
    if (!state) state = TlsGetValue(index);
    if (state) {
        for (const auto offset : {0x24u, 0x28u, 0x30u, 0x38u, 0x40u, 0x44u}) {
            const auto pointer = ogl_thread_field<void*>(state, offset);
            if (pointer) free_ogl_crt_heap_100618c5(pointer);
        }
        const auto actions = ogl_thread_field<void*>(state, 0x50);
        if (actions != ogl_thread_actions_100750b0) free_ogl_crt_heap_100618c5(actions);
        free_ogl_crt_heap_100618c5(state);
    }
    TlsSetValue(ogl_tls_index_10072e30, nullptr);
}

}
