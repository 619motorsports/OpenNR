#if !defined(NR2003_EXTENDED_X87)
#error This material helper requires the extended x87 compiler rule.
#endif
#include "ogl_material_draw.h"
#include "main_model_render_selection.h"
#include "physics/track_surface_population.h"
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");

namespace nr::graphics {

// Renderer 10043200..1004336F, 368 bytes. Keep native load, copy, and arithmetic order.
__declspec(noinline) void __fastcall prepare_ogl_material_coefficients_10043200(void* object, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(object);
    volatile long double row0_x = *reinterpret_cast<const volatile float*>(self + 0x04u);
    *reinterpret_cast<volatile float*>(self + 0x54u) = static_cast<float>(row0_x);
    volatile long double row0_y = *reinterpret_cast<const volatile float*>(self + 0x08u);
    *reinterpret_cast<volatile float*>(self + 0x58u) = static_cast<float>(row0_y);
    volatile long double row0_z = *reinterpret_cast<const volatile float*>(self + 0x0cu);
    const Word control0 = *reinterpret_cast<const volatile Word*>(self + 0x1e8u);
    *reinterpret_cast<volatile float*>(self + 0x5cu) = static_cast<float>(row0_z);
    volatile long double row1_x = *reinterpret_cast<const volatile float*>(self + 0x18u);
    *reinterpret_cast<volatile float*>(self + 0x68u) = static_cast<float>(row1_x);
    volatile long double row1_y = *reinterpret_cast<const volatile float*>(self + 0x1cu);
    *reinterpret_cast<volatile Word*>(self + 0xa4u) = control0;
    const Word control1 = *reinterpret_cast<const volatile Word*>(self + 0x1ecu);
    *reinterpret_cast<volatile float*>(self + 0x6cu) = static_cast<float>(row1_y);
    volatile long double row1_z = *reinterpret_cast<const volatile float*>(self + 0x20u);
    *reinterpret_cast<volatile Word*>(self + 0xa8u) = control1;
    const Word control2 = *reinterpret_cast<const volatile Word*>(self + 0x1f0u);
    *reinterpret_cast<volatile float*>(self + 0x70u) = static_cast<float>(row1_z);
    volatile long double row2_x = *reinterpret_cast<const volatile float*>(self + 0x2cu);
    const Word control3 = *reinterpret_cast<const volatile Word*>(self + 0x1f4u);
    *reinterpret_cast<volatile Word*>(self + 0xacu) = control2;
    *reinterpret_cast<volatile float*>(self + 0x7cu) = static_cast<float>(row2_x);
    volatile long double row2_y = *reinterpret_cast<const volatile float*>(self + 0x30u);
    *reinterpret_cast<volatile Word*>(self + 0xb0u) = control3;
    *reinterpret_cast<volatile float*>(self + 0x80u) = static_cast<float>(row2_y);
    volatile long double row2_z = *reinterpret_cast<const volatile float*>(self + 0x34u);
    *reinterpret_cast<volatile float*>(self + 0x84u) = static_cast<float>(row2_z);
    volatile long double row3_x = *reinterpret_cast<const volatile float*>(self + 0x40u);
    const Word limit0 = *reinterpret_cast<const volatile Word*>(self + 0x218u);
    *reinterpret_cast<volatile float*>(self + 0x90u) = static_cast<float>(row3_x);
    volatile long double row3_y = *reinterpret_cast<const volatile float*>(self + 0x44u);
    *reinterpret_cast<volatile Word*>(self + 0xb4u) = limit0;
    const Word limit1 = *reinterpret_cast<const volatile Word*>(self + 0x21cu);
    *reinterpret_cast<volatile float*>(self + 0x94u) = static_cast<float>(row3_y);
    volatile long double row3_z = *reinterpret_cast<const volatile float*>(self + 0x48u);
    *reinterpret_cast<volatile Word*>(self + 0xb8u) = limit1;
    const Word limit2 = *reinterpret_cast<const volatile Word*>(self + 0x220u);
    *reinterpret_cast<volatile float*>(self + 0x98u) = static_cast<float>(row3_z);
    volatile long double coefficient0 = *reinterpret_cast<const volatile float*>(self + 0xa4u);
    *reinterpret_cast<volatile float*>(self + 0x64u) = static_cast<float>(coefficient0);
    volatile long double coefficient1 = *reinterpret_cast<const volatile float*>(self + 0xa8u);
    *reinterpret_cast<volatile float*>(self + 0x78u) = static_cast<float>(coefficient1);
    volatile long double coefficient2 = *reinterpret_cast<const volatile float*>(self + 0xacu);
    const Word limit3 = *reinterpret_cast<const volatile Word*>(self + 0x224u);
    *reinterpret_cast<volatile Word*>(self + 0xbcu) = limit2;
    *reinterpret_cast<volatile float*>(self + 0x8cu) = static_cast<float>(coefficient2);
    volatile long double coefficient3 = *reinterpret_cast<const volatile float*>(self + 0xb0u);
    *reinterpret_cast<volatile float*>(self + 0xa0u) = static_cast<float>(coefficient3);
    *reinterpret_cast<volatile Word*>(self + 0xc0u) = limit3;
    volatile long double bound0 = *reinterpret_cast<const volatile float*>(self + 0xb4u);
    volatile long double sum0 = coefficient0 + row0_z;
    sum0 = sum0 + row0_y;
    sum0 = sum0 + row0_x;
    *reinterpret_cast<volatile float*>(self + 0x60u) = static_cast<float>(bound0 - sum0);
    volatile long double bound1 = *reinterpret_cast<const volatile float*>(self + 0xb8u);
    volatile long double sum1 = coefficient1 + row1_z;
    sum1 = sum1 + row1_y;
    sum1 = sum1 + row1_x;
    *reinterpret_cast<volatile float*>(self + 0x74u) = static_cast<float>(bound1 - sum1);
    volatile long double bound2 = *reinterpret_cast<const volatile float*>(self + 0xbcu);
    volatile long double sum2 = coefficient2 + row2_z;
    sum2 = sum2 + row2_y;
    sum2 = sum2 + row2_x;
    *reinterpret_cast<volatile float*>(self + 0x88u) = static_cast<float>(bound2 - sum2);
    volatile long double bound3 = *reinterpret_cast<const volatile float*>(self + 0xc0u);
    volatile long double sum3 = coefficient3 + row3_z;
    sum3 = sum3 + row3_y;
    sum3 = sum3 + row3_x;
    *reinterpret_cast<volatile float*>(self + 0x9cu) = static_cast<float>(bound3 - sum3);
}

}

