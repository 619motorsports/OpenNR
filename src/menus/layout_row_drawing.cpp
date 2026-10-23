#include "layout_row_drawing.h"
#include "view_registry_renderer.h"
#include "view_manager.h"
#include "bff_draw.h"
#include "layout_text_methods.h"
#include "layout_tiled_button.h"
#include "application_profile.h"
#include "core/task_clock_math.h"
#include "core/crt_curve_math.h"
namespace nr2003::menus {
// Published viewport outputs, pending colors, and x87 operations retain the native frame.
__declspec(naked) std::uint32_t __fastcall draw_row_list_006050d0(void*, void*, std::uint32_t, std::uint32_t) {
    __asm {
        sub	esp, 05ch
        push	ebx
        push	ebp
        push	esi
        mov	esi, ecx
        lea	eax, [esp + 020h]
        push	edi
        lea	ecx, [esp + 028h]
        push	eax
        lea	edx, [esp + 030h]
        push	ecx
        lea	eax, [esp + 038h]
        push	edx
        push	eax
        call get_row_renderer_viewport_005d43a0
        add	esp, 010h
        call get_view_manager_0060ebc0
        mov	ecx, dword ptr [eax + 016h]
        mov	dword ptr [esp + 018h], ecx
        call get_view_manager_0060ebc0
        fld	dword ptr [esp + 018h]
        mov	edx, dword ptr [eax + 01ah]
        mov	eax, dword ptr [esp + 030h]
        fmul	dword ptr [row_scrollbar_width_006f97d8]
        mov	ebp, dword ptr [esp + 02ch]
        mov	dword ptr [esp + 03ch], edx
        mov	dword ptr [esp + 038h], eax
        mov	dword ptr [esp + 020h], ebp
        call nr2003::core::ftol_006c5018
        mov	edi, dword ptr [esp + 028h]
        mov	ecx, dword ptr [esi + 097h]
        mov	ebx, dword ptr [esp + 024h]
        sub	edi, eax
        cmp	ecx, 01h
        mov	dword ptr [esp + 01ch], edi
        mov	dword ptr [esp + 034h], ebx
        jne loc_00605154
        mov	eax, dword ptr [esi + 06fh]
        test	eax, eax
        je loc_006054fd
    loc_00605154:
        mov	eax, dword ptr [esi + 010h]
        mov	edx, dword ptr [esi + 08h]
        sub	eax, edx
        inc	eax
        cmp	ecx, 01h
        mov	dword ptr [esp + 014h], eax
        jne loc_0060518c
        mov	ecx, dword ptr [esi + 06fh]
        mov	edx, dword ptr [esi + 063h]
        cmp	ecx, edx
        jg loc_0060518c
        fld	dword ptr [esp + 018h]
        fmul	dword ptr [row_scrollbar_width_006f97d8]
        sub	eax, 0eh
        mov	dword ptr [esp + 014h], eax
        call nr2003::core::ftol_006c5018
        add	edi, eax
        mov	dword ptr [esp + 01ch], edi
    loc_0060518c:
        fild	dword ptr [esp + 014h]
        lea	edx, [esi + 08fh]
        push	edx
        push	ebx
        fmul	dword ptr [esp + 020h]
        sub	esp, 08h
        fstp	qword ptr [esp]
        call nr2003::core::crt_ceil_006c510e
        add	esp, 08h
        call nr2003::core::ftol_006c5018
        mov	edx, dword ptr [esp + 078h]
        push	eax
        mov	eax, dword ptr [esi + 08h]
        push	ebp
        add	eax, edx
        mov	dword ptr [esp + 054h], eax
        fild	dword ptr [esp + 054h]
        fmul	dword ptr [esp + 028h]
        call nr2003::core::ftol_006c5018
        push	eax
        call fill_registry_renderer_005d4180
        mov	eax, dword ptr [esi + 08h]
        mov	edi, dword ptr [esi + 0ch]
        mov	ecx, dword ptr [esi + 06fh]
        add	eax, 04h
        mov	dword ptr [esp + 054h], eax
        mov	eax, dword ptr [esi + 010h]
        sub	eax, 011h
        add	esp, 014h
        mov	dword ptr [esp + 048h], eax
        inc	edi
        xor	eax, eax
        test	ecx, ecx
        mov	dword ptr [esp + 010h], eax
        jle loc_006054fd
        mov	ebp, dword ptr [esi + 07bh]
        mov	edx, ebp
        mov	dword ptr [esp + 014h], ebp
        lea	ebx, [edx + 4*ecx]
        cmp	ebp, ebx
        mov	dword ptr [esp + 058h], ebx
        je loc_0060522c
    loc_00605211:
        cmp	dword ptr [ebp], 00h
        je loc_00605224
        cmp	eax, dword ptr [esi + 05fh]
        jge loc_00605224
        add	ebp, 04h
        inc	eax
        cmp	ebp, ebx
        jne loc_00605211
    loc_00605224:
        mov	dword ptr [esp + 014h], ebp
        mov	dword ptr [esp + 010h], eax
    loc_0060522c:
        mov	eax, dword ptr [esi + 063h]
        mov	edx, dword ptr [esi + 05fh]
        mov	ecx, dword ptr [esp + 01ch]
        add	eax, edx
        mov	edx, dword ptr [esp + 020h]
        mov	dword ptr [esp + 044h], eax
        mov	eax, dword ptr [esp + 034h]
        push	eax
        mov	eax, dword ptr [esp + 03ch]
        push	ecx
        push	edx
        push	eax
        call set_registry_renderer_viewport_005d4380
        add	esp, 010h
        cmp	ebp, ebx
        je loc_006054fd
        mov	ebx, dword ptr [esp + 074h]
        jmp loc_00605266
    loc_00605262:
        mov	ebp, dword ptr [esp + 014h]
    loc_00605266:
        mov	eax, dword ptr [ebp]
        test	eax, eax
        je loc_006054fd
        mov	ecx, dword ptr [esp + 010h]
        mov	edx, dword ptr [esp + 044h]
        cmp	ecx, edx
        jge loc_006054fd
        cmp	ecx, dword ptr [esi + 05bh]
        jne loc_00605376
        mov	ecx, dword ptr [esi + 087h]
        mov	edx, dword ptr [esp + 040h]
        mov	dword ptr [esp + 050h], ecx
        mov	ecx, dword ptr [esp + 070h]
        lea	eax, [edx + ecx]
        mov	edx, dword ptr [esp + 048h]
        mov	dword ptr [esp + 054h], eax
        add	eax, -02h
        mov	dword ptr [esp + 05ch], eax
        lea	eax, [edi + ebx]
        mov	dword ptr [esp + 060h], eax
        lea	eax, [edx + ecx + 01h]
        fild	dword ptr [esp + 060h]
        mov	ecx, dword ptr [esi + 053h]
        mov	dword ptr [esp + 064h], eax
        add	ecx, edi
        fmul	dword ptr [esp + 03ch]
        add	ecx, ebx
        mov	dword ptr [esp + 068h], ecx
        call nr2003::core::ftol_006c5018
        fild	dword ptr [esp + 068h]
        mov	ebp, eax
        fmul	dword ptr [esp + 03ch]
        call nr2003::core::ftol_006c5018
        mov	ecx, dword ptr [esp + 020h]
        cmp	ebp, ecx
        jge loc_006052f2
        cmp	eax, ecx
        jl loc_00605345
        mov	ebp, ecx
    loc_006052f2:
        cmp	eax, ecx
        jge loc_006052f8
        mov	eax, ecx
    loc_006052f8:
        sub	eax, ebp
        lea	edx, [esi + 08bh]
        inc	eax
        push	edx
        mov	edx, dword ptr [esp + 060h]
        push	eax
        mov	eax, dword ptr [esp + 06ch]
        sub	esp, 08h
        sub	eax, edx
        inc	eax
        mov	dword ptr [esp + 05ch], eax
        fild	dword ptr [esp + 05ch]
        fmul	dword ptr [esp + 028h]
        fstp	qword ptr [esp]
        call nr2003::core::crt_ceil_006c510e
        add	esp, 08h
        call nr2003::core::ftol_006c5018
        fild	dword ptr [esp + 064h]
        push	eax
        push	ebp
        fmul	dword ptr [esp + 028h]
        call nr2003::core::ftol_006c5018
        push	eax
        call fill_registry_renderer_005d4180
        add	esp, 014h
    loc_00605345:
        mov	eax, dword ptr [esp + 014h]
        mov	ebp, dword ptr [esi + 093h]
        mov	ecx, dword ptr [eax]
        mov	eax, dword ptr [esp + 050h]
        push	ecx
        push	ecx
        mov	edx, esp
        push	eax
        push	edx
        call parse_layout_color_005fa970
        add	esp, 08h
        mov	ecx, ebp
        call layout_font_top_006029c0
        mov	ecx, dword ptr [esp + 05ch]
        add	eax, edi
        add	eax, ebx
        push	eax
        push	ecx
        jmp loc_006053a7
    loc_00605376:
        mov	ebp, dword ptr [esi + 093h]
        push	eax
        mov	eax, dword ptr [esi + 083h]
        push	ecx
        mov	edx, esp
        push	eax
        push	edx
        call parse_layout_color_005fa970
        add	esp, 08h
        mov	ecx, ebp
        call layout_font_top_006029c0
        mov	ecx, dword ptr [esp + 078h]
        add	eax, edi
        add	eax, ebx
        push	eax
        mov	eax, dword ptr [esp + 04ch]
        add	eax, ecx
        push	eax
    loc_006053a7:
        mov	ecx, ebp
        call draw_bff_text_005fa340
        cmp	dword ptr [esi + 097h], 01h
        jne loc_006054d8
        mov	ebp, dword ptr [esi + 0c3h]
        test	ebp, ebp
        je loc_006054d8
        mov	eax, dword ptr [esi + 0c7h]
        test	eax, eax
        je loc_006054d8
        mov	eax, dword ptr [esi + 05fh]
        mov	ecx, dword ptr [esp + 010h]
        cmp	ecx, eax
        jne loc_00605453
        test	eax, eax
        je loc_00605453
        mov	edx, dword ptr [esp + 024h]
        mov	eax, dword ptr [esp + 028h]
        mov	ecx, dword ptr [esp + 02ch]
        push	edx
        mov	edx, dword ptr [esp + 034h]
        push	eax
        push	ecx
        push	edx
        call set_registry_renderer_viewport_005d4380
        mov	ebp, dword ptr [ebp + 0ch]
        push	ebp
        call bitmap_width_0061a8c0
        mov	edx, dword ptr [esi + 08h]
        mov	ecx, eax
        mov	eax, dword ptr [esi + 010h]
        push	00h
        sub	eax, edx
        push	00h
        add	eax, edx
        mov	edx, dword ptr [esp + 08ch]
        add	eax, edx
        mov	edx, dword ptr [esi + 0ch]
        push	00h
        sub	eax, ecx
        push	00h
        push	00h
        add	edx, ebx
        inc	eax
        push	ebp
        push	edx
        push	eax
        call draw_scaled_tiled_bitmap_0061a920
        mov	eax, dword ptr [esp + 068h]
        mov	ecx, dword ptr [esp + 050h]
        mov	edx, dword ptr [esp + 054h]
        push	eax
        mov	eax, dword ptr [esp + 070h]
        push	ecx
        push	edx
        push	eax
        call set_registry_renderer_viewport_005d4380
        add	esp, 044h
    loc_00605453:
        mov	eax, dword ptr [esp + 044h]
        mov	edx, dword ptr [esp + 010h]
        lea	ecx, [eax - 01h]
        cmp	edx, ecx
        jne loc_006054d8
        cmp	eax, dword ptr [esi + 06fh]
        je loc_006054d8
        mov	edx, dword ptr [esp + 024h]
        mov	eax, dword ptr [esp + 028h]
        mov	ecx, dword ptr [esp + 02ch]
        push	edx
        mov	edx, dword ptr [esp + 034h]
        push	eax
        push	ecx
        push	edx
        call set_registry_renderer_viewport_005d4380
        mov	eax, dword ptr [esi + 0c7h]
        mov	ebp, dword ptr [eax + 0ch]
        push	ebp
        call bitmap_width_0061a8c0
        mov	edx, dword ptr [esi + 08h]
        mov	ecx, eax
        mov	eax, dword ptr [esi + 010h]
        push	00h
        sub	eax, edx
        push	00h
        add	eax, edx
        mov	edx, dword ptr [esp + 08ch]
        add	eax, edx
        push	00h
        sub	eax, ecx
        push	00h
        push	00h
        lea	edx, [edi + ebx]
        inc	eax
        push	ebp
        push	edx
        push	eax
        call draw_scaled_tiled_bitmap_0061a920
        mov	eax, dword ptr [esp + 068h]
        mov	ecx, dword ptr [esp + 050h]
        mov	edx, dword ptr [esp + 054h]
        push	eax
        mov	eax, dword ptr [esp + 070h]
        push	ecx
        push	edx
        push	eax
        call set_registry_renderer_viewport_005d4380
        add	esp, 044h
    loc_006054d8:
        mov	eax, dword ptr [esi + 053h]
        mov	ebp, dword ptr [esp + 010h]
        mov	ecx, dword ptr [esp + 058h]
        add	edi, eax
        mov	eax, dword ptr [esp + 014h]
        inc	ebp
        add	eax, 04h
        mov	dword ptr [esp + 010h], ebp
        cmp	eax, ecx
        mov	dword ptr [esp + 014h], eax
        jne loc_00605262
    loc_006054fd:
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 05ch
        ret	08h
    }
}
__declspec(naked) std::uint32_t __cdecl get_row_renderer_viewport_005d43a0(std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*) {
    __asm {
        mov	edx, dword ptr [esp + 010h]
        mov	ecx, dword ptr [renderer_00f5e874]
        push	edx
        mov	edx, dword ptr [esp + 010h]
        mov	eax, dword ptr [ecx]
        push	edx
        mov	edx, dword ptr [esp + 010h]
        push	edx
        mov	edx, dword ptr [esp + 010h]
        push	edx
        call	dword ptr [eax + 054h]
        _emit 0c3h
    }
}
}
