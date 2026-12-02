#include "ogl_crt_error.h"
#include "ogl_crt_stream.h"
#include "ogl_crt_lowio.h"
#include "ogl_crt_output.h"
#include "ogl_crt_input.h"
#include "ogl_space_bridge_10059edb.h"
#include "ogl_integer_runtime.h"
#include "ogl_text_wrappers.h"
#include "ogl_fp_startup.h"
#include "ogl_float_conversion.h"
#include "../core/crt_scan.h"
#include "../core/crt_c_initializers.h"
#include <cstring>
#include <cstdarg>
#include "ogl_crt_format.h"
#include "ogl_crt_tls.h"
#include <initializer_list>
#include "ogl_crt_dispatcher.h"

namespace nr::graphics {

// rend_ogl.dll 1005A444, 217 bytes. The original RET 0C proves all three arguments.
BOOL WINAPI dispatch_ogl_crt_1005a444(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        ogl_os_build_1017a984 = GetVersion();
        if (!initialize_ogl_heap_1005f423(1)) return FALSE;
        const auto version = ogl_os_build_1017a984;
        const auto minor = reinterpret_cast<volatile std::uint8_t*>(&ogl_os_build_1017a984)[1];
        ogl_os_build_1017a984 >>= 16;
        ogl_os_major_1017a98c = version & 255;
        ogl_os_minor_1017a990 = minor;
        ogl_os_version_1017a988 = ((version & 255) << 8) + minor;
        if (!initialize_ogl_thread_runtime_1005ecea()) {
            terminate_ogl_heap_1005f480();
            return FALSE;
        }
        ogl_command_line_10194504 = GetCommandLineA();
        ogl_environment_block_1017a9cc = retrieve_ogl_environment_1005f17c();
        initialize_ogl_descriptors_1005c11d();
        initialize_ogl_arguments_1005ef2f();
        initialize_ogl_environment_1005ee76();
        initialize_ogl_crt_callbacks_1005992b();
        ogl_runtime_attaches_1017a9c8 = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(ogl_runtime_attaches_1017a9c8) + 1);
    } else if (reason == DLL_PROCESS_DETACH) {
        if (ogl_runtime_attaches_1017a9c8 <= 0) return FALSE;
        ogl_runtime_attaches_1017a9c8 = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(ogl_runtime_attaches_1017a9c8) - 1);
        if (!reinterpret_cast<volatile std::int32_t&>(ogl_exit_in_progress_1017a9bc)) {
            terminate_ogl_crt_callbacks_1005997a();
        }
        destroy_ogl_descriptors_1005c2d9();
        destroy_ogl_thread_runtime_1005ed3e();
        terminate_ogl_heap_1005f480();
    } else if (reason == DLL_THREAD_DETACH) {
        release_ogl_thread_state_1005edd6(nullptr);
    }
    return TRUE;
}

// rend_ogl.dll 1005992B, 45 bytes.
void __cdecl initialize_ogl_crt_callbacks_1005992b() {
    const auto initialize_fp = ogl_fp_initializer_100724a8;
    if (initialize_fp) initialize_fp();
    ogl_call_initializers_10059a40(ogl_c_initializers_1006a2fc, ogl_c_initializers_1006a2fc + 4);
    ogl_call_initializers_10059a40(ogl_cpp_initializers_1006a000, ogl_cpp_initializers_1006a000 + 190);
}

// rend_ogl.dll 1005997A, 15 bytes.
void __cdecl terminate_ogl_crt_callbacks_1005997a() {
    ogl_doexit_10059989(0, 0, 1);
}

}

