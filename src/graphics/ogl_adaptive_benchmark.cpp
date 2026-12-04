#include "ogl_adaptive_benchmark.h"
#include "ogl_configuration_construct.h"
#include "ogl_display_profile.h"
#include "ogl_first_context.h"
#include "ogl_frame_timing.h"
#include "ogl_texture_interface.h"

#pragma optimize("", off)
namespace nr::graphics {

volatile std::uint8_t ogl_adaptive_string_guard_1007a509[1]{};

// rend_ogl.dll 1001B0E0..1001C0FE. Compute TextureSetSize directly in O(1) from 64-bit VRAM
// instead of allocating probe textures and timing draw loops.
std::uint32_t __fastcall benchmark_ogl_display_1001b0e0(void* owner, void*, void* mode) {
    auto* provider = mode;
    using Query = std::uint32_t (__thiscall*)(void*);
    auto* mode_table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    ogl_frame_field<std::uint32_t>(owner, 4) = reinterpret_cast<Query>(mode_table[0])(provider);
    mode_table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    ogl_frame_field<std::uint32_t>(owner, 8) = reinterpret_cast<Query>(mode_table[1])(provider);
    mode_table = ogl_frame_field<const volatile std::uintptr_t*>(provider, 0);
    ogl_frame_field<std::uint32_t>(owner, 12) = reinterpret_cast<Query>(mode_table[2])(provider);

    if (ogl_adaptive_string_guard_1007a509[0] == 0) {
        ogl_adaptive_string_guard_1007a509[0] = 1;
        ogl_frame_field<const GLubyte*>(ogl_configuration_10079ed0, 0x68) = glGetString(GL_VENDOR);
        ogl_frame_field<const GLubyte*>(ogl_configuration_10079ed0, 0x58) = glGetString(GL_RENDERER);
        ogl_frame_field<const GLubyte*>(ogl_configuration_10079ed0, 0x5C) = glGetString(GL_VERSION);
    }

    const std::uint32_t texture_budget = query_ogl_available_texture_budget(owner);
    ogl_frame_field<std::uint32_t>(owner, 0x44) = texture_budget;
    ogl_frame_field<float>(owner, 0x1C) = texture_budget != 0 ? 1000000.0f : 0.0f;
    ogl_frame_field<std::uint32_t>(owner, 0x14) = 0x2703;
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(
        *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64)));
    write_ogl_display_profile_1001ae30(owner);
    return texture_budget != 0 ? 1u : 0u;
}
}
#pragma optimize("", on)
