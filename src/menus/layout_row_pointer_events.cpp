#include "layout_row_pointer_events.h"
#include <intrin.h>
namespace nr2003::menus {
// Preserve captured coordinates, public callback words, signed division, and partial results.
#pragma runtime_checks("", off)
// Main 00605A80..00605B71. Capture Y before X, then retain both through the child query.
__declspec(noinline) std::int32_t __fastcall hit_row_list_00605a80(void* rows, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(rows);
    Word selected = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
    Word candidate;
    if (static_cast<std::int32_t>(selected) >= 0 &&
        static_cast<std::int32_t>(selected) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0xAFu))) {
        const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = buffer + selected * 4u;
    } else {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
        const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = buffer + count * 4u;
    }
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word y = home[1];
    const Word x = home[0];
    if (candidate != buffer + count * 4u) {
        const Word child = *reinterpret_cast<const volatile Word*>(candidate);
        const Word table = *reinterpret_cast<const volatile Word*>(child);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x68u);
        using Query = Word (__fastcall*)(void*, Word, Word, Word);
        const Word result = reinterpret_cast<Query>(method)(reinterpret_cast<void*>(child), table, x, y);
        if (static_cast<std::int32_t>(result) >= 0) {
            selected = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
            select_file_list_row_00605a30(rows, nullptr, selected);
            return static_cast<std::int32_t>(result + 1u);
        }
    }
    if (static_cast<std::int32_t>(x) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 8u))) return -1;
    if (static_cast<std::int32_t>(x) > static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0x10u))) return -1;
    const Word top = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    if (static_cast<std::int32_t>(y) < static_cast<std::int32_t>(top)) return -1;
    if (static_cast<std::int32_t>(y) > static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0x14u))) return -1;
    const Word first = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
    const Word height = *reinterpret_cast<const volatile Word*>(self + 0x53u);
    const Word quotient = static_cast<Word>(static_cast<std::int32_t>(y - top - 1u) / static_cast<std::int32_t>(height));
    const Word row = quotient + first;
    if (static_cast<std::int32_t>(row) >= 0 &&
        static_cast<std::int32_t>(row) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0xAFu))) {
        const Word current = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = current + row * 4u;
    } else {
        const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
        const Word current = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = current + current_count * 4u;
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    const Word current = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    if (candidate != current + current_count * 4u) {
        const Word child = *reinterpret_cast<const volatile Word*>(candidate);
        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(child + 0x6Fu)) > 0) return -1;
    }
    if (row != *reinterpret_cast<const volatile Word*>(self + 0x57u)) select_file_list_row_00605a30(rows, nullptr, row);
    return 0;
}
#pragma runtime_checks("", restore)
__declspec(naked) std::uint32_t __fastcall hover_row_list_00605c30(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        push	ebx
        push	esi
        mov	esi, ecx
        push	edi
        mov	al, byte ptr [esi + 018h]
        test	al, al
        je loc_00605d4e
        mov	eax, dword ptr [esi + 05bh]
        test	eax, eax
        jl loc_00605c5a
        cmp	eax, dword ptr [esi + 0afh]
        jge loc_00605c5a
        mov	ecx, dword ptr [esi + 0bbh]
        lea	eax, [ecx + 4*eax]
        jmp loc_00605c69
    loc_00605c5a:
        mov	edx, dword ptr [esi + 0afh]
        mov	eax, dword ptr [esi + 0bbh]
        lea	eax, [eax + 4*edx]
    loc_00605c69:
        mov	ecx, dword ptr [esi + 0afh]
        mov	edx, dword ptr [esi + 0bbh]
        mov	edi, dword ptr [esp + 014h]
        mov	ebx, dword ptr [esp + 010h]
        lea	ecx, [edx + 4*ecx]
        cmp	eax, ecx
        je loc_00605c8f
        mov	eax, dword ptr [eax]
        push	edi
        push	ebx
        mov	ecx, eax
        mov	edx, dword ptr [eax]
        call	dword ptr [edx + 06ch]
    loc_00605c8f:
        cmp	ebx, dword ptr [esi + 08h]
        jl loc_00605d4e
        cmp	ebx, dword ptr [esi + 010h]
        jg loc_00605d4e
        mov	ebx, dword ptr [esi + 0ch]
        mov	ecx, dword ptr [esi + 053h]
        mov	eax, edi
        push	ebp
        sub	eax, ebx
        mov	dword ptr [esi + 047h], 00h
        dec	eax
        cdq
        idiv	ecx
        mov	ebp, eax
        lea	eax, [edi - 01h]
        cmp	eax, ebx
        jge loc_00605cf5
        mov	ecx, ebx
        xor	ebp, ebp
        sub	ecx, edi
        mov	eax, 051eb851fh
        inc	ecx
        mov	dword ptr [esi + 047h], 01h
        imul	ecx
        sar	edx, 03h
        mov	ecx, edx
        mov	eax, 05h
        shr	ecx, 01fh
        add	edx, ecx
        sub	eax, edx
        cmp	eax, 01h
        mov	dword ptr [esi + 06bh], eax
        jge loc_00605cf5
        mov	dword ptr [esi + 06bh], 01h
    loc_00605cf5:
        mov	eax, dword ptr [esi + 063h]
        cmp	ebp, eax
        jl loc_00605d36
        lea	ebp, [eax - 01h]
        imul	eax, dword ptr [esi + 053h]
        sub	edi, eax
        mov	eax, 051eb851fh
        sub	edi, ebx
        mov	dword ptr [esi + 047h], 02h
        dec	edi
        imul	edi
        sar	edx, 03h
        mov	eax, edx
        shr	eax, 01fh
        add	edx, eax
        mov	eax, 05h
        sub	eax, edx
        cmp	eax, 01h
        mov	dword ptr [esi + 06bh], eax
        jge loc_00605d36
        mov	dword ptr [esi + 06bh], 01h
    loc_00605d36:
        mov	edx, dword ptr [esi + 05fh]
        mov	eax, dword ptr [esi + 06fh]
        add	ebp, edx
        cmp	ebp, eax
        jl loc_00605d45
        lea	ebp, [eax - 01h]
    loc_00605d45:
        push	ebp
        mov	ecx, esi
        call select_file_list_popup_00605b80
        pop	ebp
    loc_00605d4e:
        pop	edi
        pop	esi
        pop	ebx
        ret	08h
    }
}
}
