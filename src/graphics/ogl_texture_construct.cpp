#include "ogl_texture_create.h"

namespace nr::graphics {
// rend_ogl.dll 10036CD0, 189 bytes.
void* __fastcall initialize_ogl_texture_object_10036cd0(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 1;
    ogl_frame_field<void**>(object, 8) = ogl_pool_table_1006597c;
    for (std::size_t offset = 0x0C; offset <= 0x24; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x30) = 2;
    ogl_frame_field<void**>(object, 0x2C) = ogl_pool_table_10065ef4;
    ogl_frame_field<void**>(object, 0x34) = ogl_white_table_10065ecc;
    for (std::size_t offset = 0x38; offset <= 0x60; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    for (std::size_t offset = 0x78; offset <= 0x80; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x84) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x86) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x87) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x88) = 1;
    ogl_frame_field<std::uint8_t>(object, 0x89) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x8C) = 0xFFFFFFFFu;
    ogl_frame_field<std::uint32_t>(object, 0xB8) = 0;
    ogl_frame_field<std::uint8_t>(object, 0xBC) = 0;
    ogl_frame_field<void**>(object, 0) = ogl_white_table_10065e88;
    ogl_frame_field<void**>(object, 8) = ogl_white_table_10065e7c;
    ogl_frame_field<void**>(object, 0x2C) = ogl_white_table_10065e78;
    ogl_frame_field<void**>(object, 0x34) = ogl_white_table_10065e50;
    return object;
}
}
