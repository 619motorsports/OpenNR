#include "ogl_crt_lowio.h"

namespace nr::graphics {

// rend_ogl.dll 10063A41, 66 bytes.
HANDLE __cdecl ogl_descriptor_handle_10063a41(std::uint32_t descriptor) {
    if (descriptor < ogl_descriptor_limit_10194500) {
        auto entry = ogl_descriptor_entry(descriptor);
        if (entry->flags & 1) return entry->handle;
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return INVALID_HANDLE_VALUE;
}

// rend_ogl.dll 100639C2, 127 bytes.
std::int32_t __cdecl ogl_detach_descriptor_handle_100639c2(std::uint32_t descriptor) {
    if (descriptor < ogl_descriptor_limit_10194500) {
        auto entry = ogl_descriptor_entry(descriptor);
        if ((entry->flags & 1) && entry->handle != INVALID_HANDLE_VALUE) {
            if (ogl_application_type_1017a9d8 == 1) {
                if (descriptor == 0) SetStdHandle(STD_INPUT_HANDLE, nullptr);
                else if (descriptor == 1) SetStdHandle(STD_OUTPUT_HANDLE, nullptr);
                else if (descriptor == 2) SetStdHandle(STD_ERROR_HANDLE, nullptr);
            }
            auto& handle = ogl_descriptor_entry(descriptor)->handle;
            *reinterpret_cast<volatile std::uintptr_t*>(&handle) |= 0xffffffffu;
            return 0;
        }
    }
    *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
    *ogl_os_error_pointer_100626be() &= 0;
    return -1;
}

// rend_ogl.dll 100621AA, 115 bytes.
std::uint32_t __cdecl ogl_seek_descriptor_lk_100621aa(std::uint32_t descriptor, std::int32_t distance, std::uint32_t origin) {
    const auto handle = ogl_descriptor_handle_10063a41(descriptor);
    if (handle == INVALID_HANDLE_VALUE) {
        *static_cast<volatile std::int32_t*>(ogl_error_pointer_100626b5()) = 9;
        return 0xffffffffu;
    }
    const auto position = SetFilePointer(handle, distance, nullptr, origin);
    const auto error = position == 0xffffffffu ? GetLastError() : 0;
    if (error) { ogl_map_os_error_10062642(error); return 0xffffffffu; }
    ogl_descriptor_entry(descriptor)->flags &= 0xfd;
    return position;
}

}
