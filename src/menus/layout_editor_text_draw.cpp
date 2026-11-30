#include "layout_editor_internal.h"

#include "bff_draw.h"
#include "bff_input.h"
#include "bff_metrics.h"
#include "core/crt_curve_math.h"
#include "core/crt_heap_startup.h"
#include "layout_controls.h"
#include "layout_text_methods.h"
#include "layout_tiled_button.h"
#include "view_manager.h"

namespace nr2003::menus {
extern "C" std::int64_t __cdecl ftol_006c5018();

// Main [005D4280,005D42A8). The caller's five words survive the virtual call;
// renderer slot 32 consumes its own five pushed copies with RET 14h.
__declspec(naked) void __cdecl draw_registry_renderer_line_005d4280(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t, const void*) {
    __asm {
        mov edx, [esp + 14h]
        mov ecx, renderer_00f5e874
        push edx
        mov edx, [esp + 14h]
        mov eax, [ecx]
        push edx
        mov edx, [esp + 14h]
        push edx
        mov edx, [esp + 14h]
        push edx
        mov edx, [esp + 14h]
        push edx
        call dword ptr [eax + 80h]
        ret
    }
}

// Main [006180D0,00618378). Slot +54 of the nested table 006FA780.
// ECX is the editor; RET 8 consumes the two incoming origin words. At the
// stable frame base after four saved registers, x/y are at +2134h/+2138h;
// the pending BFF arguments move those homes to +213Ch/+2140h.
// The 256-byte row and 4096-word widened row start at +30h/+130h.
__declspec(naked) void __fastcall draw_layout_editor_text_006180d0(
    void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        mov eax, 2120h
        call core::crt_stack_probe_006c5af0
        push ebx
        push ebp
        mov ebp, ecx
        push esi
        xor esi, esi
        push edi
        mov eax, [ebp + 88h]
        mov edx, [ebp + 0Ch]
        mov ebx, [ebp + 68h]
        mov ecx, [ebp + 8]
        add edx, eax
        mov eax, [ebp + 54h]
        cmp eax, esi
        mov [esp + 1Ch], ebx
        mov [esp + 24h], esi
        mov [esp + 28h], esi
        mov byte ptr [esp + 13h], 0
        mov [esp + 20h], edx
        je capture_caret_flag
        // Optional bitmap at (origin X + left, origin Y + top + pixel scroll).
        push esi
        push esi
        push esi
        push esi
        push esi
        push eax
        mov eax, [esp + 2150h]
        add eax, edx
        mov edx, [esp + 214Ch]
        add edx, ecx
        push eax
        push edx
        call draw_scaled_tiled_bitmap_0061a920
        add esp, 20h
    capture_caret_flag:
        mov al, [ebp + 4Fh]
        mov [esp + 12h], al
    draw_row:
        mov eax, [ebx + 0Ch]
        test eax, eax
        je buffer_end
        mov ecx, [eax]
        mov [esp + 18h], ecx
        jmp collect_row
    buffer_end:
        mov eax, [ebp + 47h]
        mov edx, [eax + 0Ch]
        mov [esp + 18h], edx
    collect_row:
        mov ecx, [ebx]
        mov eax, [esp + 18h]
        cmp ecx, eax
        lea esi, [esp + 30h]
        mov [esp + 14h], ecx
        jge align_row
        mov eax, [ebp + 47h]
        mov edx, [eax + 1Eh]
        mov edi, [eax + 4]
        mov [esp + 2Ch], edx
    collect_byte:
        mov edx, [esp + 2Ch]
        mov eax, ecx
        cmp ecx, edx
        jl read_byte
        mov eax, [ebp + 47h]
        mov eax, [eax + 26h]
        add eax, ecx
    read_byte:
        test edi, edi
        je missing_byte
        mov edx, [ebp + 47h]
        cmp eax, [edx + 11h]
        jge missing_byte
        mov al, [edi + eax]
        jmp filter_byte
    missing_byte:
        xor al, al
    filter_byte:
        cmp al, 0Ah
        mov [esi], al
        je next_byte
        cmp al, 0Dh
        je next_byte
        inc esi
    next_byte:
        mov eax, [esp + 18h]
        inc ecx
        cmp ecx, eax
        jl collect_byte
    align_row:
        // 1: right; 2: signed truncation toward zero of half the remaining width.
        mov eax, [ebp + 84h]
        mov ecx, [ebp + 8]
        mov byte ptr [esi], 0
        mov edx, [ebx + 4]
        dec eax
        mov esi, ecx
        je right_align
        dec eax
        jne widen_row
        mov eax, [ebp + 4Bh]
        sub eax, edx
        cdq
        sub eax, edx
        mov esi, eax
        sar esi, 1
        jmp add_left
    right_align:
        mov esi, [ebp + 4Bh]
        sub esi, edx
    add_left:
        add esi, ecx
    widen_row:
        lea eax, [esp + 30h]
        lea ecx, [esp + 130h]
        push eax
        push ecx
        call widen_font_bytes_005faa60
        mov eax, [ebp + 5Ch]
        add esp, 8
        // Leave the wide pointer and packed color pending across the font-top
        // call. Native 005FA340 homes are x, y, packed color, wide pointer.
        lea edx, [esp + 130h]
        push edx
        push ecx
        mov ecx, esp
        push eax
        push ecx
        call parse_layout_color_005fa970
        mov edi, [ebp + 58h]
        add esp, 8
        mov ecx, edi
        call layout_font_top_006029c0
        mov edx, [esp + 2140h]
        mov ecx, [esp + 28h]
        add eax, edx
        mov edx, [esp + 213Ch]
        add eax, ecx
        mov ecx, edi
        push eax
        lea eax, [esi + edx]
        push eax
        call draw_bff_text_005fa340
        mov al, [esp + 12h]
        test al, al
        je advance_row
        cmp ebx, [ebp + 64h]
        jne advance_row
        // Translate the gap cursor with a strict > comparison, temporarily
        // terminate the byte row at that logical column, and restore the byte.
        mov ecx, [ebp + 47h]
        mov eax, [ecx + 8]
        mov edx, [ecx + 1Eh]
        cmp eax, edx
        jle caret_prefix
        sub eax, [ecx + 26h]
    caret_prefix:
        mov edx, [esp + 14h]
        push 0
        sub eax, edx
        lea ecx, [esp + 34h]
        push 0
        push ecx
        mov bl, [esp + eax + 3Ch]
        mov ecx, [ebp + 58h]
        lea edi, [esp + eax + 3Ch]
        mov byte ptr [edi], 0
        call byte_text_width_005fa7b0
        mov edx, [esp + 20h]
        add eax, esi
        mov [edi], bl
        mov ebx, [esp + 1Ch]
        mov [esp + 24h], eax
        mov [esp + 28h], edx
    advance_row:
        mov eax, [ebp + 7Ch]
        mov ecx, [esp + 20h]
        add ecx, eax
        mov eax, [ebp + 6Ch]
        cmp ebx, eax
        mov [esp + 20h], ecx
        jne check_extra_row
        // The inclusive visible tail admits just one extra row if displaced
        // by a partial scroll. Pixel clipping is the registry's viewport.
        mov eax, [ebp + 88h]
        test eax, eax
        je check_draw_caret
        mov eax, [ebx + 0Ch]
        test eax, eax
        je check_draw_caret
        mov [esp + 1Ch], eax
        mov byte ptr [esp + 13h], 1
        mov ebx, eax
        jmp draw_row
    check_extra_row:
        mov al, [esp + 13h]
        test al, al
        jne check_draw_caret
        mov ecx, [ebx + 0Ch]
        mov [esp + 1Ch], ecx
        mov ebx, ecx
        jmp draw_row
    check_draw_caret:
        // This tests only the latched flag, not whether the caret row was
        // encountered. The saved coordinates default to zero in that case.
        mov al, [esp + 12h]
        test al, al
        je draw_done
        call get_view_manager_0060ebc0
        mov esi, eax
        call get_view_manager_0060ebc0
        mov edx, [eax + 1Ah]
        mov eax, [esp + 2134h]
        mov ecx, [esp + 24h]
        sub esp, 8
        add eax, ecx
        mov [esp + 20h], edx
        mov [esp + 1Ch], eax
        // x = ceil((origin X + caret X) * scale X), through a qword home.
        fild dword ptr [esp + 1Ch]
        fmul dword ptr [esi + 16h]
        fstp qword ptr [esp]
        call core::crt_ceil_006c510e
        call ftol_006c5018
        mov esi, eax
        mov eax, [ebp + 58h]
        mov ebx, [esp + 30h]
        mov edx, [eax + 10h]
        mov edi, [eax + 0Ch]
        add edx, edi
        mov edi, [esp + 2140h]
        add edx, edi
        add edx, ebx
        mov [esp + 1Ch], edx
        // y1 = ceil((origin Y + caret Y + font ascent + descent) * scale Y).
        fild dword ptr [esp + 1Ch]
        fmul dword ptr [esp + 20h]
        fstp qword ptr [esp]
        call core::crt_ceil_006c510e
        call ftol_006c5018
        add edi, ebx
        add ebp, 50h
        mov [esp + 1Ch], edi
        push ebp
        // y0 = trunc((origin Y + caret Y) * scale Y) from live ST0.
        fild dword ptr [esp + 20h]
        push eax
        push esi
        fmul dword ptr [esp + 2Ch]
        call ftol_006c5018
        push eax
        push esi
        call draw_registry_renderer_line_005d4280
        add esp, 1Ch
    draw_done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 2120h
        ret 8
    }
}
} // namespace nr2003::menus
