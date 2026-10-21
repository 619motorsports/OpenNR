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

// NR2003.exe 00565770..005657D8. Compare the extended value after its float store.
void __cdecl update_model_render_blend_00565770(void* model_home) {
    void* volatile model = model_home;
    std::uint16_t status;
    const auto flags = field<std::uint32_t>(model, 0x14FC);
    if ((flags & 0x18u) == 8) {
        __asm {
            mov ecx, model
            fld dword ptr [ecx + 1590h]
            fadd dword ptr [surface_eighth_006f4614]
            fst dword ptr [ecx + 1590h]
            fcomp dword ptr [track_one_006e97d8]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4100u) == 0) field<std::uint32_t>(model, 0x1590) = 0x3F800000;
    } else {
        __asm {
            mov ecx, model
            fld dword ptr [ecx + 1590h]
            fsub dword ptr [model_render_constant_006ee398]
            fst dword ptr [ecx + 1590h]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x500u) == 0x100u) {
            field<std::uint32_t>(model, 0x1590) = 0;
            return;
        }
    }
    update_model_render_offsets_00565c30(model);
}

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

// NR2003.exe 00565C30..00565CBB. Keep the repeated negative-branch store.
void __cdecl update_model_render_offsets_00565c30(void* model_home) {
    void* volatile model = model_home;
    auto* configuration = model_render_configuration_004284f0(
        reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(model) + 0x58E));
    field<std::uint32_t>(model, 0x1594) = 0x3EEB851F;
    field<std::uint32_t>(model, 0x159C) = 0x3EE147AE;
    std::uint16_t status;
    __asm {
        mov eax, configuration
        fld dword ptr [eax + 1b4h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        mov status, ax
    }
    field<std::uint32_t>(model, 0x15A8) = 0;
    if ((status & 0x500u) == 0x100u) {
        field<std::uint32_t>(model, 0x1598) = 0xBE4CCCCD;
        field<std::uint32_t>(model, 0x15A4) = 0xBFA66666;
        field<std::uint32_t>(model, 0x15A0) = 0x3DCCCCCD;
        field<std::uint32_t>(model, 0x15A4) = 0xBFA66666;
    } else {
        field<std::uint32_t>(model, 0x1598) = 0x3E4CCCCD;
        field<std::uint32_t>(model, 0x15A0) = 0xBDCCCCCD;
        field<std::uint32_t>(model, 0x15A4) = 0xBFA66666;
    }
}
}
#pragma optimize("", on)
