#include "ogl_renderer_frame_slots.h"
#include "ogl_framebuffer.h"
#include "ogl_first_context.h"
#include "ogl_resource_hierarchy.h"
#include <GL/gl.h>
#include "ogl_renderer_module.h"

// === src/graphics/ogl_renderer_frame_slots.cpp ===
namespace nr::graphics {
namespace {

// The texture-selection message has its own path string at 10070DD0.
char select_texture_path_10070dd0[] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\oglrend.cpp";

// 1001436B and 1001438F call slot 3 through the secondary view.
void dispatch_pass(void* pass) {
    auto* const view = static_cast<std::uint8_t*>(pass) + 4;
    using Method = void (__thiscall*)(void*);
    reinterpret_cast<Method>(ogl_frame_field<void**>(view, 0)[3])(view);
}

} // namespace

// 10014344 calls 100528E0 to drop the matching resource and rebuild the hierarchy.
void __fastcall ogl_frame_10014344(OglRendererStorage*, void*, void* owner, void* resource) {
    auto* const payload = resource ? static_cast<std::uint8_t*>(resource) - 0xC : nullptr;
    auto* const list = static_cast<std::uint8_t*>(owner) + 0x2BF56;
    for (auto* node = ogl_frame_field<void*>(list, 4); node != list;
         node = ogl_frame_field<void*>(node, 4)) {
        if (ogl_frame_field<void*>(node, 8) != payload) continue;
        auto& count = ogl_frame_field<std::uint32_t>(list, 8);
        if (count != 0) {
            auto* const previous = ogl_frame_field<void*>(node, 0);
            auto* const next = ogl_frame_field<void*>(node, 4);
            ogl_frame_field<void*>(node, 4) = nullptr;
            ogl_frame_field<void*>(previous, 4) = next;
            ogl_frame_field<void*>(next, 0) = previous;
            ogl_frame_field<void*>(node, 0) = nullptr;
            ogl_mem_free_10057d08(node);
            count = count - 1;
        }
        release_ogl_object_100060a0(payload);
        rebuild_ogl_resource_hierarchy_10053680(owner);
        return;
    }
}

void __fastcall ogl_frame_1001436b(OglRendererStorage*, void*, void* pass) {
    dispatch_pass(pass);
}

void __fastcall ogl_frame_1001438f(OglRendererStorage*, void*, void* pass) {
    dispatch_pass(pass);
}

// 10012E30: clear texture units through slot 96 before selecting the explicit texture.
std::uint32_t __fastcall ogl_frame_10012e30(OglRendererStorage* renderer, void*, const void* texture) {
    using Reset = void (__thiscall*)(OglRendererStorage*);
    const auto* slots = ogl_module_field<void* const*>(renderer, 0);
    reinterpret_cast<Reset>(slots[96])(renderer);
    if (texture == nullptr) {
        glDisable(GL_TEXTURE_2D);
        return 1;
    }
    glEnable(GL_TEXTURE_2D);
    const auto index = ogl_module_field<std::uint32_t>(texture, 0x58);
    glBindTexture(GL_TEXTURE_2D, ogl_texture_names_1016d9d0[index]);
    return consume_ogl_error_100143b3(select_texture_path_10070dd0, 0x438, 1) ? 0u : 1u;
}

// 10014BD4 -> 10015B90, 10014BE9 -> 10015BA0. The second accessor returns only AL.
std::uint32_t __fastcall ogl_frame_10014bd4(OglRendererStorage*) {
    return ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x7f);
}

std::uint8_t __fastcall ogl_frame_10014be9(OglRendererStorage*) {
    return ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x83);
}

// 10015509: copy the binary32 word without an x87 conversion.
void __fastcall ogl_frame_10015509(OglRendererStorage* renderer, void*, std::uint32_t projection_bits) {
    ogl_frame_field<std::uint32_t>(renderer, 0x6F3) = projection_bits;
}

} // namespace nr::graphics

// === src/graphics/ogl_renderer_module_lifetime.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100128D0..10012940.
void __fastcall destroy_ogl_renderer_100128d0(OglRendererStorage* renderer) {
    ogl_module_store(renderer, 0, &ogl_renderer_table_100659f8);
    release_ogl_renderer_child_10014cab(renderer);
    DeleteCriticalSection(&ogl_renderer_lock_10079e70);
    auto module = ogl_module_field<HMODULE>(renderer, 0x53);
    if (module) FreeLibrary(module);
    module = ogl_module_field<HMODULE>(renderer, 0x57);
    if (module) FreeLibrary(module);
    ogl_module_store(renderer, 0x53, HMODULE(nullptr));
    ogl_module_store(renderer, 0x57, HMODULE(nullptr));
    end_ogl_renderer_10014874();
    auto allocation = ogl_module_field<void*>(renderer, 0xBA);
    ogl_renderer_interface_10079e64 = nullptr;
    if (allocation) {
        ogl_mem_free_10057d08(allocation);
        ogl_module_store(renderer, 0xBA, static_cast<void*>(nullptr));
        ogl_module_store(renderer, 0xAE, std::uint32_t(0));
        ogl_module_store(renderer, 0xB2, std::uint32_t(0));
    }
}

// rend_ogl.dll 10015B40..10015B61.
OglRendererStorage* __fastcall delete_ogl_renderer_10015b40(OglRendererStorage* renderer, void*, std::uint8_t flags) {
    destroy_ogl_renderer_100128d0(renderer);
    if ((flags & 1) && renderer) ogl_mem_free_10057d08(renderer);
    return renderer;
}

// rend_ogl.dll 10014CAB..10014D2D.
void __fastcall release_ogl_renderer_child_10014cab(OglRendererStorage* renderer) {
    auto references = ogl_module_field<std::uint32_t>(renderer, 0x6C5);
    if (!references) return;
    ogl_module_store(renderer, 0x6C5, --references);
    if (references) return;
    auto child = ogl_module_field<void*>(renderer, 0x6C1);
    if (!child) return;
    using Delete = void* (__thiscall*)(void*, std::uint32_t);
    auto* table = ogl_module_field<void**>(child, 0);
    reinterpret_cast<Delete>(table[0])(child, 1);
    ogl_module_store(renderer, 0x6C1, static_cast<void*>(nullptr));
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
// rend_ogl.dll 10014874..10014878; the original body is empty.
void __cdecl end_ogl_renderer_10014874() {}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)
