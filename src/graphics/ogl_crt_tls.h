#pragma once
#include "../platform/msvc_alias.h"

#include "ogl_crt_lowio.h"

namespace nr::graphics {

extern volatile std::uint32_t ogl_tls_index_10072e30;
struct OglExceptionAction {
    std::uint32_t exception;
    std::uint32_t signal;
    std::uintptr_t handler;
};
NR_ASSERT_LAYOUT_32((sizeof(OglExceptionAction) == 12), "");
extern OglExceptionAction ogl_thread_actions_100750b0[10];
extern const OglTextScope ogl_calloc_scopes_10067568[2];
std::int32_t __cdecl initialize_ogl_thread_runtime_1005ecea();
void __cdecl destroy_ogl_thread_runtime_1005ed3e();
void __cdecl initialize_ogl_thread_fields_1005ed5c(void*);
void __cdecl release_ogl_thread_state_1005edd6(void*);
void* __cdecl allocate_zero_ogl_blocks_1005c32d(std::uint32_t, std::uint32_t);

template<class T> inline volatile T& ogl_thread_field(void* state, unsigned offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(state) + offset);
}

}
