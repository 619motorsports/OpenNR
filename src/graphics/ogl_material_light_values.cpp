#include "ogl_material_light.h"
#pragma runtime_checks("", off)
namespace nr::graphics {
// rend_ogl.dll 1004C610..1004C637. Capture all three raw components before publication.
void* __cdecl publish_ogl_fog_color_1004c610() {
    const auto* input = reinterpret_cast<const volatile std::uint32_t*>(ogl_lighting_inputs_10072430 + 0x2C);
    const auto first = input[0];
    const auto second = input[1];
    const auto third = input[2];
    auto* output = reinterpret_cast<volatile std::uint32_t*>(ogl_fog_color_1017a81c);
    output[0] = first;
    output[1] = second;
    output[2] = third;
    return ogl_fog_color_1017a81c;
}
}
