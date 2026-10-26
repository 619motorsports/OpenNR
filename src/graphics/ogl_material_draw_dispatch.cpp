#include "ogl_material_draw.h"
#include <Windows.h>
#include <GL/gl.h>
#include <intrin.h>
namespace nr::graphics {
// rend_ogl.dll 10046180..10046387. Keep the cached offset and later original-home reads.
__declspec(noinline) void __cdecl flush_ogl_material_queue_10046180(std::uint32_t) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto enabled = ogl_frame_field<std::uint8_t>(ogl_material_draw_view_10072400, 0);
    ogl_frame_field<Word>(ogl_material_draw_view_1017a748, 0) = 0;
    bool use_multitexture = false;
    if (enabled) {
        const Word renderer = reinterpret_cast<const volatile Word&>(ogl_renderer_interface_10079e64);
        if (ogl_frame_field<std::uint8_t>(reinterpret_cast<void*>(renderer), 0x49) &&
            ogl_frame_field<std::uint8_t>(reinterpret_cast<void*>(renderer), 0x48)) {
            use_multitexture = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x7f) != 0;
        }
    }
    const auto units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
    if (units > 1 && select) {
        const Word first = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
        ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
        select(first);
        select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
    }
    Word node = ogl_frame_field<Word>(ogl_material_draw_view_1017a754, 0);
    bool active = false;
    if (node) {
        Word pass = *home;
        const Word offset = pass * 28u;
        bool first_node = true;
        do {
            if (!first_node) pass = *home;
            first_node = false;
            const Word chain = ogl_frame_field<Word>(reinterpret_cast<void*>(node), 0x38);
            const Word material = ogl_frame_field<Word>(reinterpret_cast<void*>(chain), 0);
            const Word record = ogl_frame_field<Word>(reinterpret_cast<void*>(material), 0x5c);
            const Word kind = ogl_frame_field<Word>(reinterpret_cast<void*>(record + offset), 0x28);
            const Word group = record + offset + 0x24u;
            const bool effect = kind == 2u;
            bool skip = false;
            if (use_multitexture) {
                if (effect) {
                    const Word index = ogl_frame_field<Word>(reinterpret_cast<void*>(group), 0x10);
                    if (ogl_frame_field<Word>(reinterpret_cast<void*>(material + index * 4u), 0x38) == 0) {
                        skip = true;
                    } else {
                        if (!active) {
                            begin_ogl_material_multitexture_1004a470(ogl_material_draw_view_1016fac0,
                                ogl_material_draw_view_10179e48, ogl_material_draw_view_101726d0,
                                ogl_material_draw_view_10172cd0);
                            select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
                            active = true;
                        }
                        const Word mode = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x7f);
                        if (mode == 6u) {
                            const auto count = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                            const Word last = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x3f);
                            if (count > 1 && select) {
                                const Word base = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = last;
                                select(base + last);
                            }
                        } else {
                            const auto count = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                            if (count > 1 && select) {
                                const Word base = ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x27);
                                ogl_frame_field<Word>(ogl_capabilities_10075d60, 0x0c) = 0;
                                select(base);
                            }
                        }
                    }
                } else if (active) {
                    end_ogl_material_multitexture_1004a7a0(pass);
                    active = false;
                }
            }
            if (!skip) {
                const Word texture_index = ogl_frame_field<Word>(reinterpret_cast<void*>(node), 0x8c);
                const Word texture = ogl_frame_field<Word>(ogl_material_draw_view_1016d9d0, texture_index * 4u);
                glBindTexture(0x0de1, texture);
                if (!effect || use_multitexture) {
                    const Word current_pass = *home;
                    const Word current_chain = ogl_frame_field<Word>(reinterpret_cast<void*>(node), 0x38);
                    if (effect) submit_ogl_effect_material_chain_10048a00(reinterpret_cast<void*>(current_chain), current_pass);
                    else submit_ogl_material_chain_10046390(reinterpret_cast<void*>(current_chain), current_pass);
                }
                select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
            }
            ogl_frame_field<Word>(reinterpret_cast<void*>(node), 0x3c) = 0;
            ogl_frame_field<Word>(reinterpret_cast<void*>(node), 0x38) = 0;
            node = ogl_frame_field<Word>(reinterpret_cast<void*>(node), 0x40);
        } while (node);
        if (active) end_ogl_material_multitexture_1004a7a0(*home);
    }
    const Word pending = ogl_frame_field<Word>(ogl_material_draw_view_1017a74c, 0);
    ogl_frame_field<Word>(ogl_material_draw_view_1017a754, 0) = 0;
    if (pending) {
        const Word current_pass = *home;
        submit_ogl_material_chain_10046390(reinterpret_cast<void*>(pending), current_pass);
        ogl_frame_field<Word>(ogl_material_draw_view_1017a74c, 0) = 0;
        ogl_frame_field<Word>(ogl_material_draw_view_1017a750, 0) = 0;
    }
}
// 1004A3F0..1004A46F. No public local homes escape this setup entry.
void __cdecl reset_ogl_material_arrays_1004a3f0() {
    glDisableClientState(0x8076);
    auto volatile enable_client = glEnableClientState;
    enable_client(0x8074);
    enable_client(0x8075);
    glVertexPointer(4, GL_FLOAT, 16, ogl_material_draw_view_1016fac0);
    glNormalPointer(GL_FLOAT, 12, ogl_material_draw_view_101738e0);
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        auto select = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2f);
        if (select) select(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27));
    }
    enable_client(0x8078);
    glTexCoordPointer(2, GL_FLOAT, 8, ogl_material_draw_view_10179e48);
}
}
