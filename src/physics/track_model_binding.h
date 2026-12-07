#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>

namespace nr::physics {
void __fastcall initialize_track_model_binding_0051fdc0(
    std::uint8_t*, void*, std::uint8_t*, std::uint32_t);

namespace track_model_detail {
#pragma pack(push, 1)
struct BindingWord { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(BindingWord) == 4 && alignof(BindingWord) == 1), "");

inline volatile std::uint32_t& binding_word(std::uint8_t* row, unsigned offset) {
    return reinterpret_cast<BindingWord*>(row + offset)->value;
}

// Main 0051FDC0 / Server 0051F8D0.
inline void initialize_binding(std::uint8_t* model, std::uint8_t* parent, std::uint32_t index,
                               std::uint8_t* groups) {
    const auto mode = static_cast<std::int32_t>(binding_word(model, 0xc6));
    binding_word(model, 0x1d) = index;
    binding_word(model, 0xbe) = reinterpret_cast<std::uintptr_t>(parent);
    binding_word(model, 0x5e) = reinterpret_cast<std::uintptr_t>(model);
    binding_word(model, 0x2d) = 0;
    binding_word(model, 0x21) = 0;
    if (mode < 2) binding_word(model, 0xc6) = 0;
    binding_word(model, 0x15) = binding_word(model, 0x19);
    binding_word(model, 0xc2) = 0;
    const auto first_bank = *reinterpret_cast<volatile std::uint8_t*>(parent + 0xfe) != 0;
    auto* const group = groups + index * 0x370u;
    if (binding_word(group, first_bank ? 0x40 : 0x116))
        binding_word(model, 0xc2) = reinterpret_cast<std::uintptr_t>(group);
}
}
}
