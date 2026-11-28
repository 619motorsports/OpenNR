#include "ogl_configuration_warmup.h"
#include "ogl_configuration_callback.h"
#include "ogl_configuration_construct.h"
#include "ogl_white_resource.h"
#include "ogl_texture_upload.h"

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 100147F4..10014859, 102 bytes. Table 100659F8 + 38h, cell 10065A30.
std::uint32_t __fastcall configure_ogl_window_100147f4(void* owner, void*,
    std::uint32_t volatile mode_home, HWND volatile window_home,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t volatile window_message_home, std::uint32_t volatile option_home) {
    ogl_frame_field<std::uint8_t>(owner, 0x7C) = *reinterpret_cast<const volatile std::uint8_t*>(&mode_home);
    ogl_frame_field<std::uint8_t>(owner, 0x7B) = *reinterpret_cast<const volatile std::uint8_t*>(&option_home);
    ogl_frame_field<std::uint8_t>(owner, 0x7D) = *reinterpret_cast<const volatile std::uint8_t*>(&window_message_home);
    const auto published_window = window_home;
    ogl_configuration_window_10079e8c = published_window;
    // The late full-word read can observe the preceding aliased byte stores.
    if ((mode_home & 0xFFu) == 0)
        return reinterpret_cast<std::uint32_t>(published_window);
    if (ogl_frame_field<std::uint8_t>(owner, 0x7D) != 0)
        return static_cast<std::uint32_t>(SendMessageA(window_home, 0xD88, 0,
            reinterpret_cast<LPARAM>(ogl_configuration_callback_1001486f)));
    // The native XOR EAX,EAX precedes the actual empty callback, which leaves EAX intact.
    ogl_configuration_callback_1001486f();
    return 0;
}

// rend_ogl.dll 1001485A..1001486E. The renderer receiver is intentionally unused.
void __fastcall warm_ogl_renderer_textures_1001485a(void*) {
    warm_ogl_cached_textures_1001c380(ogl_configuration_10079ed0);
}

// rend_ogl.dll 1001C380..1001C4BC. Capture each successor before invoking GL callbacks.
void __fastcall warm_ogl_cached_textures_1001c380(void* owner) {
    setup_ogl_benchmark_state_1001cb40(owner);
    auto* root = ogl_texture_cache_1016f9f4.end.left;
    void* node;
    if (root) node = leftmost_ogl_node_10011cc0(root);
    else end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, &node);
    if (node != &ogl_texture_cache_1016f9f4.end) {
        auto vertex = &glVertex2i;
        auto coordinate = &glTexCoord2f;
        do {
            auto* current = node;
            const auto right = ogl_frame_field<void*>(current, 0xC);
            if (right) node = leftmost_ogl_node_10011cc0(right);
            else {
                auto* parent = ogl_frame_field<void*>(current, 4);
                auto* child = current;
                if (child == ogl_frame_field<void*>(parent, 0xC)) {
                    do {
                        child = parent;
                        parent = ogl_frame_field<void*>(child, 4);
                    } while (child == ogl_frame_field<void*>(parent, 0xC));
                }
                node = parent;
            }
            auto* texture = ogl_frame_field<void*>(current, 0x18);
            if (ogl_frame_field<std::uint8_t>(texture, 0x86) != 0 &&
                ogl_frame_field<std::int32_t>(texture, 0x78) > 0) {
                const auto index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
                const auto name = *reinterpret_cast<const volatile GLuint*>(
                    reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
                glBindTexture(GL_TEXTURE_2D, name);
                float coordinate_value = 0.05f;
                std::uint16_t status;
                do {
                    glBegin(GL_POLYGON);
                    coordinate(0, 0); vertex(0, 0);
                    const auto captured = coordinate_value;
                    coordinate(0, captured); vertex(16, 0);
                    coordinate(captured, captured); vertex(16, 16);
                    coordinate(captured, 0); vertex(0, 16);
                    glEnd();
                    // Compare the extended sum after the separate rounded float store.
                    __asm {
                        fld dword ptr coordinate_value
                        fadd dword ptr [ogl_warmup_step_100661a4]
                        fst dword ptr coordinate_value
                        fcomp dword ptr [ogl_upload_one_100653d0]
                        fnstsw ax
                        mov status, ax
                    }
                } while ((status & 0x4500) == 0x100);
            }
        } while (node != &ogl_texture_cache_1016f9f4.end);
    }
    restore_ogl_benchmark_matrices_1001cc80();
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(
        *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64)));
}
}
#pragma optimize("", on)
