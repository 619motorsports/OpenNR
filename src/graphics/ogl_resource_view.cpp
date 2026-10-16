#include "ogl_resource_constructor.h"

namespace nr::graphics {
// rend_ogl.dll 10005690, 201 bytes. Read the actual output argument after construction.
std::uint32_t __fastcall create_ogl_resource_view_10005690(void* renderer, void*, void** volatile output) {
    void* allocation = renderer;
    if (!ogl_mem_allocate_10057d0e(&allocation, 0x88) || !allocation) {
        *output = nullptr;
        return 0;
    }
    ogl_frame_field<void*>(allocation, 0) = ogl_named_resource_table_10065550;
    ogl_frame_field<std::uint32_t>(allocation, 8) = 1;
    ogl_frame_field<const std::uint8_t*>(allocation, 4) = ogl_resource_view_table_100654a8;
    ogl_frame_field<std::uint32_t>(allocation, 0x84) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x78) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x7C) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x80) = 0;
    ogl_frame_field<const std::uint8_t*>(allocation, 0) = ogl_resource_view_table_1006568c;
    ogl_frame_field<const std::uint8_t*>(allocation, 4) = ogl_resource_view_table_10065628;
    ogl_frame_field<std::uint32_t>(allocation, 0x30) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x34) = 0;
    ogl_frame_field<std::uint32_t>(allocation, 0x38) = 0;
    set_ogl_resource_view_parameters_10005950(allocation, nullptr, 0x3E800000, 0x47C35000, 0xC3480000, 0x43480000, 0xC3480000, 0x43480000);
    set_ogl_resource_rotation_10058300(static_cast<std::uint8_t*>(allocation) + 0x3C, 0.0f, 0.0f, 0.0f);
    *output = allocation;
    return 1;
}

// rend_ogl.dll 10005950, 45 bytes. Preserve actual incoming-word read/store order.
__declspec(noinline) std::uint32_t __fastcall set_ogl_resource_view_parameters_10005950(
    void* object, void*, volatile std::uint32_t first, volatile std::uint32_t second,
    volatile std::uint32_t third, volatile std::uint32_t fourth,
    volatile std::uint32_t fifth, volatile std::uint32_t sixth) {
    const auto a = first;
    const auto b = second;
    ogl_frame_field<std::uint32_t>(object, 0x60) = a;
    const auto c = third;
    ogl_frame_field<std::uint32_t>(object, 0x64) = b;
    const auto d = fourth;
    ogl_frame_field<std::uint32_t>(object, 0x68) = c;
    const auto f = sixth;
    ogl_frame_field<std::uint32_t>(object, 0x6C) = d;
    const auto e = fifth;
    ogl_frame_field<std::uint32_t>(object, 0x70) = f;
    ogl_frame_field<std::uint32_t>(object, 0x74) = e;
    return f;
}
}
