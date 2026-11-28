#include "ogl_material_passes.h"
#include "ogl_material_build.h"
#include "ogl_material_draw.h"

namespace nr::graphics {

volatile std::uint32_t ogl_material_state_100dc330[15]{};

// Native float bits used by GL and x87 instructions.
const std::uint32_t ogl_material_black_color_10066664[4]{0, 0, 0, 0x3f800000};
const std::uint64_t ogl_material_scale_10066728[1]{0x405fc00000000000};
const std::uint32_t ogl_material_alpha_100667bc[1]{0x3b810204};
const std::uint32_t ogl_material_alpha_threshold_100667fc[1]{0x3f53a74f};
const std::uint32_t ogl_material_pass_scale_10066800[1]{0x3c000000};
std::uint32_t ogl_material_blend_color_10071a70[4]{0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000};
const std::uint32_t ogl_material_black_fog_10071a80[4]{0, 0, 0, 0x3f800000};

alignas(4) const std::uint8_t ogl_material_draw_view_10066678[4]{0, 0, 0, 0xc0};
alignas(4) const std::uint8_t ogl_material_draw_view_1006667c[4]{0x95, 0xbf, 0xd6, 0x33};
alignas(4) const std::uint8_t ogl_material_draw_view_100670f0[4]{0x17, 0xb7, 0xd1, 0x38};
alignas(4) const std::uint8_t ogl_material_draw_view_100670fc[4]{0xae, 0x47, 0x81, 0x3f};
alignas(8) const std::uint8_t ogl_material_draw_view_100673d0[8]{0x48, 0xaf, 0xbc, 0x9a, 0xf2, 0xd7, 0x7a, 0x3e};

const char ogl_material_create_path_10071c48[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\shape.cpp)";
const char ogl_material_finish_path_10071c88[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\shape.cpp)";
const char ogl_effect_finish_path_10071cc8[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\shape.cpp)";

namespace {
constexpr std::uint32_t unknown = 0xffffffffu;
constexpr std::uint32_t unsetAlphaReference = 0xbf800000u;

void resetMaterials() {
    auto& state = ogl_material_state_100dc330;
    state[0] = unknown;
    state[1] = unknown;
    state[2] = unknown;
    state[3] = unknown;
    state[5] = unknown;
    state[4] = unknown;
}

void resetTextureUnits() {
    auto& state = ogl_material_state_100dc330;
    for (unsigned index = 7; index < 11; ++index) {
        state[index + 4] = unknown;
        state[index] = unknown;
    }
}
} // namespace

// 10026240 -> 10026250 sets the alpha reference before the other fields.
void __cdecl initialize_ogl_static_10026240() {
    ogl_material_state_100dc330[6] = unsetAlphaReference;
    resetMaterials();
    resetTextureUnits();
}

// 10029017..1002905D clears the same cache before selecting material passes.
void __cdecl reset_ogl_material_state() {
    resetMaterials();
    ogl_material_state_100dc330[6] = unsetAlphaReference;
    resetTextureUnits();
}

// rend_ogl.dll 1002A230, five bytes; the native entry always returns zero.
std::uint32_t __fastcall build_ogl_secondary_pass_1002a230(void*, void*, std::uint32_t, std::uint32_t) {
    return 0;
}
}
