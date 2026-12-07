#include "../platform/ptr32.h"
#include "layout_row_visibility.h"
#include "view_tables.h"
namespace nr2003::menus {
// Main 00604FD0..00604FFE captures the child range after hiding the parent.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) std::uint32_t __fastcall hide_row_list_00604fd0(void* group, void*) {
    using Word = std::uint32_t;
    using Hide = Word (__fastcall*)(void*, void*);
    hide_view_resource_006151e0(group, nullptr);
    const Word address = nr::platform::ptr_to_u32(group);
    Word cursor = *reinterpret_cast<const volatile Word*>(address + 0xbbu);
    const Word count = *reinterpret_cast<const volatile Word*>(address + 0xafu);
    const Word end = cursor + 4u * count;
    Word result = count;
    while (cursor != end) {
        const Word child = *reinterpret_cast<const volatile Word*>(cursor);
        const Word table = *reinterpret_cast<const volatile Word*>(child);
        const Word target = *reinterpret_cast<const volatile Word*>(table + 0x14u);
        result = reinterpret_cast<Hide>(target)(reinterpret_cast<void*>(child), reinterpret_cast<void*>(table));
        cursor += 4u;
    }
    return result;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// Main 00605000..00605076 reloads the selected child after positioning it.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall show_row_list_00605000(void* group, void*) {
    using Word = std::uint32_t;
    using Move = void (__fastcall*)(void*, void*, Word, Word);
    using Show = Word (__fastcall*)(void*, void*);
    show_view_resource_00615200(group, nullptr);
    const Word address = nr::platform::ptr_to_u32(group);
    const Word index = *reinterpret_cast<const volatile Word*>(address + 0x5bu);
    Word entry;
    if (static_cast<std::int32_t>(index) >= 0 &&
        static_cast<std::int32_t>(index) < *reinterpret_cast<const volatile std::int32_t*>(address + 0xafu)) {
        const Word array = *reinterpret_cast<const volatile Word*>(address + 0xbbu);
        entry = array + 4u * index;
    } else {
        const Word count = *reinterpret_cast<const volatile Word*>(address + 0xafu);
        const Word array = *reinterpret_cast<const volatile Word*>(address + 0xbbu);
        entry = array + 4u * count;
    }
    const Word count = *reinterpret_cast<const volatile Word*>(address + 0xafu);
    const Word array = *reinterpret_cast<const volatile Word*>(address + 0xbbu);
    if (entry == array + 4u * count) return index;
    const Word first = *reinterpret_cast<const volatile Word*>(address + 0x5fu);
    const Word origin = *reinterpret_cast<const volatile Word*>(address + 0xcu);
    const Word stride = *reinterpret_cast<const volatile Word*>(address + 0x53u);
    const Word child = *reinterpret_cast<const volatile Word*>(entry);
    const Word offset = (index - first) * stride + origin;
    const Word second = *reinterpret_cast<const volatile Word*>(address + 0x10u);
    const Word table = *reinterpret_cast<const volatile Word*>(child);
    const Word move = *reinterpret_cast<const volatile Word*>(table + 0x1cu);
    reinterpret_cast<Move>(move)(reinterpret_cast<void*>(child), reinterpret_cast<void*>(table), second + 5u, offset);
    const Word current = *reinterpret_cast<const volatile Word*>(entry);
    const Word visible = *reinterpret_cast<const volatile Word*>(current + 0x6fu);
    if (static_cast<std::int32_t>(visible) <= 0) return visible;
    const Word current_table = *reinterpret_cast<const volatile Word*>(current);
    const Word show = *reinterpret_cast<const volatile Word*>(current_table + 0x18u);
    return reinterpret_cast<Show>(show)(reinterpret_cast<void*>(current), reinterpret_cast<void*>(current_table));
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
