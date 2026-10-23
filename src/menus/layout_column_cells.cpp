#include "layout_column_cells.h"
#include "layout_text_methods.h"
#include "view_tables.h"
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
__declspec(naked) std::uint32_t __fastcall update_column_cell_00607a10(void*, void*, std::int32_t, std::int32_t, const std::uint16_t*, std::int32_t) {
    __asm {
        sub	esp, 08h
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	eax, dword ptr [esi + 047h]
        lea	ecx, [esi + 047h]
        test	eax, eax
        je loc_00607a47
        mov	eax, dword ptr [esp + 01ch]
        mov	edx, dword ptr [ecx + 0ch]
        mov	dword ptr [esp + 0ch], eax
        mov	eax, dword ptr [edx + 014h]
        lea	edx, [esp + 0ch]
        mov	dword ptr [esp + 010h], eax
        lea	eax, [esp + 01ch]
        push	edx
        push	eax
        call find_column_node_00609510
        mov	edi, dword ptr [eax]
        jmp loc_00607a4a
    loc_00607a47:
        lea	edi, [ecx + 04h]
    loc_00607a4a:
        lea	eax, [esi + 04bh]
        cmp	edi, eax
        je loc_00607aa8
        mov	ecx, dword ptr [esp + 018h]
        push	ecx
        mov	ecx, dword ptr [edi + 014h]
        call find_column_cell_006074c0
        mov	ebx, eax
        test	ebx, ebx
        je loc_00607a83
        mov	edx, dword ptr [ebx]
        mov	eax, dword ptr [esp + 020h]
        push	edx
        push	eax
        call equal_layout_text_005faa90
        add	esp, 08h
        test	al, al
        je loc_00607a83
        mov	ecx, dword ptr [esp + 024h]
        mov	eax, dword ptr [ebx + 04h]
        cmp	ecx, eax
        je loc_00607aa8
    loc_00607a83:
        mov	edx, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [edx + 08h]
        mov	eax, dword ptr [esp + 024h]
        mov	ecx, dword ptr [esp + 020h]
        mov	edx, dword ptr [esp + 018h]
        push	eax
        push	ecx
        mov	ecx, dword ptr [edi + 014h]
        push	edx
        call replace_column_cell_006073e0
        mov	eax, dword ptr [esi]
        mov	ecx, esi
        call	dword ptr [eax + 08h]
    loc_00607aa8:
        pop	edi
        pop	esi
        pop	ebx
        add	esp, 08h
        ret	010h
    }
}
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
__declspec(naked) std::uint32_t __fastcall replace_column_cell_006073e0(void*, void*, std::int32_t, const std::uint16_t*, std::int32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        push	ebx
        push	esi
        push	edi
        test	eax, eax
        jl loc_006073f0
        cmp	eax, dword ptr [ecx + 0ch]
        jl loc_006073f3
    loc_006073f0:
        mov	eax, dword ptr [ecx + 0ch]
    loc_006073f3:
        mov	edx, dword ptr [ecx + 018h]
        lea	ebx, [edx + 4*eax]
        mov	eax, dword ptr [ecx + 0ch]
        mov	ecx, edx
        lea	edx, [ecx + 4*eax]
        cmp	ebx, edx
        je loc_006074af
        mov	esi, dword ptr [ebx]
        test	esi, esi
        je loc_0060742b
        mov	eax, dword ptr [esi]
        test	eax, eax
        je loc_0060741e
        push	eax
        call mem_free_005cfccc
        add	esp, 04h
    loc_0060741e:
        test	esi, esi
        je loc_0060742b
        push	esi
        call mem_free_005cfccc
        add	esp, 04h
    loc_0060742b:
        mov	edi, dword ptr [esp + 014h]
        mov	dword ptr [ebx], 00h
        test	edi, edi
        je loc_006074af
        cmp	word ptr [edi], 00h
        je loc_006074af
        lea	eax, [esp + 010h]
        push	08h
        push	eax
        call mem_allocate_005cfce4
        mov	ecx, dword ptr [esp + 018h]
        mov	esi, eax
        add	esp, 08h
        neg	esi
        sbb	esi, esi
        and	esi, ecx
        test	esi, esi
        mov	dword ptr [ebx], esi
        je loc_006074af
        push	edi
        call layout_text_length_005fa9d0
        lea	eax, [eax + eax + 02h]
        lea	ecx, [esp + 014h]
        push	eax
        push	ecx
        call mem_allocate_005cfce4
        mov	edx, dword ptr [esp + 01ch]
        add	esp, 0ch
        neg	eax
        sbb	eax, eax
        and	eax, edx
        test	eax, eax
        mov	dword ptr [esi], eax
        je loc_00607492
        push	edi
        push	eax
        call copy_layout_text_005fa9f0
        add	esp, 08h
    loc_00607492:
        mov	eax, dword ptr [esp + 018h]
        test	eax, eax
        jl loc_006074a8
        cmp	eax, 04h
        jge loc_006074a8
        mov	dword ptr [esi + 04h], eax
        pop	edi
        pop	esi
        pop	ebx
        ret	0ch
    loc_006074a8:
        mov	dword ptr [esi + 04h], 04h
    loc_006074af:
        pop	edi
        pop	esi
        pop	ebx
        ret	0ch
    }
}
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
