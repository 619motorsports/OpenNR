#include "ogl_texture_upload.h"

namespace nr::graphics {
// rend_ogl.dll 10034EF0, 367 bytes.
std::uint32_t __fastcall choose_ogl_texture_format_10034ef0(void* object, void*, volatile std::uint32_t* internal, volatile std::uint32_t* external, volatile std::uint32_t* components) {
    *internal = 0;
    *external = 0;
    const bool large = ogl_frame_field<std::int32_t>(object, 0x64) >= 4 && ogl_frame_field<std::int32_t>(object, 0x68) >= 4;
    switch (ogl_frame_field<std::uint32_t>(object, 0x70)) {
    case 3: case 6:
        *external = GL_RGB;
        goto alpha_format;
    case 10:
        if (ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x69) && large) {
            *internal = 0x83F1;
            *external = GL_RGBA;
        } else if (ogl_frame_field<std::uint8_t>(object, 0x84)) {
            ogl_frame_field<std::uint32_t>(object, 0x70) = 4;
            *internal = GL_RGBA;
            *external = GL_RGBA;
        } else {
            ogl_frame_field<std::uint32_t>(object, 0x70) = 3;
            *external = GL_RGB;
            *internal = GL_RGB;
        }
        break;
    case 11:
        if (ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x6A) && large) {
            *internal = 0x83F2;
            *external = GL_RGBA;
            break;
        }
        ogl_frame_field<std::uint32_t>(object, 0x70) = 5;
        [[fallthrough]];
    case 4: case 5: case 7:
        *external = GL_RGBA;
    alpha_format:
        *internal = GL_RGB + (ogl_frame_field<std::uint8_t>(object, 0x84) != 0);
        break;
    case 8:
        *internal = GL_LUMINANCE;
        *external = GL_LUMINANCE;
        if (components) *components = 1;
        return 1;
    case 15:
        *external = 0x86F6;
        *internal = 0x86F6;
        break;
    case 16:
        *external = 0x86DC;
        *internal = 0x86DC;
        break;
    case 17:
        *internal = 0x8779;
        *external = 0x8779;
        if (components) *components = 2;
        return 1;
    default:
        if (components) *components = 0;
        return 0;
    }
    if (components) *components = 4;
    return 1;
}
}
