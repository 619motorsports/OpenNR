#include "layout_column_cells.h"
#include "layout_text_methods.h"
#include "view_tables.h"
#include <intrin.h>
namespace nr2003::menus {
namespace {
template<class T> volatile T& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}
}
// Native public allocator outputs, pending words, and invalidation frames are observable.
__declspec(naked) std::uint32_t __fastcall set_column_cell_default_00608e50(void*, void*, std::int32_t, std::int32_t, const std::uint16_t*) {
    __asm {
        mov	eax, dword ptr [ecx + 01b6h]
        mov	ecx, dword ptr [eax]
        test	ecx, ecx
        je loc_00608e72
        mov	edx, dword ptr [esp + 0ch]
        mov	eax, dword ptr [esp + 08h]
        push	04h
        push	edx
        mov	edx, dword ptr [esp + 0ch]
        push	eax
        push	edx
        call update_column_cell_00607a10
    loc_00608e72:
        ret	0ch
    }
}
__declspec(naked) std::uint32_t __fastcall set_column_cell_00608e80(void*, void*, std::int32_t, std::int32_t, const std::uint16_t*, std::int32_t) {
    __asm {
        mov	eax, dword ptr [ecx + 01b6h]
        mov	ecx, dword ptr [eax]
        test	ecx, ecx
        je loc_00608e91
        jmp update_column_cell_00607a10
    loc_00608e91:
        ret	010h
    }
}
#pragma runtime_checks("", off)
// Main 00607A10..00607AB0, 161 bytes. The column home also receives the lookup output.
__declspec(noinline) std::uint32_t __fastcall update_column_cell_00607a10(void* control, void*, std::int32_t, std::int32_t, const std::uint16_t*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word size = *reinterpret_cast<const volatile Word*>(self + 0x47u);
    Word node;
    if (size) {
        const Word column = homes[1];
        const Word root = *reinterpret_cast<const volatile Word*>(self + 0x53u);
        const Word payload = *reinterpret_cast<const volatile Word*>(root + 0x14u);
        const Word key[2] = {column, payload};
        void** returned = find_column_node_00609510(reinterpret_cast<void*>(self + 0x47u), nullptr,
            reinterpret_cast<void**>(const_cast<Word*>(homes + 1)), reinterpret_cast<const std::int32_t*>(key));
        node = *reinterpret_cast<const volatile Word*>(returned);
    } else {
        node = self + 0x4Bu;
    }
    if (node == self + 0x4Bu) return self + 0x4Bu;
    const Word row = homes[0];
    const Word payload = *reinterpret_cast<const volatile Word*>(node + 0x14u);
    const Word cell = reinterpret_cast<Word>(find_column_cell_006074c0(
        reinterpret_cast<void*>(payload), nullptr, static_cast<std::int32_t>(row)));
    if (cell) {
        const Word old_text = *reinterpret_cast<const volatile Word*>(cell);
        const Word text = homes[2];
        const Word equal = equal_layout_text_005faa90(reinterpret_cast<const std::uint16_t*>(text),
            reinterpret_cast<const std::uint16_t*>(old_text));
        if ((equal & 0xFFu) != 0) {
            const Word style = homes[3];
            const Word old_style = *reinterpret_cast<const volatile Word*>(cell + 4u);
            if (style == old_style) return old_style;
        }
    }
    const Word first_table = *reinterpret_cast<const volatile Word*>(self);
    const Word first_method = *reinterpret_cast<const volatile Word*>(first_table + 8u);
    using Invalidate = Word (__fastcall*)(void*, void*);
    reinterpret_cast<Invalidate>(first_method)(control, reinterpret_cast<void*>(first_table));
    const Word style = homes[3];
    const Word text = homes[2];
    const Word requested = homes[0];
    const Word current_payload = *reinterpret_cast<const volatile Word*>(node + 0x14u);
    replace_column_cell_006073e0(reinterpret_cast<void*>(current_payload), nullptr,
        static_cast<std::int32_t>(requested), reinterpret_cast<const std::uint16_t*>(text), static_cast<std::int32_t>(style));
    const Word last_table = *reinterpret_cast<const volatile Word*>(self);
    const Word last_method = *reinterpret_cast<const volatile Word*>(last_table + 8u);
    return reinterpret_cast<Invalidate>(last_method)(control, nullptr);
}
#pragma runtime_checks("", restore)
void* __fastcall find_column_cell_006074c0(void* column, void*, std::int32_t row) {
    auto selected = static_cast<std::uint32_t>(row);
    if (row < 0 || row >= field<std::int32_t>(column, 0x0C))
        selected = field<std::uint32_t>(column, 0x0C);
    const auto first = field<std::uint32_t>(column, 0x18) + selected * 4u;
    const auto count = field<std::uint32_t>(column, 0x0C);
    const auto end = field<std::uint32_t>(column, 0x18) + count * 4u;
    if (first == end) return nullptr;
    auto* cell = *reinterpret_cast<void* volatile*>(first);
    return cell ? cell : nullptr;
}
#pragma runtime_checks("", off)
// Main 006073E0..006074B4, 213 bytes. Both allocations publish through the original row home.
__declspec(noinline) void __fastcall replace_column_cell_006073e0(void* column, void*, std::int32_t, const std::uint16_t*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(column);
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word selected = homes[0];
    if (static_cast<std::int32_t>(selected) < 0) {
        selected = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    } else {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
        if (static_cast<std::int32_t>(selected) >= static_cast<std::int32_t>(count))
            selected = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    }
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    const Word slot = begin + selected * 4u;
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    if (slot == begin + count * 4u) return;
    const Word old = *reinterpret_cast<const volatile Word*>(slot);
    if (old) {
        const Word old_text = *reinterpret_cast<const volatile Word*>(old);
        if (old_text) mem_free_005cfccc(reinterpret_cast<void*>(old_text));
        mem_free_005cfccc(reinterpret_cast<void*>(old));
    }
    const Word text = homes[1];
    *reinterpret_cast<volatile Word*>(slot) = 0;
    if (text == 0 || *reinterpret_cast<const volatile std::uint16_t*>(text) == 0) return;
    const Word object_status = static_cast<Word>(mem_allocate_005cfce4(
        reinterpret_cast<void**>(const_cast<Word*>(homes)), 8));
    const Word object_output = homes[0];
    const Word object = object_status ? object_output : 0u;
    *reinterpret_cast<volatile Word*>(slot) = object;
    if (object == 0) return;
    const Word length = layout_text_length_005fa9d0(reinterpret_cast<const std::uint16_t*>(text));
    const Word text_status = static_cast<Word>(mem_allocate_005cfce4(
        reinterpret_cast<void**>(const_cast<Word*>(homes)), length * 2u + 2u));
    const Word text_output = homes[0];
    const Word copied = text_status ? text_output : 0u;
    *reinterpret_cast<volatile Word*>(object) = copied;
    if (copied) copy_layout_text_005fa9f0(reinterpret_cast<std::uint16_t*>(copied), reinterpret_cast<const std::uint16_t*>(text));
    const Word style = homes[2];
    *reinterpret_cast<volatile Word*>(object + 4u) =
        static_cast<std::int32_t>(style) >= 0 && static_cast<std::int32_t>(style) < 4 ? style : 4u;
}
#pragma runtime_checks("", restore)
void** __fastcall find_column_node_00609510(void* tree, void*, void** output, const std::int32_t* key) {
    auto* node = field<void*>(tree, 0x0C);
    void* candidate = nullptr;
    if (node) {
        const auto wanted = *static_cast<const volatile std::int32_t*>(key);
        do {
            if (field<std::int32_t>(node, 0x10) < wanted) node = field<void*>(node, 0x0C);
            else {
                candidate = node;
                node = field<void*>(node, 0x08);
            }
        } while (node);
        if (candidate && field<std::int32_t>(candidate, 0x10) <= wanted) {
            *static_cast<void* volatile*>(output) = candidate;
            return output;
        }
    }
    *static_cast<void* volatile*>(output) = static_cast<std::uint8_t*>(tree) + 4;
    return output;
}
}
