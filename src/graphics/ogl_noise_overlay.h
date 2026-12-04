#pragma once
#include <cstdint>

namespace nr::graphics {
extern const std::uint32_t ogl_noise_span_10065e38;
extern const std::uint64_t ogl_noise_turn_10065e40;
struct OglNoiseOverlayView {
    void __thiscall draw_ogl_noise_overlay_100135e0(std::uint32_t,
        std::uint32_t, std::uint32_t, std::uint32_t);
};
}
namespace nr2003::menus {
void __cdecl draw_renderer_noise_overlay_005d42b0(std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
}
