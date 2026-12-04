#include "ogl_first_context.h"

namespace nr::graphics {

char ogl_extension_empty_10075de4[1]{};

// rend_ogl.dll 1000AA40, 1,957 bytes. Storage extent remains unresolved.
void __fastcall probe_ogl_capabilities_1000aa40(void* capabilities) {
    ogl_frame_field<std::int32_t>(capabilities, 0x19) = 1;
    ogl_frame_field<std::int32_t>(capabilities, 0x1D) = 1;
    ogl_frame_field<std::uint8_t>(capabilities, 0x10) = 1;
    ogl_frame_field<std::uint8_t>(capabilities, 0x11) = 1;
    ogl_frame_field<PROC>(capabilities, 0x2B) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x2F) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x33) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x37) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x3B) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x47) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x4B) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x4F) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x53) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x57) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x5B) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x5F) = nullptr;
    ogl_frame_field<PROC>(capabilities, 0x63) = nullptr;
    ogl_frame_field<std::uint8_t>(capabilities, 0x67) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x68) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x69) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x6A) = 0;
    ogl_frame_field<decltype(&ogl_empty_two_words_10005c80)>(capabilities, 0x6B) = &ogl_empty_two_words_10005c80;
    ogl_frame_field<decltype(&ogl_shared_exit_callback_10057a30)>(capabilities, 0x6F) = &ogl_shared_exit_callback_10057a30;
    ogl_frame_field<std::uint8_t>(capabilities, 0x12) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x13) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x14) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x21) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x22) = 0;
    ogl_frame_field<std::int32_t>(capabilities, 0x23) = 0;
    ogl_frame_field<std::uint32_t>(capabilities, 0x7B) = 0x3F800000;
    ogl_frame_field<PROC>(capabilities, 4) = nullptr;
    ogl_frame_field<PROC>(capabilities, 8) = nullptr;
    ogl_frame_field<GLenum>(capabilities, 0x15) = 0x2900;
    ogl_frame_field<std::int32_t>(capabilities, 0x7F) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x83) = 0;
    ogl_frame_field<std::int32_t>(capabilities, 0x0C) = 0;
    ogl_frame_field<std::int32_t>(capabilities, 0x3F) = -1;
    ogl_frame_field<std::int32_t>(capabilities, 0x43) = -1;
    const auto vendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
    if (vendor && (find_ogl_substring_10059d00(vendor, ogl_initial_text_1006e5a0) ||
        find_ogl_substring_10059d00(vendor, ogl_initial_text_1006e5ac) ||
        find_ogl_substring_10059d00(vendor, ogl_initial_text_1006e5b8))) {
        ogl_frame_field<std::uint8_t>(capabilities, 0x10) = 0;
        ogl_frame_field<std::uint8_t>(capabilities, 0x11) = 0;
    }
    const auto renderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    if (renderer) {
        if (find_ogl_substring_10059d00(renderer, ogl_initial_text_1006e5c4) ||
            find_ogl_substring_10059d00(renderer, ogl_initial_text_1006e5cc) ||
            find_ogl_substring_10059d00(renderer, ogl_initial_text_1006e5d4))
            ogl_frame_field<std::uint8_t>(capabilities, 0x13) = 1;
        else if (find_ogl_substring_10059d00(renderer, ogl_initial_text_1006e5dc) ||
            find_ogl_substring_10059d00(renderer, ogl_initial_text_1006e5e4) ||
            find_ogl_substring_10059d00(renderer, ogl_initial_text_1006e5ec))
            ogl_frame_field<std::uint8_t>(capabilities, 0x12) = 1;
    }
    const auto extensions = reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS));
    if (!extensions) return;
    const char* wgl_extensions = ogl_extension_empty_10075de4;
    using ExtensionString = const char* (__stdcall*)();
    const auto get_extensions = reinterpret_cast<ExtensionString>(wglGetProcAddress(ogl_initial_text_1006e5f4));
    ogl_frame_field<ExtensionString>(capabilities, 0x73) = get_extensions;
    if (get_extensions) wgl_extensions = get_extensions();
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e610))
        ogl_frame_field<std::uint8_t>(capabilities, 0x67) = 1;
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e61c))
        ogl_frame_field<std::uint8_t>(capabilities, 0x68) = 1;
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e628))
        ogl_frame_field<GLenum>(capabilities, 0x15) = 0x812F;
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e644)) {
        const auto lock = wglGetProcAddress(ogl_initial_text_1006e664);
        ogl_frame_field<PROC>(capabilities, 0x6B) = lock;
        const auto unlock = wglGetProcAddress(ogl_initial_text_1006e674);
        const auto current_lock = ogl_frame_field<PROC>(capabilities, 0x6B);
        ogl_frame_field<PROC>(capabilities, 0x6F) = unlock;
        if (!current_lock || !unlock) {
            ogl_frame_field<decltype(&ogl_empty_two_words_10005c80)>(capabilities, 0x6B) = &ogl_empty_two_words_10005c80;
            ogl_frame_field<decltype(&ogl_shared_exit_callback_10057a30)>(capabilities, 0x6F) = &ogl_shared_exit_callback_10057a30;
        }
    }
    if (ogl_frame_field<std::int32_t>(capabilities, 0x19) < 2) {
        if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e688))
            load_ogl_multitexture_1000b1f0(capabilities, nullptr, ogl_initial_text_1006e6d0,
                ogl_initial_text_1006e6b4, ogl_initial_text_1006e69c, 0x84E2, 0x84C0);
        if (ogl_frame_field<std::int32_t>(capabilities, 0x19) < 2) {
            if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e6e4))
                load_ogl_multitexture_1000b1f0(capabilities, nullptr, ogl_initial_text_1006e72c,
                    ogl_initial_text_1006e710, ogl_initial_text_1006e6f8, 0x83C3, 0x83C6);
            if (ogl_frame_field<std::int32_t>(capabilities, 0x19) < 2 &&
                has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e740))
                load_ogl_multitexture_1000b1f0(capabilities, nullptr, ogl_initial_text_1006e78c,
                    ogl_initial_text_1006e770, ogl_initial_text_1006e758, 0x835E, 0x835F);
        }
    }
    const auto units = ogl_frame_field<std::int32_t>(capabilities, 0x19);
    ogl_frame_field<std::int32_t>(capabilities, 0x1D) = units;
    if (units > 4) ogl_frame_field<std::int32_t>(capabilities, 0x19) = 4;
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e7a0) ||
        has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e7b8))
        ogl_frame_field<std::uint8_t>(capabilities, 0x21) = 1;
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e7d0) &&
        has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e7e8)) {
        ogl_frame_field<std::uint8_t>(capabilities, 0x22) = 1;
        GLint format;
        glTexImage2D(0x8064, 0, 0x86DC, 256, 256, 0, 0x86DC, GL_UNSIGNED_BYTE, nullptr);
        glGetTexLevelParameteriv(0x8064, 0, 0x1003, &format);
        if (!consume_ogl_error_100143b3(ogl_initial_text_1006e800, 0xEE, 0) && format)
            ogl_frame_field<std::int32_t>(capabilities, 0x7F) = 5;
        else {
            glTexImage2D(0x8064, 0, 0x86F6, 256, 256, 0, 0x86F6, GL_UNSIGNED_BYTE, nullptr);
            glGetTexLevelParameteriv(0x8064, 0, 0x1003, &format);
            if (!consume_ogl_error_100143b3(ogl_initial_text_1006e848, 0xFA, 0) && format)
                ogl_frame_field<std::int32_t>(capabilities, 0x7F) = 4;
        }
    }
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e88c))
        ogl_frame_field<std::uint8_t>(capabilities, 0x14) = 1;
    if (ogl_frame_field<std::uint8_t>(capabilities, 0x14) &&
        has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e8a8)) {
        ogl_frame_field<std::uint8_t>(capabilities, 0x22) = 1;
        GLint format;
        glTexImage2D(0x8064, 0, 0x8779, 256, 256, 0, 0x8779, GL_UNSIGNED_BYTE, nullptr);
        glGetTexLevelParameteriv(0x8064, 0, 0x1003, &format);
        if (!consume_ogl_error_100143b3(ogl_initial_text_1006e8c0, 0x125, 0) && format)
            ogl_frame_field<std::int32_t>(capabilities, 0x7F) = 6;
        const auto bump_parameter = wglGetProcAddress(ogl_initial_text_1006e904);
        ogl_frame_field<PROC>(capabilities, 0x37) = bump_parameter;
        using GetBump = void (__stdcall*)(GLenum, GLint*);
        const auto get_bump = reinterpret_cast<GetBump>(wglGetProcAddress(ogl_initial_text_1006e91c));
        ogl_frame_field<GetBump>(capabilities, 0x3B) = get_bump;
        if (get_bump) {
            GLint count = 0;
            GLint bump_units[1024];
            get_bump(0x8777, &count);
            const auto current_get_bump = ogl_frame_field<GetBump>(capabilities, 0x3B);
            current_get_bump(0x8778, bump_units);
            ogl_frame_field<std::int32_t>(capabilities, 0x3F) = -1;
            ogl_frame_field<std::int32_t>(capabilities, 0x43) = -1;
            if (count > 0) {
                const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(bump_units[0]) - 0x84C0u);
                ogl_frame_field<std::int32_t>(capabilities, 0x3F) = index;
                ogl_frame_field<std::int32_t>(capabilities, 0x43) = index <= 0;
            }
            if (ogl_frame_field<std::int32_t>(capabilities, 0x3F) == 2 &&
                ogl_frame_field<std::int32_t>(capabilities, 0x1D) == 3) {
                ogl_frame_field<std::uint8_t>(capabilities, 0x22) = 0;
                ogl_frame_field<std::int32_t>(capabilities, 0x7F) = 0;
            }
        }
    }
    if (ogl_frame_field<std::uint8_t>(capabilities, 0x21)) {
        if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e938) &&
            has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e954)) {
            if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e96c))
                ogl_frame_field<std::int32_t>(capabilities, 0x23) = 0x200;
            else {
                has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e984);
                ogl_frame_field<std::int32_t>(capabilities, 0x23) = 0x101;
            }
        } else if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e99c))
            ogl_frame_field<std::int32_t>(capabilities, 0x23) = 0x104;
        else if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e9b4))
            ogl_frame_field<std::int32_t>(capabilities, 0x23) = 0x103;
        if (ogl_frame_field<std::int32_t>(capabilities, 0x23) < 0x200 &&
            has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e9cc))
            ogl_frame_field<std::int32_t>(capabilities, 0x23) = 0x200;
    }
    const auto add = has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006e9e4);
    ogl_frame_field<std::uint8_t>(capabilities, 0x83) = add;
    if (add) {
        if (wgl_extensions) {
            const auto supported = has_ogl_extension_1000b2d0(wgl_extensions, ogl_initial_text_1006e9fc) &&
                has_ogl_extension_1000b2d0(wgl_extensions, ogl_initial_text_1006ea0c) &&
                has_ogl_extension_1000b2d0(wgl_extensions, ogl_initial_text_1006ea24);
            ogl_frame_field<std::uint8_t>(capabilities, 0x83) = supported;
        }
        if (!ogl_frame_field<std::uint8_t>(capabilities, 0x83)) {
            has_ogl_extension_1000b2d0(wgl_extensions, ogl_initial_text_1006eaec);
            has_ogl_extension_1000b2d0(wgl_extensions, ogl_initial_text_1006eafc);
            has_ogl_extension_1000b2d0(wgl_extensions, ogl_initial_text_1006eb14);
        } else {
            ogl_frame_field<PROC>(capabilities, 0x47) = wglGetProcAddress(ogl_initial_text_1006ea3c);
            ogl_frame_field<PROC>(capabilities, 0x4B) = wglGetProcAddress(ogl_initial_text_1006ea54);
            ogl_frame_field<PROC>(capabilities, 0x4F) = wglGetProcAddress(ogl_initial_text_1006ea68);
            ogl_frame_field<PROC>(capabilities, 0x53) = wglGetProcAddress(ogl_initial_text_1006ea7c);
            ogl_frame_field<PROC>(capabilities, 0x57) = wglGetProcAddress(ogl_initial_text_1006ea90);
            ogl_frame_field<PROC>(capabilities, 0x5B) = wglGetProcAddress(ogl_initial_text_1006eaa8);
            ogl_frame_field<PROC>(capabilities, 0x5F) = wglGetProcAddress(ogl_initial_text_1006eac0);
            const auto bind_image = wglGetProcAddress(ogl_initial_text_1006ead8);
            ogl_frame_field<PROC>(capabilities, 0x63) = bind_image;
            const auto supported = ogl_frame_field<PROC>(capabilities, 0x47) &&
                ogl_frame_field<PROC>(capabilities, 0x4B) && ogl_frame_field<PROC>(capabilities, 0x4F) &&
                ogl_frame_field<PROC>(capabilities, 0x53) && ogl_frame_field<PROC>(capabilities, 0x57) &&
                ogl_frame_field<PROC>(capabilities, 0x5B) && ogl_frame_field<PROC>(capabilities, 0x5F) && bind_image;
            ogl_frame_field<std::uint8_t>(capabilities, 0x83) = supported;
        }
    }
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006eb2c))
        glGetFloatv(0x84FF, reinterpret_cast<GLfloat*>(reinterpret_cast<std::uintptr_t>(capabilities) + 0x7B));
    ogl_frame_field<std::uint8_t>(capabilities, 0x69) = 0;
    ogl_frame_field<std::uint8_t>(capabilities, 0x6A) = 0;
    if (has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006eb50) &&
        has_ogl_extension_1000b2d0(extensions, ogl_initial_text_1006eb6c)) {
        const auto upload = wglGetProcAddress(ogl_initial_text_1006eb8c);
        ogl_frame_field<PROC>(capabilities, 4) = upload;
        const auto download = wglGetProcAddress(ogl_initial_text_1006eba8);
        ogl_frame_field<PROC>(capabilities, 8) = download;
        if (ogl_frame_field<PROC>(capabilities, 4) && download) {
            ogl_frame_field<std::uint8_t>(capabilities, 0x69) = 1;
            ogl_frame_field<std::uint8_t>(capabilities, 0x6A) = 1;
        }
    }
    if (!ogl_frame_field<std::uint8_t>(capabilities, 0x69) && !ogl_frame_field<std::uint8_t>(capabilities, 0x6A)) {
        ogl_frame_field<PROC>(capabilities, 4) = nullptr;
        ogl_frame_field<PROC>(capabilities, 8) = nullptr;
    }
}
}
