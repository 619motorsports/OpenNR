#include "bff_draw.h"
#include "view_manager.h"
#include "graphics/main_bitmap.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall draw_bff_glyph_005fa2b0(BffResource*, void*,
    std::int32_t, std::int32_t, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 8
        fild dword ptr [esp + 0ch]
        push esi
        push edi
        mov esi, ecx
        fstp dword ptr [esp + 0ch]
        fild dword ptr [esp + 018h]
        fstp dword ptr [esp + 8]
        call get_view_manager_0060ebc0
        mov eax, [eax + 016h]
        mov [esp + 018h], eax
        call get_view_manager_0060ebc0
        mov ecx, [eax + 01ah]
        mov edx, [esi + 030h]
        push 0
        push 0
        mov edi, [edx]
        push 0
        mov [esp + 020h], ecx
        push 0
        mov eax, ecx
        mov ecx, [esp + 028h]
        push 0
        push eax
        push ecx
        push ecx
        lea edx, [esp + 03ch]
        mov ecx, esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        fld dword ptr [esp + 034h]
        fmul dword ptr [esp + 028h]
        sub esp, 8
        mov eax, [esp + 048h]
        mov ecx, esi
        fstp dword ptr [esp + 4]
        fld dword ptr [esp + 040h]
        fmul dword ptr [esp + 034h]
        fstp dword ptr [esp]
        push eax
        call bff_glyph_index_005fa180
        mov ecx, [esi + 030h]
        push eax
        call dword ptr [edi + 8]
        pop edi
        pop esi
        add esp, 8
        ret 010h
    }
}

__declspec(naked) void __fastcall draw_bff_text_005fa340(BffResource*, void*,
    std::int32_t, std::int32_t, const std::uint16_t*, std::uint32_t) {
    __asm {
        sub esp, 04ch
        push ebx
        push ebp
        push esi
        push edi
        mov edi, [esp + 06ch]
        mov esi, ecx
        mov dword ptr [esp + 010h], 0
        xor ebx, ebx
        call get_view_manager_0060ebc0
        mov eax, [eax + 016h]
        mov [esp + 018h], eax
        call get_view_manager_0060ebc0
        mov ecx, [eax + 01ah]
        test edi, edi
        mov [esp + 014h], ecx
        jz text_done
    text_next:
        mov bp, [edi]
        test bp, bp
        jz text_done
        lea edx, [esp + 024h]
        push ebp
        push edx
        mov ecx, esi
        call copy_bff_glyph_005fa1a0
        test ebx, ebx
        jz text_no_pairs
        cmp word ptr [esp + 034h], 0
        jz text_no_pairs
        mov ax, [ebx]
        lea ecx, [esp + 040h]
        push eax
        push ecx
        mov ecx, esi
        call copy_bff_glyph_005fa1a0
        mov ecx, [esp + 050h]
        and ecx, 0ffffh
        jle text_no_pairs
        mov eax, [esp + 052h]
        fld dword ptr [esp + 010h]
    text_pair:
        cmp [eax], bp
        jne text_pair_next
        fadd dword ptr [eax + 2]
    text_pair_next:
        add eax, 6
        dec ecx
        jnz text_pair
        fst dword ptr [esp + 010h]
        jmp text_position
    text_no_pairs:
        fld dword ptr [esp + 010h]
    text_position:
        cmp edi, [esp + 06ch]
        je text_draw
        fadd dword ptr [esp + 026h]
        fst dword ptr [esp + 010h]
    text_draw:
        fild dword ptr [esp + 060h]
        mov eax, [esp + 014h]
        mov edx, [esi + 030h]
        mov ecx, [esp + 018h]
        push 0
        fadd st, st(1)
        mov ebx, [edx]
        push 0
        push 0
        push 0
        push 0
        push eax
        fstp dword ptr [esp + 038h]
        push ecx
        push ecx
        fstp st(0)
        fild dword ptr [esp + 084h]
        lea edx, [esp + 088h]
        mov ecx, esp
        push edx
        fstp dword ptr [esp + 040h]
        call BitmapColorView::copy_bitmap_color_00446e70
        fld dword ptr [esp + 03ch]
        fmul dword ptr [esp + 034h]
        sub esp, 8
        mov ax, [edi]
        mov ecx, esi
        fstp dword ptr [esp + 4]
        fld dword ptr [esp + 048h]
        fmul dword ptr [esp + 040h]
        fstp dword ptr [esp]
        push eax
        call bff_glyph_index_005fa180
        mov ecx, [esi + 030h]
        push eax
        call dword ptr [ebx + 8]
        fld dword ptr [esp + 02ah]
        fadd dword ptr [esp + 010h]
        mov ebx, edi
        add edi, 2
        fstp dword ptr [esp + 010h]
        jne text_next
    text_done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 04ch
        ret 010h
    }
}

}
