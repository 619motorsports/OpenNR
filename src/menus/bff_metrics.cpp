#include "bff_metrics.h"
#include <intrin.h>
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::_ftol;
static const float four = 4.0f;

__declspec(naked) std::int32_t __fastcall glyph_advance_005fa480(BffResource*, void*, std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        sub esp, 01ch
        lea edx, [esp]
        push eax
        push edx
        call copy_bff_glyph_005fa1a0
        fld dword ptr [esp + 6]
        fadd dword ptr [esp + 2]
        fmul four
        call _ftol
        mov ecx, eax
        cdq
        and edx, 3
        add eax, edx
        sar eax, 2
        test cl, 3
        jz advance_done
        inc eax
    advance_done:
        add esp, 01ch
        ret 4
    }
}

std::int32_t __fastcall byte_advance_005fa4c0(BffResource* object, void*, std::int8_t character) {
    return glyph_advance_005fa480(object, nullptr, static_cast<std::uint16_t>(static_cast<std::int16_t>(character)));
}

__declspec(naked) std::int32_t __fastcall text_width_005fa4d0(BffResource*, void*,
    const std::uint16_t*, std::int32_t, std::uint32_t) {
    __asm {
        sub esp, 064h
        push ebx
        push ebp
        mov ebp, [esp + 070h]
        push esi
        xor esi, esi
        push edi
        cmp ebp, esi
        mov edi, ecx
        mov dword ptr [esp + 010h], 0
        mov [esp + 014h], esi
        jz width_finish
    width_next:
        mov bx, word ptr [ebp]
        test bx, bx
        jz width_finish
        mov eax, [esp + 07ch]
        test eax, eax
        jz width_glyph
        cmp [esp + 014h], eax
        jge width_finish
    width_glyph:
        lea eax, [esp + 03ch]
        push ebx
        push eax
        mov ecx, edi
        call copy_bff_glyph_005fa1a0
        test esi, esi
        jz width_no_pairs
        mov si, word ptr [esi]
        lea ecx, [esp + 05ah]
        push esi
        push ecx
        mov ecx, edi
        call copy_bff_glyph_005fa1a0
        cmp word ptr [eax + 010h], 0
        jz width_no_pairs
        lea edx, [esp + 020h]
        push esi
        push edx
        mov ecx, edi
        call copy_bff_glyph_005fa1a0
        mov ecx, [esp + 030h]
        and ecx, 0ffffh
        jle width_no_pairs
        mov eax, [esp + 032h]
        fld dword ptr [esp + 010h]
    width_pairs:
        cmp word ptr [eax], bx
        jne width_pair_next
        fadd dword ptr [eax + 2]
    width_pair_next:
        add eax, 6
        dec ecx
        jnz width_pairs
        fst dword ptr [esp + 010h]
        jmp width_spacing
    width_no_pairs:
        fld dword ptr [esp + 010h]
    width_spacing:
        cmp ebp, [esp + 078h]
        je width_last_mode
        fadd dword ptr [esp + 03eh]
        fst dword ptr [esp + 010h]
    width_last_mode:
        mov al, [esp + 080h]
        test al, al
        jz width_normal
        mov eax, [edi + 030h]
        test eax, eax
        jz width_normal
        cmp word ptr [ebp + 2], 0
        jne width_normal
        mov esi, [eax]
        push ebx
        mov ecx, edi
        fstp st(0)
        call bff_glyph_index_005fa180
        mov ecx, [edi + 030h]
        push eax
        call dword ptr [esi + 0ch]
        mov [esp + 018h], eax
        mov dword ptr [esp + 01ch], 0
        fild qword ptr [esp + 018h]
        fadd dword ptr [esp + 010h]
        fstp dword ptr [esp + 010h]
        jmp width_advance
    width_normal:
        fld dword ptr [esp + 042h]
        fadd st(0), st(1)
        fstp dword ptr [esp + 010h]
        fstp st(0)
    width_advance:
        mov ecx, [esp + 014h]
        mov esi, ebp
        add ebp, 2
        inc ecx
        test ebp, ebp
        mov [esp + 014h], ecx
        jnz width_next
    width_finish:
        fld dword ptr [esp + 010h]
        fmul four
        call _ftol
        mov ecx, eax
        pop edi
        cdq
        and edx, 3
        pop esi
        add eax, edx
        pop ebp
        sar eax, 2
        test cl, 3
        pop ebx
        jz width_return
        inc eax
    width_return:
        add esp, 064h
        ret 0ch
    }
}

