#include "layout_layered_methods.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00616A60..00616B19 retains the original font array and positive count.
__declspec(noinline) void __fastcall dispose_layered_text_00616a60(void* sprite, void*) {
    const auto count = field<std::int32_t>(sprite, 0x47);
    field<void* const*>(sprite, 0) = layout_layered_text_sprite_table_006fa700;
    if (count > 0) {
        const auto fonts = field<std::uintptr_t>(sprite, 0x5F);
        for (std::uint32_t index = 0; index < static_cast<std::uint32_t>(count); ++index) {
            auto* font = field<void*>(reinterpret_cast<void*>(fonts), index * 4u);
            if (font) {
                __asm {
                    push font
                    call resource_manager_00611db0
                    mov ecx, eax
                    call ResourceManager::release_00612950
                }
            }
        }
    }
    constexpr std::uint32_t offsets[] = {0x7B, 0x4B, 0x4F, 0x53, 0x57, 0x5B, 0x5F, 0x63};
    for (const auto offset : offsets) {
        auto* block = field<void*>(sprite, offset);
        if (block) mem_free_005cfccc(block);
    }
    dispose_view_resource_base_00615080(sprite, nullptr);
}

// Main 006170F0..00617111 samples the public deletion flag after disposal.
__declspec(noinline) void* __fastcall destroy_layered_text_006170f0(void* sprite, void*, std::uint32_t flags) {
    dispose_layered_text_00616a60(sprite, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1u) && sprite) mem_free_005cfccc(sprite);
    return sprite;
}
}
