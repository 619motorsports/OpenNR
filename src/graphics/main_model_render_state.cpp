#include "main_model_render_update.h"
#include "physics/track_surface_population.h"

#if defined(NR2003_SERVER_MODEL_RENDER_STATE)
#include "core/x87_trig.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
using Word = std::uint32_t;

template<class T = Word>
volatile T& render_field(const void* model, unsigned offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(model) + offset);
}

constexpr Word style_primary[]{
    0x3e4ccccd, 0, 0x3e051eb8, 0xbe2e147b, 0x3d4ccccd, 0xbe800000, 0xbca3d70a, 0xbea3d70a
};
constexpr Word style_secondary[]{
    0xbd4ccccd, 0, 0x3da3d70a, 0xbdcccccd, 0x3e4ccccd, 0x3cf5c28f, 0x3ea8f5c3, 0x3e23d70a
};
constexpr Word style_alternative[]{0xbe051eb8, 0, 0x3e051eb8, 0x3e851eb8, 0};
constexpr Word style_variant[]{0, 4, 1, 1, 2, 2, 3, 3};
constexpr float zero = 0, one = 1;

unsigned compare(long double left, const float& right) {
    const long double rhs = core::binding_load_float(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}
}

// Server 004284F0 indexes its own 0xE00-byte model configuration bank.
void* __cdecl model_render_configuration_004284f0(void* state) {
    const auto base = reinterpret_cast<Word>(server_zero_state_00760000 + (0x00871768 - 0x00760000));
    return reinterpret_cast<void*>(base + render_field(state, 8) * 0xe00u);
}

// 00565740 sets the side offsets from the sign of the configuration value.
__declspec(noinline) void __cdecl update_model_render_offsets_00565740(void* model) {
    auto* configuration = model_render_configuration_004284f0(static_cast<std::uint8_t*>(model) + 0x58e);
    render_field(model, 0x1594) = 0x3eeb851f;
    render_field(model, 0x159c) = 0x3ee147ae;
    const auto side = compare(core::binding_load_float(render_field<float>(configuration, 0x1b4)), zero);
    render_field(model, 0x15a8) = 0;
    if ((side & 0x500u) == 0x100u) {
        render_field(model, 0x1598) = 0xbe4ccccd;
        render_field(model, 0x15a4) = 0xbfa66666;
        render_field(model, 0x15a0) = 0x3dcccccd;
    } else {
        render_field(model, 0x1598) = 0x3e4ccccd;
        render_field(model, 0x15a0) = 0xbdcccccd;
    }
    render_field(model, 0x15a4) = 0xbfa66666;
}

// 00565280 stores the blend before comparing the extended result.
void __cdecl update_model_render_blend_00565280(void* model) {
    const auto flags = render_field(model, 0x14fc);
    auto& blend = render_field<float>(model, 0x1590);
    if ((flags & 0x18u) == 8u) {
        const auto next = core::binding_load_float(blend) + 0.125L;
        core::binding_store_float(const_cast<float*>(&blend), next);
        if ((compare(next, one) & 0x4100u) == 0) blend = 1;
    } else {
        const auto next = core::binding_load_float(blend) - 0.0625L;
        core::binding_store_float(const_cast<float*>(&blend), next);
        if ((compare(next, zero) & 0x500u) == 0x100u) {
            blend = 0;
            return;
        }
    }
    [[clang::musttail]] return update_model_render_offsets_00565740(model);
}

// Server 005652F0 copies the output in the order present in the frame.
void __cdecl copy_model_render_frame_005652f0(void* model) {
    const auto middle = render_field(model, 0x1534);
    const auto first = render_field(model, 0x1530);
    const auto last = render_field(model, 0x1538);
    render_field(model, 0x154c) = middle;
    render_field(model, 0x1548) = first;
    render_field(model, 0x1550) = last;
    const auto* configuration = model_render_configuration_004284f0(static_cast<std::uint8_t*>(model) + 0x58e);
    render_field(model, 0x153c) = render_field(configuration, 0x1c0);
    render_field(model, 0x1540) = render_field(configuration, 0x1c4);
    render_field(model, 0x1544) = render_field(configuration, 0x1c8);
}

// 00565340 and 00565350 read the tables at 006F4D30..006F4DA3.
Word __cdecl model_render_style_00565340(Word style) {
    return style_variant[style];
}

void __cdecl model_render_style_pair_00565350(void* first, void* second, Word style, Word alternative) {
    auto& second_slot = static_cast<void* volatile&>(second);
    const auto& alternative_slot = static_cast<volatile Word&>(alternative);
    render_field(first, 0) = style_primary[style];
    if (style == 1) {
        const auto index = alternative_slot;
        render_field(second_slot, 0) = style_alternative[index];
    } else render_field(second_slot, 0) = style_secondary[style];
}
}

#elif defined(NR2003_EXTENDED_X87)
#include "main_model_render_selection.h"
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");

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
    const long double rhs = static_cast<long double>(*limit);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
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

#else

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

// Main 006F5D30..006F5DA3. The callers use styles 0..7 and alternatives 0..4.
alignas(4) const std::uint8_t model_render_table_006f5d30[] = {
    0xcd, 0xcc, 0x4c, 0x3e,  0x00, 0x00, 0x00, 0x00,
    0xb8, 0x1e, 0x05, 0x3e,  0x7b, 0x14, 0x2e, 0xbe,
    0xcd, 0xcc, 0x4c, 0x3d,  0x00, 0x00, 0x80, 0xbe,
    0x0a, 0xd7, 0xa3, 0xbc,  0x0a, 0xd7, 0xa3, 0xbe,
};
alignas(4) const std::uint8_t model_render_table_006f5d50[] = {
    0xcd, 0xcc, 0x4c, 0xbd,  0x00, 0x00, 0x00, 0x00,
    0x0a, 0xd7, 0xa3, 0x3d,  0xcd, 0xcc, 0xcc, 0xbd,
    0xcd, 0xcc, 0x4c, 0x3e,  0x8f, 0xc2, 0xf5, 0x3c,
    0xc3, 0xf5, 0xa8, 0x3e,  0x0a, 0xd7, 0x23, 0x3e,
};
alignas(4) const std::uint8_t model_render_table_006f5d70[] = {
    0xb8, 0x1e, 0x05, 0xbe,  0x00, 0x00, 0x00, 0x00,
    0xb8, 0x1e, 0x05, 0x3e,  0xb8, 0x1e, 0x85, 0x3e,
    0x00, 0x00, 0x00, 0x00,
};
alignas(4) const std::uint8_t model_render_table_006f5d84[] = {
    0, 0, 0, 0,  4, 0, 0, 0,  1, 0, 0, 0,  1, 0, 0, 0,
    2, 0, 0, 0,  2, 0, 0, 0,  3, 0, 0, 0,  3, 0, 0, 0,
};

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

#endif
