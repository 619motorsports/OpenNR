#include "ogl_first_context.h"

namespace nr::graphics {
// rend_ogl.dll 10006F80, 175 bytes.
void __fastcall initialize_ogl_alpha_texture_10006f80(OglRendererStorage* renderer) {
    auto name = reinterpret_cast<GLuint*>(renderer->bytes + 0x5B);
    ogl_frame_field<GLuint>(renderer, 0x5B) = 0;
    glGenTextures(1, name);
    const auto texture = ogl_frame_field<GLuint>(renderer, 0x5B);
    if (!texture) return;
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, 0x2900);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, 0x2900);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_ALPHA, 128, 128, 0, GL_ALPHA, GL_UNSIGNED_BYTE, ogl_alpha_pixels_1006a4d0);
}

// rend_ogl.dll 10013760, 308 bytes. A failed texture request retains the native allocation leak.
void __fastcall initialize_ogl_noise_texture_10013760(OglRendererStorage* renderer) {
    ogl_frame_field<GLuint>(renderer, 0x5F) = 0;
    void* pixels = renderer;
    if (!ogl_mem_allocate_10057d0e(&pixels, 0x10000) || !pixels) return;
    for (std::int32_t i = 0; i < 0x10000; ++i) {
        std::uint32_t sample;
        __asm {
            PUSH 0
            CALL normal_ogl_random_10059470
            FMUL QWORD PTR [ogl_initial_math_10065e48]
            ADD ESP, 4
            CALL truncate_ogl_x87_10059614
            MOV sample, EAX
        }
        static_cast<volatile std::uint8_t*>(pixels)[i] = static_cast<std::uint8_t>(sample);
    }
    glGenTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x5F));
    const auto texture = ogl_frame_field<GLuint>(renderer, 0x5F);
    if (!texture) return;
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glTexParameterf(GL_TEXTURE_2D, 0x8066, 1.0f);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_LUMINANCE, 256, 256, 0, GL_LUMINANCE, GL_UNSIGNED_BYTE, pixels);
    ogl_mem_free_10057d08(pixels);
    consume_ogl_error_100143b3(ogl_initial_text_10070e18, 0x66A, 1);
}

// rend_ogl.dll 100138C0, 551 bytes. The resource allocation is exactly 189 bytes.
void __fastcall initialize_ogl_white_texture_100138c0(OglRendererStorage* renderer) {
    ogl_frame_field<GLuint>(renderer, 0x63) = 0;
    void* allocation;
    if (!ogl_mem_allocate_10057d0e(&allocation, 1) || !allocation) return;
    *static_cast<volatile std::uint8_t*>(allocation) = 0xFF;
    glGenTextures(1, reinterpret_cast<GLuint*>(renderer->bytes + 0x63));
    const auto texture = ogl_frame_field<GLuint>(renderer, 0x63);
    if (!texture) return;
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glTexParameterf(GL_TEXTURE_2D, 0x8066, 1.0f);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_LUMINANCE, 1, 1, 0, GL_LUMINANCE, GL_UNSIGNED_BYTE, allocation);
    ogl_mem_free_10057d08(allocation);
    if (ogl_mem_allocate_10057d0e(&allocation, 0xBD) && allocation) {
        auto resource = static_cast<OglWhiteTextureStorage*>(allocation);
        ogl_frame_field<std::uint32_t>(resource, 4) = 1;
        ogl_frame_field<void**>(resource, 0) = ogl_pool_table_100658bc;
        ogl_frame_field<void**>(resource, 8) = ogl_pool_table_1006597c;
        ogl_frame_field<std::uint32_t>(resource, 0x0C) = 0;
        initialize_ogl_pool_state_10015920(reinterpret_cast<OglPoolInitialState*>(resource->bytes + 0x10));
        const auto current_texture = ogl_frame_field<GLuint>(renderer, 0x63);
        ogl_frame_field<std::uint32_t>(resource, 0x30) = 2;
        ogl_frame_field<void**>(resource, 0x2C) = ogl_pool_table_10065ef4;
        ogl_frame_field<void**>(resource, 0x34) = ogl_white_table_10065ecc;
        for (std::size_t offset = 0x38; offset <= 0x60; offset += 4)
            ogl_frame_field<std::uint32_t>(resource, offset) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x78) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x7C) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x80) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0x84) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0x86) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0x87) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0x88) = 1;
        ogl_frame_field<std::uint8_t>(resource, 0x89) = 0;
        ogl_frame_field<std::uint32_t>(resource, 0x8C) = 0xFFFFFFFFu;
        ogl_frame_field<std::uint32_t>(resource, 0xB8) = 0;
        ogl_frame_field<std::uint8_t>(resource, 0xBC) = 0;
        ogl_frame_field<void**>(resource, 0) = ogl_white_table_10065e88;
        ogl_frame_field<void**>(resource, 8) = ogl_white_table_10065e7c;
        ogl_frame_field<void**>(resource, 0x2C) = ogl_white_table_10065e78;
        ogl_frame_field<void**>(resource, 0x34) = ogl_white_table_10065e50;
        std::uint32_t index = 0;
        while (index < 0x800 && ogl_texture_names_1016d9d0[index]) ++index;
        if (index == 0x800) index = 0xFFFFFFFFu;
        ogl_frame_field<std::uint32_t>(resource, 0x8C) = index;
        const auto slot = reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u;
        *reinterpret_cast<volatile std::uint32_t*>(slot) = current_texture;
        ogl_frame_field<std::uint8_t>(resource, 0x89) = 1;
        ogl_frame_field<OglWhiteTextureStorage*>(renderer, 0x67) = resource;
    } else {
        ogl_frame_field<void*>(renderer, 0x67) = nullptr;
    }
    consume_ogl_error_100143b3(ogl_initial_text_10070e60, 0x6D5, 1);
}
}