__declspec(naked) std::int32_t __fastcall text_position_005fa620(BffResource*, void*,
    const std::uint16_t*, std::int32_t) {
    __asm {
        mov eax, [esp + 8]
        sub esp, 05ch
        push ebx
        push ebp
        push esi
        xor esi, esi
        cmp eax, esi
        push edi
        mov ebp, ecx
        jg position_begin
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        add esp, 05ch
        ret 8
    position_begin:
        mov edi, [esp + 070h]
        mov dword ptr [esp + 014h], 0
        cmp edi, esi
        mov [esp + 010h], esi
        jz position_finish
    position_next:
        mov bx, word ptr [edi]
        test bx, bx
        jz position_finish
        lea eax, [esp + 018h]
        push ebx
        push eax
        mov ecx, ebp
        call copy_bff_glyph_005fa1a0
        test esi, esi
        jz position_no_pairs
        mov si, word ptr [esi]
        lea ecx, [esp + 052h]
        push esi
        push ecx
        mov ecx, ebp
        call copy_bff_glyph_005fa1a0
        cmp word ptr [eax + 010h], 0
        jz position_no_pairs
        lea edx, [esp + 034h]
        push esi
        push edx
        mov ecx, ebp
        call copy_bff_glyph_005fa1a0
        mov ecx, [esp + 044h]
        and ecx, 0ffffh
        jle position_no_pairs
        mov eax, [esp + 046h]
        fld dword ptr [esp + 014h]
    position_pairs:
        cmp word ptr [eax], bx
        jne position_pair_next
        fadd dword ptr [eax + 2]
    position_pair_next:
        add eax, 6
        dec ecx
        jnz position_pairs
        jmp position_compare
    position_no_pairs:
        fld dword ptr [esp + 014h]
    position_compare:
        fild dword ptr [esp + 074h]
        fld st(1)
        fcomp st(1)
        fnstsw ax
        test ah, 041h
        jp position_pop
        fld dword ptr [esp + 01eh]
        fadd dword ptr [esp + 01ah]
        fadd st(0), st(2)
        fxch st(1)
        fcompp
        fnstsw ax
        test ah, 5
        jp position_spacing
        fild dword ptr [esp + 074h]
        fld st(0)
        fsub st(0), st(2)
        fld dword ptr [esp + 01eh]
        fadd dword ptr [esp + 01ah]
        fadd st(0), st(3)
        fsub st(0), st(2)
        fcompp
        fnstsw ax
        fstp st(0)
        and eax, 0100h
        mov eax, [esp + 010h]
        fstp st(0)
        jz position_return
        pop edi
        pop esi
        pop ebp
        inc eax
        pop ebx
        add esp, 05ch
        ret 8
    position_pop:
        fstp st(0)
    position_spacing:
        cmp edi, [esp + 070h]
        je position_advance
        fadd dword ptr [esp + 01ah]
    position_advance:
        fld dword ptr [esp + 01eh]
        mov ecx, [esp + 010h]
        mov esi, edi
        fadd st(0), st(1)
        add edi, 2
        inc ecx
        test edi, edi
        mov [esp + 010h], ecx
        fstp dword ptr [esp + 014h]
        fstp st(0)
        jnz position_next
    position_finish:
        mov eax, [esp + 010h]
    position_return:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 05ch
        ret 8
    }
}

// Main 005FAA60..005FAA85 captures both public homes before the first output store.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) void __cdecl widen_font_bytes_005faa60(std::uint16_t*, const std::uint8_t*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word input = homes[1];
    Word output = homes[0];
    auto value = *reinterpret_cast<const volatile std::uint8_t*>(input);
    if (value != 0) {
        do {
            *reinterpret_cast<volatile std::uint16_t*>(output) = value;
            value = *reinterpret_cast<const volatile std::uint8_t*>(input + 1u);
            output += 2u;
            ++input;
        } while (value != 0);
    }
    *reinterpret_cast<volatile std::uint16_t*>(output) = 0;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

std::int32_t __fastcall byte_text_position_005fa760(BffResource* object, void*, const char* text, std::int32_t position) {
    std::uint16_t wide[4096];
    if (text == nullptr) return 0;
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_position_005fa620(object, nullptr, wide, position);
}

std::int32_t __fastcall byte_text_width_005fa7b0(BffResource* object, void*, const char* text,
    std::int32_t limit, std::uint32_t bitmap_extent) {
    std::uint16_t wide[4096];
    if (text == nullptr) return 0;
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_width_005fa4d0(object, nullptr, wide, limit, bitmap_extent);
}

}
