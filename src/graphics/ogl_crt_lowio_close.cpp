#include "ogl_crt_lowio.h"

namespace nr::graphics {

// rend_ogl.dll 100638B7, 93 bytes.
std::int32_t __cdecl ogl_close_descriptor_100638b7(std::uint32_t descriptor) {
    if (descriptor < ogl_descriptor_limit_10194500 && (ogl_descriptor_entry(descriptor)->flags & 1)) {
        ogl_lock_descriptor_10063a83(descriptor);
        const auto result = ogl_close_descriptor_lk_10063914(descriptor);
        ogl_unlock_descriptor_10063ae2(descriptor);
        return result;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return -1;
}

// rend_ogl.dll 10063914, 131 bytes.
std::int32_t __cdecl ogl_close_descriptor_lk_10063914(std::uint32_t descriptor) {
    DWORD error = 0;
    if (ogl_descriptor_handle_10063a41(descriptor) != INVALID_HANDLE_VALUE) {
        bool shared_standard_handle = false;
        if (descriptor == 1 || descriptor == 2) {
            const auto error_handle = ogl_descriptor_handle_10063a41(2);
            shared_standard_handle = ogl_descriptor_handle_10063a41(1) == error_handle;
        }
        if (!shared_standard_handle) {
            const auto handle = ogl_descriptor_handle_10063a41(descriptor);
            if (!CloseHandle(handle)) error = GetLastError();
        }
    }
    ogl_detach_descriptor_handle_100639c2(descriptor);
    ogl_descriptor_entry(descriptor)->flags &= 0;
    if (error) { ogl_map_os_error_10062642(error); return -1; }
    return 0;
}

}
