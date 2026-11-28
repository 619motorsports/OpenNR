#include "ogl_renderer_module.h"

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
