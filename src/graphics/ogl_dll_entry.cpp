#include "ogl_dll_entry.h"
#include <GL/gl.h>

namespace nr::graphics {

// rend_ogl.dll 1005A51D, 157 bytes. Both native lifecycle functions return with RET 0C.
BOOL WINAPI enter_ogl_dll_1005a51d(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_DETACH) {
        if (ogl_runtime_attaches_1017a9c8 == 0) return FALSE;
    } else if (reason == DLL_PROCESS_ATTACH || reason == DLL_THREAD_ATTACH) {
        const auto hook = ogl_dll_hook_10194508;
        if (hook && !hook(instance, reason, reserved)) return FALSE;
        if (!dispatch_ogl_crt_1005a444(instance, reason, reserved)) return FALSE;
    }

    auto result = dispatch_ogl_renderer_dll_10011e90(instance, reason, reserved);
    if (reason == DLL_PROCESS_ATTACH) {
        if (result) return result;
        dispatch_ogl_crt_1005a444(instance, DLL_PROCESS_DETACH, reserved);
    }
    if (reason != DLL_PROCESS_DETACH && reason != DLL_THREAD_DETACH) return result;
    if (!dispatch_ogl_crt_1005a444(instance, reason, reserved)) result = FALSE;
    if (result) {
        const auto hook = ogl_dll_hook_10194508;
        if (hook) result = hook(instance, reason, reserved);
    }
    return result;
}

// rend_ogl.dll 10011E90, 95 bytes. Native API calls can change the canonical renderer pointer.
BOOL WINAPI dispatch_ogl_renderer_dll_10011e90(HINSTANCE, DWORD reason, LPVOID) {
    auto& renderer = reinterpret_cast<void* volatile&>(ogl_renderer_interface_10079e64);
    if (reason == DLL_PROCESS_DETACH && renderer) {
        wglMakeCurrent(nullptr, nullptr);
        const auto current = static_cast<OglRendererStorage*>(renderer);
        if (*reinterpret_cast<volatile std::uint8_t*>(current->bytes + 0x7C))
            ChangeDisplaySettingsA(nullptr, 0);
        auto* allocation = static_cast<OglRendererStorage*>(renderer);
        if (allocation) {
            destroy_ogl_renderer_100128d0(allocation);
            ogl_mem_free_10057d08(allocation);
        }
        renderer = nullptr;
    }
    return TRUE;
}

}
