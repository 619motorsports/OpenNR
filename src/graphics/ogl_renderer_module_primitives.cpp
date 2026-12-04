#include "ogl_renderer_module.h"

namespace nr::graphics {

// rend_ogl.dll 10015920..10015938.
void __fastcall initialize_ogl_pool_state_10015920(OglPoolInitialState* state) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(state);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uint8_t*>(state) + 24) = 0;
}

// rend_ogl.dll 10015B20..10015B36.
std::uint32_t __fastcall ready_ogl_renderer_10015b20(const OglRendererStorage* renderer) {
    return ogl_module_field<HMODULE>(renderer, 0x53) && ogl_module_field<HMODULE>(renderer, 0x57);
}

// rend_ogl.dll 100060A0..100060C4.
bool __cdecl release_ogl_object_100060a0(void* object) {
    if (!object) return true;
    const auto references = ogl_module_field<std::uint32_t>(object, 4) - 1;
    ogl_module_store(object, 4, references);
    if (static_cast<std::int32_t>(references) <= 0) {
        using Delete = void* (__thiscall*)(void*, std::uint32_t);
        auto* table = ogl_module_field<void**>(object, 0);
        reinterpret_cast<Delete>(table[1])(object, 1);
        return true;
    }
    return false;
}

}
