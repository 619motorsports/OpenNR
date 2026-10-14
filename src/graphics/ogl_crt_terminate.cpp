#include "ogl_crt_error.h"

namespace nr::graphics {

// rend_ogl.dll 10059969, 17 bytes.
void __cdecl ogl_quick_exit_10059969(std::uint32_t code) {
    ogl_doexit_10059989(code, 1, 0);
}

// rend_ogl.dll 10059989, 163 bytes.
void __cdecl ogl_doexit_10059989(std::uint32_t code, std::int32_t quick, std::int32_t returns) {
    lock_ogl_exit_list_10059a2e();
    if (ogl_exit_complete_1017a9c0 == 1) TerminateProcess(GetCurrentProcess(), code);
    ogl_exit_in_progress_1017a9bc = 1;
    ogl_exit_returns_1017a9b8 = static_cast<std::uint8_t>(returns);
    if (!quick) {
        if (ogl_exit_list_begin_10195530) {
            auto cursor = reinterpret_cast<std::uintptr_t>(ogl_exit_list_current_1019552c) - 4;
            while (cursor >= reinterpret_cast<std::uintptr_t>(ogl_exit_list_begin_10195530)) {
                const auto callback = *reinterpret_cast<OglExitCallback*>(cursor);
                if (callback) callback();
                cursor -= 4;
            }
        }
        ogl_call_initializers_10059a40(ogl_preterminators_1006a310, ogl_preterminators_1006a310 + 2);
    }
    ogl_call_initializers_10059a40(ogl_terminators_1006a31c, ogl_terminators_1006a31c + 1);
    if (!returns) {
        ogl_exit_complete_1017a9c0 = 1;
        ExitProcess(code);
    }
    unlock_ogl_exit_list_10059a37();
}

// rend_ogl.dll 10059A40, 26 bytes.
void __cdecl ogl_call_initializers_10059a40(OglExitCallback* first, OglExitCallback* last) {
    while (first < last) {
        if (*first) (*first)();
        ++first;
    }
}

// rend_ogl.dll 10059B3E..10059B51, 20 bytes. The tail target is separate.
std::int32_t __cdecl ogl_stdio_termination_10059b3e() {
    const auto result = ogl_flush_all_1005c575();
    if (ogl_exit_returns_1017a9b8) return ogl_close_all_1005c46a();
    return result;
}

}
