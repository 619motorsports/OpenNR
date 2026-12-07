#include "../platform/ptr32.h"
#include "layout_composite_sprite_methods.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

void __fastcall dispose_bitmap_text_sprite_0060a7e0(void* sprite, void*) {
    void* const volatile original = sprite;
    field<void* const*>(original, 0) = layout_bitmap_text_sprite_table_006f9c28;
    dispose_layered_text_00616a60(static_cast<char*>(original) + 0x137, nullptr);
    dispose_view_resource_base_00615080(static_cast<char*>(original) + 0x47, nullptr);
    dispose_view_resource_base_00615080(original, nullptr);
}

// Main 0060A810..0060A83E keeps both coordinates captured across the bitmap draw.
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall draw_bitmap_text_sprite_0060a810(
    void* sprite, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Bitmap = void (__thiscall*)(void*, Word, Word);
    using Text = Word (__fastcall*)(void*, void*, Word, Word);
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word first = homes[0];
    const Word second = homes[1];
    const Word address = nr::platform::ptr_to_u32(sprite);
    const Word bitmap_table = *reinterpret_cast<const volatile Word*>(address + 0x47u);
    const Word bitmap = *reinterpret_cast<const volatile Word*>(bitmap_table + 0x54u);
    reinterpret_cast<Bitmap>(bitmap)(reinterpret_cast<void*>(address + 0x47u), first, second);
    const Word text_table = *reinterpret_cast<const volatile Word*>(address + 0x137u);
    const Word text = *reinterpret_cast<const volatile Word*>(text_table + 0x54u);
    return reinterpret_cast<Text>(text)(reinterpret_cast<void*>(address + 0x137u), reinterpret_cast<void*>(text_table),
        first, second);
}
#pragma optimize("", off)

// Main 0060CF80..0060CFA0 reloads the text table after bitmap invalidation.
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall invalidate_bitmap_text_sprite_0060cf80(void* sprite, void*) {
    using Word = std::uint32_t;
    using Bitmap = void (__thiscall*)(void*);
    using Text = Word (__fastcall*)(void*, void*);
    const Word address = nr::platform::ptr_to_u32(sprite);
    invalidate_view_resource_006150b0(sprite, nullptr);
    const Word bitmap_table = *reinterpret_cast<const volatile Word*>(address + 0x47u);
    const Word bitmap = *reinterpret_cast<const volatile Word*>(bitmap_table + 8u);
    reinterpret_cast<Bitmap>(bitmap)(reinterpret_cast<void*>(address + 0x47u));
    const Word text_table = *reinterpret_cast<const volatile Word*>(address + 0x137u);
    const Word text = *reinterpret_cast<const volatile Word*>(text_table + 8u);
    return reinterpret_cast<Text>(text)(reinterpret_cast<void*>(address + 0x137u), reinterpret_cast<void*>(text_table));
}
#pragma optimize("", off)

// Main 0060CFB0..0060CFDC captures the original order before the parent provider.
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall set_bitmap_text_sprite_order_0060cfb0(
    void* sprite, void*, std::uint32_t) {
    using Word = std::uint32_t;
    using Bitmap = void (__thiscall*)(void*, Word);
    using Text = Word (__fastcall*)(void*, void*, Word);
    const auto* const home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word order = home[0];
    const Word address = nr::platform::ptr_to_u32(sprite);
    set_view_resource_order_006151b0(sprite, nullptr, static_cast<std::int32_t>(order));
    const Word bitmap_table = *reinterpret_cast<const volatile Word*>(address + 0x47u);
    const Word bitmap = *reinterpret_cast<const volatile Word*>(bitmap_table + 0xcu);
    reinterpret_cast<Bitmap>(bitmap)(reinterpret_cast<void*>(address + 0x47u), order);
    const Word text_table = *reinterpret_cast<const volatile Word*>(address + 0x137u);
    const Word text = *reinterpret_cast<const volatile Word*>(text_table + 0xcu);
    return reinterpret_cast<Text>(text)(reinterpret_cast<void*>(address + 0x137u), reinterpret_cast<void*>(text_table), order);
}
#pragma optimize("", off)

// Main 0060CFE0..0060CFE8 forwards the incoming EDX word to the bitmap query.
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall bitmap_text_sprite_order_0060cfe0(void* sprite, void* incoming) {
    using Word = std::uint32_t;
    using Query = Word (__fastcall*)(void*, void*);
    const Word address = nr::platform::ptr_to_u32(sprite);
    const Word table = *reinterpret_cast<const volatile Word*>(address + 0x47u);
    const Word query = *reinterpret_cast<const volatile Word*>(table + 0x10u);
    return reinterpret_cast<Query>(query)(reinterpret_cast<void*>(address + 0x47u), incoming);
}
#pragma optimize("", off)

