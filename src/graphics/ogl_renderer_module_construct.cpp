#include "ogl_compiled_state.h"

namespace nr::graphics {

// rend_ogl.dll 100126E0..100128CD; untouched fields retain their original allocation contents.
OglRendererStorage* __fastcall construct_ogl_renderer_100126e0(OglRendererStorage* renderer) {
    ogl_module_store(renderer, 0, ogl_renderer_table_10065c18);
    ogl_module_store(renderer, 0x4, &initialize_ogl_defaults_10011ef0);
    ogl_module_store(renderer, 0x8, &initialize_ogl_outputs_10011f10);
    ogl_module_store(renderer, 0xc, &initialize_ogl_outputs_10011f90);
    ogl_module_store(renderer, 0x10, std::uint32_t(0));
    ogl_module_store(renderer, 0x14, 1.0f);
    ogl_module_store(renderer, 0x18, std::uint32_t(0));
    ogl_module_store(renderer, 0x1c, std::uint32_t(0));
    ogl_module_store(renderer, 0x20, 1.0f);
    ogl_module_store(renderer, 0x48, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x49, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x4a, std::uint32_t(0));
    ogl_module_store(renderer, 0x4e, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x4f, std::uint8_t(0));
    ogl_module_store(renderer, 0x50, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x51, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x52, std::uint8_t(0));
    ogl_module_store(renderer, 0x5b, std::uint32_t(0));
    ogl_module_store(renderer, 0x5f, std::uint32_t(0));
    ogl_module_store(renderer, 0x63, std::uint32_t(0));
    ogl_module_store(renderer, 0x67, std::uint32_t(0));
    ogl_module_store(renderer, 0x6b, 1.0f);
    ogl_module_store(renderer, 0x73, 1.0f);
    ogl_module_store(renderer, 0x77, std::uint32_t(0));
    ogl_module_store(renderer, 0x7b, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x7c, std::uint8_t(0));
    ogl_module_store(renderer, 0x7d, std::uint8_t(0));
    ogl_module_store(renderer, 0x8e, std::uint32_t(0));
    ogl_module_store(renderer, 0x92, std::uint32_t(0));
    ogl_module_store(renderer, 0xaa, std::uint32_t(0));
    ogl_module_store(renderer, 0xae, std::uint32_t(0));
    ogl_module_store(renderer, 0xb2, std::uint32_t(0x4));
    ogl_module_store(renderer, 0xb6, std::uint32_t(0x4));
    if (!ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(renderer->bytes + 0xBA), 16))
        ogl_module_store(renderer, 0xBA, static_cast<void*>(nullptr));
    ogl_module_store(renderer, 0xbe, std::uint8_t(0));
    ogl_module_store(renderer, 0x6bf, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x6c1, std::uint32_t(0));
    ogl_module_store(renderer, 0x6c5, std::uint32_t(0));
    ogl_module_store(renderer, 0x6c9, std::uint32_t(0));
    ogl_module_store(renderer, 0x6d1, std::uint8_t(0x1));
    ogl_module_store(renderer, 0x6d2, std::uint32_t(0x5));
    ogl_module_store(renderer, 0x6d6, std::uint32_t(0x9));
    ogl_module_store(renderer, 0x6da, std::uint32_t(0x80));
    ogl_module_store(renderer, 0x6de, std::uint32_t(0x80));
    ogl_module_store(renderer, 0x6e2, std::uint32_t(0x40));
    ogl_module_store(renderer, 0x6e6, std::uint8_t(0));
    ogl_module_store(renderer, 0x6e7, 1.0f);
    ogl_module_store(renderer, 0x6eb, 50.0f);
    ogl_module_store(renderer, 0x6ef, 75.0f);
    ogl_module_store(renderer, 0x6f3, 1000.0f);
    ogl_module_store(renderer, 0, ogl_renderer_table_100659f8);
    ogl_module_store(renderer, 0x24, 1.0f);
    ogl_module_store(renderer, 0x28, std::uint32_t(0));
    ogl_module_store(renderer, 0x2c, std::uint32_t(0));
    ogl_module_store(renderer, 0x30, std::uint32_t(0));
    ogl_module_store(renderer, 0x34, 1.0f);
    ogl_module_store(renderer, 0x38, std::uint32_t(0));
    ogl_module_store(renderer, 0x3c, std::uint32_t(0));
    ogl_module_store(renderer, 0x40, 1.0f);
    ogl_module_store(renderer, 0x6cd, std::uint32_t(0x7));
    InitializeCriticalSection(&ogl_renderer_lock_10079e70);
    ogl_renderer_state_1007ae94 = 0;
    ogl_renderer_state_1007ae90 = 0;
    ogl_renderer_state_1007aea2 = 0;
    ogl_renderer_state_1007aea4 = 0;
    ogl_module_store(renderer, 0x96, std::uint32_t(0));
    ogl_module_store(renderer, 0x9a, std::uint32_t(0));
    ogl_module_store(renderer, 0x9e, std::uint32_t(0x280));
    ogl_module_store(renderer, 0xa2, std::uint32_t(0x1e0));
    ogl_module_store(renderer, 0x7e, std::uint32_t(0));
    ogl_module_store(renderer, 0x82, std::uint32_t(0));
    ogl_module_store(renderer, 0x86, std::uint32_t(0x280));
    ogl_module_store(renderer, 0x8a, std::uint32_t(0x1e0));
    ogl_module_store(renderer, 0x8e, std::uint32_t(0));
    ogl_module_store(renderer, 0x92, std::uint32_t(0));
    ::rndSeed(2, 0);
    const auto glu = LoadLibraryA(ogl_glu_module_10070d50);
    ogl_module_store(renderer, 0x53, glu);
    const auto gl = LoadLibraryA(ogl_gl_module_10070d5c);
    ogl_module_store(renderer, 0x57, gl);
    return renderer;
}

}
