#include "bff_draw.h"
#include "graphics/main_bitmap.h"
#include "graphics/startup_window.h"
#include "layout_text_methods.h"
#include "layout_tiled_button.h"
#include "view_manager.h"
#include <cstdint>

namespace nr2003::menus {
extern "C" std::int64_t __cdecl ftol_006c5018();

// These packets expose caller words, pending arguments, and the native x87
// sequence.
__declspec(naked) void __cdecl tile_button_surface_0060cc60(void *, void *) {
  __asm {
        sub	esp, 08h
        push	ebx
        push	ebp
        mov	ebp, dword ptr [esp + 018h]
        push	esi
        push	edi
        push	ebp
        call bitmap_width_0061a8c0
        push	ebp
        mov	dword ptr [esp + 018h], eax
        call bitmap_height_0061a8d0
        mov	edi, dword ptr [esp + 024h]
        mov	dword ptr [esp + 01ch], eax
        push	edi
        call bitmap_width_0061a8c0
        push	edi
        mov	dword ptr [esp + 030h], eax
        call bitmap_height_0061a8d0
        add	esp, 0ch
        mov	dword ptr [esp + 020h], eax
        mov	eax, esp
        xor	ebx, ebx
        push	edi
        xor	esi, esi
        mov	byte ptr [eax], bl
        mov	byte ptr [eax + 01h], bl
        mov	byte ptr [eax + 02h], bl
        mov	byte ptr [eax + 03h], -01h
        call clear_tiled_surface_0061a9d0
        mov	eax, dword ptr [esp + 024h]
        add	esp, 08h
        test	eax, eax
        jle loc_0060cceb
    loc_0060ccbd:
        cmp	esi, dword ptr [esp + 020h]
        jge loc_0060ccdd
    loc_0060ccc3:
        push	ebp
        push	ebx
        push	esi
        push	edi
        call copy_tiled_surface_0061a910
        mov	ecx, dword ptr [esp + 020h]
        mov	eax, dword ptr [esp + 030h]
        add	esi, ecx
        add	esp, 010h
        cmp	esi, eax
        jl loc_0060ccc3
    loc_0060ccdd:
        mov	ecx, dword ptr [esp + 014h]
        mov	eax, dword ptr [esp + 01ch]
        add	ebx, ecx
        cmp	ebx, eax
        jl loc_0060ccbd
    loc_0060cceb:
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        add	esp, 08h
        ret
  }
}
__declspec(naked) void __fastcall
draw_tiled_sprite_0060ab30(void *, void *, std::uint32_t, std::uint32_t) {
  __asm {
        push	ebx
        mov	ebx, dword ptr [esp + 08h]
        push	ebp
        mov	ebp, dword ptr [esp + 010h]
        push	esi
        push	edi
        mov	esi, ecx
        push	00h
        push	00h
        push	00h
        mov	ecx, dword ptr [esi + 0ch]
        mov	eax, dword ptr [esi + 05fh]
        mov	edx, dword ptr [esi + 08h]
        push	00h
        push	00h
        add	ecx, ebp
        push	eax
        add	edx, ebx
        push	ecx
        push	edx
        call draw_scaled_tiled_bitmap_0061a920
        mov	edi, dword ptr [esi + 04fh]
        add	esp, 020h
        test	edi, edi
        je loc_0060abc1
        cmp	word ptr [edi], 00h
        je loc_0060abc1
        mov	ecx, esi
        call layout_draw_origin_005fdb50
        push	edi
        mov	ebx, eax
        push	ecx
        lea	eax, [esi + 05bh]
        mov	ecx, esp
        push	eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov	ecx, esi
        call layout_draw_origin_005fdb50
        mov	ecx, dword ptr [esi + 057h]
        mov	edi, eax
        call layout_font_top_006029c0
        mov	ecx, dword ptr [edi + 04h]
        mov	edi, dword ptr [esi + 03ah]
        add	ecx, eax
        mov	eax, dword ptr [esi + 04bh]
        mov	edx, dword ptr [esi + 047h]
        add	ecx, eax
        add	ecx, edi
        mov	edi, dword ptr [ebx]
        add	ecx, ebp
        mov	ebp, dword ptr [esi + 036h]
        add	edx, ebp
        push	ecx
        mov	ecx, dword ptr [esp + 020h]
        add	edx, edi
        add	edx, ecx
        mov	ecx, dword ptr [esi + 057h]
        push	edx
        call draw_bff_text_005fa340
    loc_0060abc1:
        pop	edi
        pop	esi
        pop	ebp
        pop	ebx
        ret	08h
  }
}
__declspec(naked) void __cdecl
draw_scaled_tiled_bitmap_0061a920(std::uint32_t, std::uint32_t, void *,
                                  std::uint32_t, std::uint32_t, std::uint32_t,
                                  std::uint32_t, std::uint32_t) {
  __asm {
        sub	esp, 08h
        push	esi
        push	edi
        call get_view_manager_0060ebc0
        mov	eax, dword ptr [eax + 016h]
        mov	dword ptr [esp + 0ch], eax
        call get_view_manager_0060ebc0
        mov	ecx, dword ptr [eax + 01ah]
        mov	esi, dword ptr [esp + 01ch]
        fild	dword ptr [esp + 030h]
        mov	edi, dword ptr [esi]
        mov	dword ptr [esp + 08h], ecx
        fmul	dword ptr [esp + 08h]
        call ftol_006c5018
        fild	dword ptr [esp + 02ch]
        push	eax
        fmul	dword ptr [esp + 010h]
        call ftol_006c5018
        mov	edx, dword ptr [esp + 02ch]
        mov	ecx, dword ptr [esp + 0ch]
        push	eax
        mov	eax, dword ptr [esp + 02ch]
        push	edx
        mov	edx, dword ptr [esp + 018h]
        push	eax
        push	00h
        push	ecx
        push	edx
        push	ecx
        mov	ecx, esp
        push	0ffh
        push	0ffh
        push	0ffh
        push	0ffh
        call nr2003::graphics::construct_startup_color_00465b80
        fild	dword ptr [esp + 038h]
        sub	esp, 08h
        mov	eax, dword ptr [esp + 048h]
        mov	ecx, esi
        fmul	dword ptr [esp + 030h]
        fstp	dword ptr [esp + 04h]
        fild	dword ptr [esp + 03ch]
        fmul	dword ptr [esp + 034h]
        fstp	dword ptr [esp]
        push	eax
        call	dword ptr [edi + 08h]
        pop	edi
        pop	esi
        add	esp, 08h
        ret
  }
}
// These complete native services intentionally provide no surface backend.
__declspec(naked) void __cdecl
copy_tiled_surface_0061a910(void *, std::uint32_t, std::uint32_t, void *) {
  __asm {
       _emit 0xc3
  }
}
__declspec(naked) void __cdecl clear_tiled_surface_0061a9d0(void *,
                                                            std::uint32_t) {
  __asm {
       _emit 0xc3
  }
}
__declspec(naked) void __cdecl free_tiled_surface_0061a9e0(void *) {
  __asm {
       _emit 0xc3
  }
}
__declspec(naked) std::uint32_t __cdecl
allocate_tiled_surface_0061a9f0(void **, std::uint32_t, std::uint32_t,
                                std::uint32_t, std::uint32_t) {
  __asm {
       xor eax, eax
        _emit 0xc3
  }
}
} // namespace nr2003::menus