#pragma optimize("gty", on)
// Main 0060CFF0..0060D010 reloads the text table after the bitmap callback.
__declspec(noinline) std::uint32_t __fastcall hide_bitmap_text_sprite_0060cff0(void* sprite, void*) {
    using Word = std::uint32_t;
    using Bitmap = void (__thiscall*)(void*);
    using Text = Word (__fastcall*)(void*, void*);
    const Word address = nr::platform::ptr_to_u32(sprite);
    hide_view_resource_006151e0(sprite, nullptr);
    const Word bitmap_table = *reinterpret_cast<const volatile Word*>(address + 0x47u);
    const Word bitmap = *reinterpret_cast<const volatile Word*>(bitmap_table + 0x14u);
    reinterpret_cast<Bitmap>(bitmap)(reinterpret_cast<void*>(address + 0x47u));
    const Word text_table = *reinterpret_cast<const volatile Word*>(address + 0x137u);
    const Word text = *reinterpret_cast<const volatile Word*>(text_table + 0x14u);
    return reinterpret_cast<Text>(text)(reinterpret_cast<void*>(address + 0x137u), reinterpret_cast<void*>(text_table));
}

#pragma optimize("gty", on)

// Main 0060D020..0060D040 reloads the text table after the bitmap callback.
__declspec(noinline) std::uint32_t __fastcall show_bitmap_text_sprite_0060d020(void* sprite, void*) {
    using Word = std::uint32_t;
    using Bitmap = void (__thiscall*)(void*);
    using Text = Word (__fastcall*)(void*, void*);
    const Word address = nr::platform::ptr_to_u32(sprite);
    show_view_resource_00615200(sprite, nullptr);
    const Word bitmap_table = *reinterpret_cast<const volatile Word*>(address + 0x47u);
    const Word bitmap = *reinterpret_cast<const volatile Word*>(bitmap_table + 0x18u);
    reinterpret_cast<Bitmap>(bitmap)(reinterpret_cast<void*>(address + 0x47u));
    const Word text_table = *reinterpret_cast<const volatile Word*>(address + 0x137u);
    const Word text = *reinterpret_cast<const volatile Word*>(text_table + 0x18u);
    return reinterpret_cast<Text>(text)(reinterpret_cast<void*>(address + 0x137u), reinterpret_cast<void*>(text_table));
}

#pragma optimize("", off)

// Main 0060D050..0060D095 captures both coordinates before either child callback.
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall move_bitmap_text_sprite_0060d050(
    void* sprite, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Bitmap = void (__thiscall*)(void*, Word, Word);
    using Text = void (__fastcall*)(void*, void*, Word, Word);
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word first = homes[0];
    const Word second = homes[1];
    const Word address = nr::platform::ptr_to_u32(sprite);
    const Word bitmap_table = *reinterpret_cast<const volatile Word*>(address + 0x47u);
    const Word bitmap = *reinterpret_cast<const volatile Word*>(bitmap_table + 0x20u);
    reinterpret_cast<Bitmap>(bitmap)(reinterpret_cast<void*>(address + 0x47u), first, second);
    const Word y = *reinterpret_cast<const volatile Word*>(address + 0x1beu);
    const Word text_table = *reinterpret_cast<const volatile Word*>(address + 0x137u);
    const Word x = *reinterpret_cast<const volatile Word*>(address + 0x1bau);
    const Word text = *reinterpret_cast<const volatile Word*>(text_table + 0x20u);
    reinterpret_cast<Text>(text)(reinterpret_cast<void*>(address + 0x137u), reinterpret_cast<void*>(text_table),
        x + first, y + second);
    return merge_composite_bounds_0060a920(sprite, nullptr);
}
#pragma optimize("", off)

namespace {
std::uint32_t ready(void* sprite, std::uint32_t slot) {
    void* const volatile original = sprite;
    auto* bitmap = static_cast<char*>(original) + 0x47;
    auto* table = field<void**>(bitmap, 0);
    using Test = std::uint8_t (__thiscall*)(void*);
    if (!reinterpret_cast<Test>(table[slot / 4])(bitmap)) return 0;
    auto* text = static_cast<char*>(original) + 0x137;
    table = field<void**>(text, 0);
    return reinterpret_cast<Test>(table[slot / 4])(text) ? 1u : 0u;
}
}
std::uint32_t __fastcall bitmap_text_sprite_ready_0060d0a0(void* sprite, void*) {
    return ready(sprite, 0);
}
std::uint32_t __fastcall bitmap_text_sprite_live_0060d0d0(void* sprite, void*) {
    return ready(sprite, 0x28);
}
__declspec(noinline) void* __fastcall destroy_bitmap_text_sprite_0060d100(void* sprite, void*, std::uint32_t) {
    void* const volatile original = sprite;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_bitmap_text_sprite_0060a7e0(original, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1u) && original) mem_free_005cfccc(original);
    return original;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
