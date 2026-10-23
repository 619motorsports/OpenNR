#include "layout_column_byte_text.h"
#include "layout_column_cells.h"
#include "bff_metrics.h"
#include "core/crt_heap_startup.h"

namespace nr2003::menus {
using core::crt_stack_probe_006c5af0;
// The temporary buffer and pending arguments retain their native homes.
__declspec(naked) std::uint32_t __fastcall set_column_byte_text_default_00608ea0(void*, void*, std::int32_t, std::int32_t, const std::uint8_t*) {
    __asm {
        mov	eax, 01000h
        call crt_stack_probe_006c5af0
        mov	eax, dword ptr [esp + 0100ch]
        push	esi
        test	eax, eax
        mov	esi, ecx
        mov	word ptr [esp + 04h], 00h
        je loc_00608ed2
        cmp	byte ptr [eax], 00h
        je loc_00608ed2
        push	eax
        lea	eax, [esp + 08h]
        push	eax
        call widen_font_bytes_005faa60
        add	esp, 08h
    loc_00608ed2:
        mov	edx, dword ptr [esp + 0100ch]
        mov	eax, dword ptr [esp + 01008h]
        lea	ecx, [esp + 04h]
        push	ecx
        push	edx
        push	eax
        mov	ecx, esi
        call set_column_cell_default_00608e50
        pop	esi
        add	esp, 01000h
        ret	0ch
    }
}
__declspec(naked) std::uint32_t __fastcall set_column_byte_text_00608f00(void*, void*, std::int32_t, std::int32_t, const std::uint8_t*, std::int32_t) {
    __asm {
        mov	eax, 01000h
        call crt_stack_probe_006c5af0
        mov	eax, dword ptr [esp + 0100ch]
        push	esi
        test	eax, eax
        mov	esi, ecx
        mov	word ptr [esp + 04h], 00h
        je loc_00608f32
        cmp	byte ptr [eax], 00h
        je loc_00608f32
        push	eax
        lea	eax, [esp + 08h]
        push	eax
        call widen_font_bytes_005faa60
        add	esp, 08h
    loc_00608f32:
        mov	ecx, dword ptr [esp + 01014h]
        mov	eax, dword ptr [esp + 0100ch]
        lea	edx, [esp + 04h]
        push	ecx
        mov	ecx, dword ptr [esp + 0100ch]
        push	edx
        push	eax
        push	ecx
        mov	ecx, esi
        call set_column_cell_00608e80
        pop	esi
        add	esp, 01000h
        ret	010h
    }
}
}
