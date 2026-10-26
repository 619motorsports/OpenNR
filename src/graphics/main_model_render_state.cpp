#include "main_model_render_update.h"
#include "physics/track_surface_population.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::surface_eighth_006f4614;
namespace model_render_detail {
template<class T> volatile T& field(const void* p, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(p) + offset);
}
}
using model_render_detail::field;

// NR2003.exe 00562F50..00562F64. Only ECX carries the model.
void* __fastcall model_render_offset_00562f50(void* model_home) {
    void* volatile model = model_home;
    auto* configuration = model_render_configuration_004284f0(
        reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(model) + 0x58E));
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(configuration) + 0x1C0);
}

// NR2003.exe 005657E0..0056582B. The final three copies retain forward overlap.
void __cdecl copy_model_render_frame_005657e0(void* model_home) {
    void* volatile model = model_home;
    const auto second = field<std::uint32_t>(model, 0x1534);
    const auto first = field<std::uint32_t>(model, 0x1530);
    const auto third = field<std::uint32_t>(model, 0x1538);
    field<std::uint32_t>(model, 0x154C) = second;
    field<std::uint32_t>(model, 0x1548) = first;
    field<std::uint32_t>(model, 0x1550) = third;
    const auto* source = model_render_offset_00562f50(model);
    field<std::uint32_t>(model, 0x153C) = field<std::uint32_t>(source, 0);
    field<std::uint32_t>(model, 0x1540) = field<std::uint32_t>(source, 4);
    field<std::uint32_t>(model, 0x1544) = field<std::uint32_t>(source, 8);
}

// NR2003.exe 00565830..0056583B. The caller's pending second word is unused here.
std::uint32_t __cdecl model_render_style_00565830(std::uint32_t style) {
    return field<std::uint32_t>(model_render_table_006f5d84, style * 4u);
}

// NR2003.exe 00565840..00565875. The first output can alias either late argument.
void __cdecl model_render_style_pair_00565840(void* first, void* volatile second,
    std::uint32_t style, std::uint32_t volatile alternative) {
    const auto captured_style = style;
    field<std::uint32_t>(first, 0) = field<std::uint32_t>(model_render_table_006f5d30, captured_style * 4u);
    if (captured_style == 1) {
        const auto index = alternative;
        auto* target = second;
        field<std::uint32_t>(target, 0) = field<std::uint32_t>(model_render_table_006f5d70, index * 4u);
    } else {
        auto* target = second;
        field<std::uint32_t>(target, 0) = field<std::uint32_t>(model_render_table_006f5d50, captured_style * 4u);
    }
}

}
#pragma optimize("", on)
