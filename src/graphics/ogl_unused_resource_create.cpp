#include "../platform/msvc_alias.h"
#include "ogl_unused_resource_create.h"

namespace nr::graphics {

char ogl_unused_resource_name_10071f80[] = "**unused**";

namespace {

struct Scratch {
    std::uint32_t external;
    std::uint32_t internal;
    std::uint32_t height;
    void* allocation;
    std::uint32_t width;
    char name[256];
};
NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 0x114), "");
NR_ASSERT_LAYOUT_32((offsetof(Scratch, allocation) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(Scratch, name) == 20), "");

std::uint32_t __cdecl map_format(std::uint32_t a, std::uint32_t b, std::uint32_t* c, std::uint32_t* d) {
    return map_ogl_named_resource_format_1002efe0(a, static_cast<std::uint8_t>(b), c, d);
}

}

// rend_ogl.dll 1002EA00, 352 bytes.
__declspec(noinline) std::uint32_t __cdecl create_ogl_unused_resource_1002ea00(std::int32_t width, std::int32_t height, void** output, std::uint32_t option) {
    *output = nullptr;
    Scratch scratch;
    scratch.external = 0;
    scratch.internal = 0;
    scratch.width = 0;
    scratch.height = 0;
    if (map_format((static_cast<std::uint8_t>(option) != 0) + 6, option, &scratch.internal, &scratch.external) != 1) return 0;
    if (probe_ogl_named_resource_shape_1002ef00(width, height, scratch.internal, scratch.external,
            &scratch.width, &scratch.height) != 1) return 0;
    ogl_strncpy_10059c00(scratch.name, ogl_unused_resource_name_10071f80, 256);
    if (ogl_mem_allocate_10057d0e(&scratch.allocation, 0x11e) == 0) return 0;
    auto* object = ogl_frame_field<void*>(&scratch.allocation, 0);
    if (object == nullptr) return 0;
    ogl_frame_field<void*>(object, 0) = ogl_named_resource_table_10065550;
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066db0;
    ogl_frame_field<std::uint32_t>(object, 8) = 1;
    ogl_frame_field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    ogl_strncpy_10059c00(reinterpret_cast<char*>(object) + 12, scratch.name, 256);
    ogl_frame_field<std::uint8_t>(object, 0x110) = static_cast<std::uint8_t>(option);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x111) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x115) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x119) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x11a) = 0;
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066d90;
    ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066d84;
    if (create_ogl_empty_resource_1002fe80(object, nullptr, width, height) == 1) {
        *output = object;
        return 1;
    }
    using Release = void (__thiscall*)(void*);
    reinterpret_cast<Release>(ogl_frame_field<void*>(ogl_frame_field<void*>(object, 0), 4))(object);
    return 0;
}

// rend_ogl.dll 1002E9E0, 31 bytes. The receiver is unused and all four stack words retain their ABI.
std::uint32_t __fastcall create_ogl_unused_resource_interface_1002e9e0(void*, void*, std::int32_t width, std::int32_t height, void** output, std::uint32_t option) {
    return create_ogl_unused_resource_1002ea00(width, height, output, option);
}

// rend_ogl.dll 1002E9B0, 46 bytes.
std::uint32_t __fastcall acquire_ogl_resource_interface_1002e9b0(OglRendererStorage* renderer, void*, void** output, void* incoming) {
    auto* resource = acquire_ogl_named_resource_1002eb90(incoming, 0);
    *output = resource;
    initialize_ogl_draw_state_100133b0(renderer);
    return ogl_frame_field<void*>(output, 0) != nullptr;
}

}