namespace nr2003::network::selection_extended_abi {
// Keep the existing public symbol while returning the native extended ST0 value.
long double __cdecl model_frame_lateral_00551920(std::uint32_t)
    __asm__("?model_frame_lateral_00551920@network@nr2003@@YAXI@Z");

// Main 00551920..0055194A, 43 bytes. Return the selected Float32 load in ST0.
__declspec(noinline) long double __cdecl model_frame_lateral_00551920(std::uint32_t index) {
    switch (index) {
    case 0: return *reinterpret_cast<const volatile float*>(model_frame_view_00bf6d84);
    case 1: return *reinterpret_cast<const volatile float*>(model_frame_view_00bf6d9c);
    case 2: return *reinterpret_cast<const volatile float*>(model_frame_view_00bf6db4);
    default: return *reinterpret_cast<const volatile float*>(model_frame_view_00bf6dbc);
    }
}

}

namespace nr2003::network {
namespace model_state_extended_detail {
// Keep the ordered compare and its late Float32 memory operand.
__attribute__((always_inline)) inline std::uint16_t compare_ordered(long double value, const volatile float* limit) {
    std::uint16_t status;
    __asm__ volatile("fcomps %1; fnstsw %%ax" : "=a"(status) : "m"(*limit), "t"(value) : "st", "memory");
    return status;
}
}

// Main 00565770..005657D8. Compare the unrounded sum after the public float store.
__declspec(noinline) void __cdecl update_model_render_blend_00565770(void* model) {
    using Word = std::uint32_t;
    using model_state_extended_detail::compare_ordered;
    const Word self = reinterpret_cast<Word>(model);
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 0x14fcu);
    volatile long double value = *reinterpret_cast<const volatile float*>(self + 0x1590u);
    if ((flags & 0x18u) == 8u) {
        value = value + *reinterpret_cast<const volatile float*>(&nr::physics::surface_eighth_006f4614);
        *reinterpret_cast<volatile float*>(self + 0x1590u) = static_cast<float>(value);
        const auto status = compare_ordered(value, &nr::physics::track_one_006e97d8);
        if ((status & 0x4100u) == 0) *reinterpret_cast<volatile Word*>(self + 0x1590u) = 0x3f800000u;
    } else {
        value = value - *reinterpret_cast<const volatile float*>(model_render_constant_006ee398);
        *reinterpret_cast<volatile float*>(self + 0x1590u) = static_cast<float>(value);
        const auto status = compare_ordered(value, &nr::physics::track_zero_006ea454);
        if ((status & 0x500u) == 0x100u) {
            *reinterpret_cast<volatile Word*>(self + 0x1590u) = 0;
            return;
        }
    }
    // The mandatory tail packet publishes this value to the original argument home.
    [[clang::musttail]] return update_model_render_offsets_00565c30(reinterpret_cast<void*>(self));
}

// Main 00565C30..00565CBB. Preserve the repeated negative-branch store.
__declspec(noinline) void __cdecl update_model_render_offsets_00565c30(void* model) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(model);
    const Word configuration = reinterpret_cast<Word>(model_render_configuration_004284f0(
        reinterpret_cast<void*>(self + 0x58eu)));
    *reinterpret_cast<volatile Word*>(self + 0x1594u) = 0x3eeb851fu;
    *reinterpret_cast<volatile Word*>(self + 0x159cu) = 0x3ee147aeu;
    const long double value = *reinterpret_cast<const volatile float*>(configuration + 0x1b4u);
    const auto status = model_state_extended_detail::compare_ordered(value, &nr::physics::track_zero_006ea454);
    *reinterpret_cast<volatile Word*>(self + 0x15a8u) = 0;
    if ((status & 0x500u) == 0x100u) {
        *reinterpret_cast<volatile Word*>(self + 0x1598u) = 0xbe4ccccdu;
        *reinterpret_cast<volatile Word*>(self + 0x15a4u) = 0xbfa66666u;
        *reinterpret_cast<volatile Word*>(self + 0x15a0u) = 0x3dcccccdu;
        *reinterpret_cast<volatile Word*>(self + 0x15a4u) = 0xbfa66666u;
    } else {
        *reinterpret_cast<volatile Word*>(self + 0x1598u) = 0x3e4ccccdu;
        *reinterpret_cast<volatile Word*>(self + 0x15a0u) = 0xbdcccccdu;
        *reinterpret_cast<volatile Word*>(self + 0x15a4u) = 0xbfa66666u;
    }
}
}
