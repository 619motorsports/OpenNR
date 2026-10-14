#include "ogl_crt_lowio.h"

namespace nr::graphics {

// rend_ogl.dll 10061EC2, 147 bytes.
std::int32_t __cdecl ogl_commit_descriptor_10061ec2(std::uint32_t descriptor) {
    if (descriptor >= ogl_descriptor_limit_10194500 || !(ogl_descriptor_entry(descriptor)->flags & 1)) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
        return -1;
    }
    ogl_lock_descriptor_10063a83(descriptor);
    std::int32_t result = 0;
    if (ogl_descriptor_entry(descriptor)->flags & 1) {
        const auto handle = ogl_descriptor_handle_10063a41(descriptor);
        const auto error = FlushFileBuffers(handle) ? 0 : GetLastError();
        if (error) {
            *ogl_os_error_pointer_100626be() = error;
            *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
            result = -1;
        }
    } else {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
        result = -1;
    }
    ogl_unlock_descriptor_10063ae2(descriptor);
    return result;
}

}
