#if !defined(NR2003_EXTENDED_X87)
#error This material helper requires the extended x87 compiler rule.
#endif
#include "ogl_material_draw.h"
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

